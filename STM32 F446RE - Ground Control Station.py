import sys
import struct
import serial
import serial.tools.list_ports
from PyQt5.QtWidgets import (QApplication, QMainWindow, QWidget, QVBoxLayout, 
                             QHBoxLayout, QLabel, QComboBox, QPushButton, 
                             QGroupBox, QGridLayout, QTabWidget, QDoubleSpinBox, 
                             QMessageBox)
from PyQt5.QtCore import QThread, pyqtSignal, Qt

# --- İletişim Protokolü Tanımları ---
HEADER_1 = 0x46  # 'F'
HEADER_2 = 0x43  # 'C'
PACKET_SIZE = 20 # STM32 C kodundaki toplam dizi boyutu

# PID ID'leri
PID_IDS = {
    0: "Roll Rate",
    1: "Pitch Rate",
    2: "Yaw Rate",
    3: "Height Rate",
    4: "North Rate",
    5: "East Rate"
}

class SerialWorker(QThread):
    telemetry_received = pyqtSignal(dict)
    pid_received = pyqtSignal(int, float, float, float, float)
    connection_status = pyqtSignal(bool, str)

    def __init__(self):
        super().__init__()
        self.ser = None
        self.is_running = False
        self.port = ""
        self.baud = 115200

    def connect_serial(self, port, baud):
        self.port = port
        self.baud = baud
        self.start()

    def disconnect_serial(self):
        self.is_running = False
        if self.ser:
            self.ser.close()
        self.connection_status.emit(False, "Bağlantı Kesildi")

    def send_packet(self, payload_without_header):
        """Header ekler, Checksum hesaplar ve gönderir"""
        packet = bytearray([HEADER_1, HEADER_2]) + bytearray(payload_without_header)
        
        # 19 byte'a tamamla (Checksum öncesi padding)
        current_len = len(packet)
        if current_len < 19:
            packet += b'\x00' * (19 - current_len)
        elif current_len > 19:
            packet = packet[:19]

        # Checksum Hesapla (C kodu: 0xff - sum(bytes))
        chksum = 0xFF
        for b in packet:
            chksum -= b
            chksum &= 0xFF # 8-bit overflow koruması
        
        packet.append(chksum)
        try:
            if self.ser and self.ser.is_open:
                self.ser.write(packet)
        except Exception as e:
            print(f"Yazma Hatası: {e}")

    def send_pid_update(self, pid_id, p, i, d, e):
        # Payload: ID + P + I + D + E (1 + 4 + 4 + 4 + 4 = 17 byte)
        # 17 byte payload + 2 byte header = 19 byte (Checksum hariç tam doluyor)
        payload = struct.pack('<Bffff', pid_id, p, i, d, e)
        self.send_packet(payload)

    def request_pid_read(self, pid_id):
        # Payload: Command(0x10) + PID_ID (2 byte dolu, gerisi 0 ile dolacak)
        payload = struct.pack('<BB15s', 0x10, pid_id, b'\x00'*15)
        self.send_packet(payload)
        
    def request_all_pids(self):
        # PID ID 6: C kodunda switch-case içinde "tüm verileri gönder" seçeneği
        self.request_pid_read(6)

    def run(self):
        try:
            self.ser = serial.Serial(self.port, self.baud, timeout=0.1)
            self.is_running = True
            self.connection_status.emit(True, f"Bağlandı: {self.port}")
        except Exception as e:
            self.connection_status.emit(False, str(e))
            return

        buffer = bytearray()
        
        while self.is_running and self.ser.is_open:
            try:
                if self.ser.in_waiting:
                    data = self.ser.read(self.ser.in_waiting)
                    buffer.extend(data)
                    
                    while len(buffer) >= PACKET_SIZE:
                        # Header Kontrolü (0x46, 0x43)
                        if buffer[0] != HEADER_1 or buffer[1] != HEADER_2:
                            buffer.pop(0) # Senkronizasyon için 1 byte kaydır
                            continue
                        
                        # Tam paket boyutu kadar al
                        packet = buffer[:PACKET_SIZE]
                        
                        # Checksum Doğrulama
                        chksum = 0xFF
                        for i in range(19):
                            chksum -= packet[i]
                            chksum &= 0xFF
                        
                        if chksum == packet[19]:
                            self.parse_packet(packet)
                            buffer = buffer[PACKET_SIZE:] # İşlenen paketi buffer'dan at
                        else:
                            # Checksum tutmazsa sadece header'ı sil, belki yanlış yerdeyiz
                            buffer.pop(0)
                else:
                    self.msleep(5)
            except Exception as e:
                print(f"Seri Port Hatası: {e}")
                self.is_running = False

    def parse_packet(self, packet):
        packet_id = packet[2]
        
        # Byte index 3'ten 19'a kadar (19 dahil değil) -> Tam 16 Byte veri alanı
        payload = packet[3:19] 

        try:
            # --- Paket 1: Uçuş Verileri (Roll, Pitch, Yaw, Alt, Channels) ---
            if packet_id == 0x10:
                # DÜZELTME BURADA YAPILDI
                # Format: h(Roll), h(Pitch), H(Yaw), h(Alt), h(Ch1), h(Ch2), H(Ch3), h(Ch4)
                # C kodundaki değişken sırası ve tiplerine tam uyumlu:
                # short, short, ushort, short, short, short, ushort, short
                # h=2, H=2. Toplam 8 adet. 8x2 = 16 Byte.
                vals = struct.unpack('<hhHhhhHh', payload)
                
                telemetry = {
                    'roll': vals[0] / 100.0,
                    'pitch': vals[1] / 100.0,
                    'yaw': vals[2] / 100.0,
                    'altitude': vals[3] / 10.0,
                    # Kanal hesaplamalarının tersi (C kodunda yapılan işlemin tersi)
                    'ch1': (vals[4]),
                    'ch2': (vals[5]),
                    'ch3': vals[6],
                    'ch4': vals[7]
                }
                self.telemetry_received.emit(telemetry)

            # --- Paket 2: GPS ve Durum ---
            elif packet_id == 0x11:
                # Format: I(Lat), I(Lon), B(Sat), B(Bat), B(Ch5), B(Ch6), h(HSpeed), h(VSpeed)
                # I=4, B=1, h=2. Toplam: 4+4+1+1+1+1+2+2 = 16 Byte.
                vals = struct.unpack('<IIBBBBhh', payload)
                
                telemetry = {
                    'lat': vals[0],  
                    'lon': vals[1],
                    'sats': vals[2],
                    'bat': vals[3],
                    'ch5': vals[4],
                    'ch6': vals[5],
                    'hspeed': vals[6],
                    'vspeed': vals[7]
                }
                self.telemetry_received.emit(telemetry)

            # --- PID Verileri ---
            elif packet_id in PID_IDS:
                # Format: float, float, float, float (4x4 = 16 Byte)
                vals = struct.unpack('<ffff', payload)
                self.pid_received.emit(packet_id, vals[0], vals[1], vals[2], vals[3])

        except struct.error as e:
            print(f"Paket Ayrıştırma Hatası (ID: {packet_id}): {e}")

class PIDWidget(QWidget):
    def __init__(self, pid_id, name, serial_worker):
        super().__init__()
        self.pid_id = pid_id
        self.worker = serial_worker
        layout = QGridLayout()
        
        self.inputs = {}
        # P, I, D, E alanları
        for idx, label in enumerate(['P', 'I', 'D', 'E']):
            lbl = QLabel(f"{label}:")
            spn = QDoubleSpinBox()
            spn.setRange(-5000.0, 5000.0)
            spn.setDecimals(4)
            spn.setSingleStep(0.01)
            layout.addWidget(lbl, idx, 0)
            layout.addWidget(spn, idx, 1)
            self.inputs[label] = spn

        btn_send = QPushButton("Gönder")
        btn_send.clicked.connect(self.send_values)
        layout.addWidget(btn_send, 4, 0, 1, 2)

        btn_read = QPushButton("Oku")
        btn_read.clicked.connect(self.read_values)
        layout.addWidget(btn_read, 5, 0, 1, 2)

        self.setLayout(layout)

    def send_values(self):
        self.worker.send_pid_update(
            self.pid_id,
            self.inputs['P'].value(),
            self.inputs['I'].value(),
            self.inputs['D'].value(),
            self.inputs['E'].value()
        )

    def read_values(self):
        self.worker.request_pid_read(self.pid_id)

    def update_values(self, p, i, d, e):
        self.inputs['P'].setValue(p)
        self.inputs['I'].setValue(i)
        self.inputs['D'].setValue(d)
        self.inputs['E'].setValue(e)

class MainWindow(QMainWindow):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("STM32 Telemetri - KONTROL İSTASYONU")
        self.resize(1100, 600)

        self.worker = SerialWorker()
        self.worker.connection_status.connect(self.handle_connection_status)
        self.worker.telemetry_received.connect(self.update_telemetry)
        self.worker.pid_received.connect(self.update_pid_tab)

        central = QWidget()
        self.setCentralWidget(central)
        main_layout = QVBoxLayout(central)

        # --- Üst Bar (Bağlantı) ---
        top_layout = QHBoxLayout()
        self.combo_ports = QComboBox()
        self.btn_refresh = QPushButton("Port Yenile")
        self.btn_refresh.clicked.connect(self.refresh_ports)
        self.btn_connect = QPushButton("Bağlan")
        self.btn_connect.setCheckable(True)
        self.btn_connect.clicked.connect(self.toggle_connection)
        
        top_layout.addWidget(QLabel("Port:"))
        top_layout.addWidget(self.combo_ports)
        top_layout.addWidget(self.btn_refresh)
        top_layout.addWidget(self.btn_connect)
        main_layout.addLayout(top_layout)

        # --- İçerik Bölümü ---
        content_layout = QHBoxLayout()

        # 1. Telemetri Paneli
        tel_group = QGroupBox("Canlı Veriler")
        tel_layout = QGridLayout()
        self.tel_labels = {}
        
        # Etiket İsimleri ve Ekranda Görünen Adları
        sensor_map = [
            ('roll', 'Roll Açısı'), ('pitch', 'Pitch Açısı'), ('yaw', 'Yaw Açısı'),
            ('altitude', 'Yükseklik'), ('lat', 'Enlem'), ('lon', 'Boylam'),
            ('sats', 'Uydu Sayısı'), ('bat', 'Batarya %'),
            ('hspeed', 'Yatay Hız'), ('vspeed', 'Dikey Hız'),
            ('ch1', 'CH1 (Roll)'), ('ch2', 'CH2 (Pit)'),
            ('ch3', 'CH3 (Thr)'), ('ch4', 'CH4 (Yaw)'),
            ('ch5', 'CH5 (Mod)'), ('ch6', 'CH6 (Aux)')
        ]

        for i, (key, text) in enumerate(sensor_map):
            lbl_name = QLabel(text + ":")
            lbl_val = QLabel("0")
            # Değerleri daha okunaklı yapmak için stil
            lbl_val.setStyleSheet("font-weight: bold; color: #2ecc71; font-size: 14px;")
            
            self.tel_labels[key] = lbl_val
            
            row = i // 2
            col = (i % 2) * 2
            tel_layout.addWidget(lbl_name, row, col)
            tel_layout.addWidget(lbl_val, row, col+1)

        tel_group.setLayout(tel_layout)
        content_layout.addWidget(tel_group, 1)

        # 2. PID Ayarları
        pid_group = QGroupBox("PID Parametreleri")
        pid_layout = QVBoxLayout()
        
        self.tabs = QTabWidget()
        self.pid_widgets = {}
        for pid_id, name in PID_IDS.items():
            w = PIDWidget(pid_id, name, self.worker)
            self.pid_widgets[pid_id] = w
            self.tabs.addTab(w, name)
            
        pid_layout.addWidget(self.tabs)
        
        btn_read_all = QPushButton("Tüm PID Verilerini Getir")
        btn_read_all.setStyleSheet("background-color: #3498db; color: white; font-weight: bold;")
        btn_read_all.clicked.connect(self.worker.request_all_pids)
        pid_layout.addWidget(btn_read_all)

        pid_group.setLayout(pid_layout)
        content_layout.addWidget(pid_group, 2)

        main_layout.addLayout(content_layout)
        self.refresh_ports()

    def refresh_ports(self):
        self.combo_ports.clear()
        ports = serial.tools.list_ports.comports()
        for p in ports:
            self.combo_ports.addItem(p.device)

    def toggle_connection(self):
        if self.btn_connect.isChecked():
            port = self.combo_ports.currentText()
            if not port:
                self.btn_connect.setChecked(False)
                return
            self.worker.connect_serial(port, 115200)
        else:
            self.worker.disconnect_serial()

    def handle_connection_status(self, connected, msg):
        self.btn_connect.setChecked(connected)
        self.btn_connect.setText("Bağlantıyı Kes" if connected else "Bağlan")
        self.btn_connect.setStyleSheet("background-color: #e74c3c; color: white;" if connected else "")
        self.statusBar().showMessage(msg)

    def update_telemetry(self, data):
        # Sözlükteki verileri GUI etiketlerine yaz
        for key, val in data.items():
            if key in self.tel_labels:
                if isinstance(val, float):
                    self.tel_labels[key].setText(f"{val:.2f}")
                else:
                    self.tel_labels[key].setText(str(val))

    def update_pid_tab(self, pid_id, p, i, d, e):
        if pid_id in self.pid_widgets:
            self.pid_widgets[pid_id].update_values(p, i, d, e)

if __name__ == '__main__':
    app = QApplication(sys.argv)
    app.setStyle('Fusion')
    window = MainWindow()
    window.show()
    sys.exit(app.exec_())