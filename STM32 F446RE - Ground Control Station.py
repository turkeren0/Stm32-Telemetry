# -*- coding: utf-8 -*-
"""
Updated for New C Protocol (Packet 1, 2, 3)
Fixed: Spyder/IDE Serial Port Locking Issue via closeEvent
"""

import sys
import struct
import time
import serial
import serial.tools.list_ports
from PyQt5.QtWidgets import (QApplication, QMainWindow, QWidget, QVBoxLayout, 
                             QHBoxLayout, QLabel, QComboBox, QPushButton, 
                             QGroupBox, QGridLayout, QTabWidget, QDoubleSpinBox, 
                             QFrame, QSizePolicy, QSpacerItem, QMessageBox)
from PyQt5.QtCore import QThread, pyqtSignal, Qt

# --- İletişim Protokolü Tanımları ---
HEADER_1 = 0x46
HEADER_2 = 0x43
PACKET_SIZE = 20

PID_IDS = {
    0: "Roll Rate",
    1: "Pitch Rate",
    2: "Yaw Rate",
    3: "Height Rate",
    4: "North Rate",
    5: "East Rate"
}

# --- STİL DOSYASI (Modern Dark Theme) ---
STYLESHEET = """
QMainWindow {
    background-color: #1e1e2e;
}
QWidget {
    color: #cdd6f4;
    font-family: 'Segoe UI', 'Roboto', sans-serif;
    font-size: 14px;
}
QGroupBox {
    border: 2px solid #313244;
    border-radius: 8px;
    margin-top: 25px;
    font-weight: bold;
    color: #89b4fa;
}
QGroupBox::title {
    subcontrol-origin: margin;
    subcontrol-position: top left;
    padding: 0 10px;
    background-color: #1e1e2e;
}
QLabel {
    color: #a6adc8;
}
QPushButton {
    background-color: #313244;
    border: 1px solid #45475a;
    border-radius: 6px;
    color: #fff;
    padding: 8px 16px;
    font-weight: bold;
}
QPushButton:hover {
    background-color: #45475a;
    border-color: #585b70;
}
QPushButton:pressed {
    background-color: #1e1e2e;
}
QPushButton#connectBtn[checked="true"] {
    background-color: #f38ba8;
    border-color: #eba0ac;
    color: #11111b;
}
QPushButton#connectBtn[checked="false"] {
    background-color: #a6e3a1;
    border-color: #94e2d5;
    color: #11111b;
}
QPushButton#actionBtn {
    background-color: #89b4fa;
    color: #1e1e2e;
}
QComboBox {
    background-color: #181825;
    border: 1px solid #313244;
    border-radius: 5px;
    padding: 5px;
    color: #cdd6f4;
}
QDoubleSpinBox {
    background-color: #181825;
    border: 1px solid #45475a;
    border-radius: 5px;
    padding: 4px;
    color: #f5c2e7;
    font-family: 'Consolas', monospace;
    font-weight: bold;
}
QTabWidget::pane {
    border: 1px solid #313244;
    background: #1e1e2e;
    border-radius: 5px;
}
QTabBar::tab {
    background: #313244;
    color: #a6adc8;
    padding: 8px 20px;
    border-top-left-radius: 6px;
    border-top-right-radius: 6px;
    margin-right: 2px;
}
QTabBar::tab:selected {
    background: #89b4fa;
    color: #1e1e2e;
    font-weight: bold;
}
"""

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
        if not self.isRunning():
            self.start()

    def disconnect_serial(self):
        self.is_running = False
        # Thread döngüsünün bitmesini beklemeden hemen kapatmıyoruz, 
        # run metodunun bitmesini bekleyeceğiz ama acil durum için:
        if self.ser and self.ser.is_open:
            try:
                self.ser.close()
            except:
                pass
        self.connection_status.emit(False, "Bağlantı Kesildi")

    def send_packet(self, payload_without_header):
        if not self.ser or not self.ser.is_open:
            return

        packet = bytearray([HEADER_1, HEADER_2]) + bytearray(payload_without_header)
        current_len = len(packet)
        if current_len < 19:
            packet += b'\x00' * (19 - current_len)
        elif current_len > 19:
            packet = packet[:19]
        
        # Checksum hesaplama: 0xFF - sum(bytes[0:19])
        chksum = 0xFF
        for b in packet:
            chksum -= b
            chksum &= 0xFF
        packet.append(chksum)
        
        try:
            self.ser.write(packet)
        except Exception as e:
            print(f"Yazma Hatası: {e}")

    def send_pid_update(self, pid_id, p, i, d, e):
        payload = struct.pack('<Bffff', pid_id, p, i, d, e)
        self.send_packet(payload)

    def request_pid_read(self, pid_id):
        payload = struct.pack('<BB15s', 0x10, pid_id, b'\x00'*15)
        self.send_packet(payload)
        
    def request_all_pids(self):
        self.request_pid_read(6) # Örnek ID

    def run(self):
        try:
            self.ser = serial.Serial(self.port, self.baud, timeout=0.1)
            self.is_running = True
            self.connection_status.emit(True, f"CONNECTED: {self.port}")
        except serial.SerialException as e:
            err_msg = str(e)
            if "Access is denied" in err_msg:
                self.connection_status.emit(False, "HATA: Port Erişim Reddedildi (Spyder Kernel Resetleyin)")
            else:
                self.connection_status.emit(False, f"Bağlantı Hatası: {err_msg}")
            return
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
                        # Header Kontrolü
                        if buffer[0] != HEADER_1 or buffer[1] != HEADER_2:
                            buffer.pop(0)
                            continue
                        
                        packet = buffer[:PACKET_SIZE]
                        
                        # Checksum Kontrolü
                        chksum = 0xFF
                        for i in range(19):
                            chksum -= packet[i]
                            chksum &= 0xFF
                        
                        if chksum == packet[19]:
                            self.parse_packet(packet)
                            buffer = buffer[PACKET_SIZE:]
                        else:
                            buffer.pop(0)
                else:
                    self.msleep(10) # CPU kullanımını düşürmek için bekleme
            except Exception as e:
                # Seri port hatası (örn: kablo çekildi)
                print(f"Loop Error: {e}")
                self.is_running = False
                break
        
        # While döngüsü bittiğinde portu temiz kapat
        if self.ser and self.ser.is_open:
            self.ser.close()

    def parse_packet(self, packet):
        packet_id = packet[2]
        payload = packet[3:19] # 16 Bytes Payload
        
        try:
            # --- PACKET 1 (0x10): Attitude & Channels 1-4 ---
            if packet_id == 0x10:
                vals = struct.unpack('<hhHhhhhh', payload)
                self.telemetry_received.emit({
                    'roll': vals[0] / 100.0,
                    'pitch': vals[1] / 100.0,
                    'yaw': vals[2] / 100.0,
                    'altitude': vals[3] / 10.0,
                    'ch1': vals[4], 'ch2': vals[5], 'ch3': vals[6], 'ch4': vals[7]
                })

            # --- PACKET 2 (0x11): GPS, Battery, Speed, Channels 5-6 ---
            elif packet_id == 0x11:
                vals = struct.unpack('<iiBBBBhh', payload)
                self.telemetry_received.emit({
                    'lat': vals[0], 'lon': vals[1],
                    'sats': vals[2], 'bat': vals[3],
                    'ch5': vals[4], 'ch6': vals[5],
                    'hspeed': vals[6], 'vspeed': vals[7]
                })

            # --- PACKET 3 (0x12): ID, Free, Channels 7-8 ---
            elif packet_id == 0x12:
                vals = struct.unpack('<hhBB', payload[:6])
                self.telemetry_received.emit({
                    'model_id': vals[0], 'free_1': vals[1],
                    'ch7': vals[2], 'ch8': vals[3]
                })

            # --- PID PACKETS ---
            elif packet_id in PID_IDS:
                vals = struct.unpack('<ffff', payload)
                self.pid_received.emit(packet_id, vals[0], vals[1], vals[2], vals[3])
                
        except struct.error as e:
            print(f"Parse Error: {e}")

# --- WIDGET: Telemetry Card ---
class TelemetryCard(QFrame):
    def __init__(self, title, unit=""):
        super().__init__()
        self.setFrameShape(QFrame.StyledPanel)
        self.setStyleSheet("""
            QFrame {
                background-color: #181825;
                border: 1px solid #313244;
                border-radius: 8px;
            }
        """)
        self.unit = unit
        
        layout = QVBoxLayout()
        layout.setContentsMargins(10, 10, 10, 10)
        layout.setSpacing(2)

        self.lbl_title = QLabel(title)
        self.lbl_title.setStyleSheet("color: #7f849c; font-size: 11px; font-weight: bold; border: none;")
        self.lbl_title.setAlignment(Qt.AlignCenter)

        self.lbl_value = QLabel("0.00")
        self.lbl_value.setStyleSheet("color: #89dceb; font-size: 20px; font-weight: bold; font-family: 'Consolas'; border: none;")
        self.lbl_value.setAlignment(Qt.AlignCenter)

        layout.addWidget(self.lbl_title)
        layout.addWidget(self.lbl_value)
        self.setLayout(layout)

    def set_value(self, value):
        if isinstance(value, float):
            txt = f"{value:.2f}"
        else:
            txt = str(value)
        
        if self.unit:
            txt += f" <span style='font-size:10px; color:#585b70;'>{self.unit}</span>"
            
        self.lbl_value.setText(txt)

class PIDWidget(QWidget):
    def __init__(self, pid_id, name, serial_worker):
        super().__init__()
        self.pid_id = pid_id
        self.worker = serial_worker
        layout = QGridLayout()
        layout.setSpacing(15)
        layout.setContentsMargins(20, 20, 20, 20)
        
        self.inputs = {}
        for idx, label in enumerate(['P', 'I', 'D', 'E']):
            lbl = QLabel(f"{label} GAIN")
            lbl.setAlignment(Qt.AlignRight | Qt.AlignVCenter)
            
            spn = QDoubleSpinBox()
            spn.setRange(-5000.0, 5000.0)
            spn.setDecimals(4)
            spn.setSingleStep(0.01)
            spn.setMinimumHeight(35)
            
            layout.addWidget(lbl, idx, 0)
            layout.addWidget(spn, idx, 1)
            self.inputs[label] = spn

        btn_container = QHBoxLayout()
        
        btn_send = QPushButton("GÜNCELLE")
        btn_send.setObjectName("actionBtn")
        btn_send.setMinimumHeight(40)
        btn_send.clicked.connect(self.send_values)
        
        btn_read = QPushButton("OKU")
        btn_read.setMinimumHeight(40)
        btn_read.clicked.connect(self.read_values)
        
        btn_container.addWidget(btn_read)
        btn_container.addWidget(btn_send)

        layout.addLayout(btn_container, 4, 0, 1, 2)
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
        self.setWindowTitle("STM32 GCS | PRO SERIES")
        self.resize(1200, 750)
        self.setStyleSheet(STYLESHEET)

        self.worker = SerialWorker()
        self.worker.connection_status.connect(self.handle_connection_status)
        self.worker.telemetry_received.connect(self.update_telemetry)
        self.worker.pid_received.connect(self.update_pid_tab)

        central = QWidget()
        self.setCentralWidget(central)
        main_layout = QVBoxLayout(central)
        main_layout.setContentsMargins(20, 20, 20, 20)
        main_layout.setSpacing(20)

        # --- HEADER BÖLÜMÜ ---
        header_layout = QHBoxLayout()
        
        title_lbl = QLabel("AERO CONTROL STATION")
        title_lbl.setStyleSheet("font-size: 22px; font-weight: 900; color: #cdd6f4; letter-spacing: 2px;")
        
        spacer = QWidget()
        spacer.setSizePolicy(QSizePolicy.Expanding, QSizePolicy.Preferred)
        
        self.combo_ports = QComboBox()
        self.combo_ports.setMinimumWidth(150)
        self.combo_ports.setMinimumHeight(35)
        
        self.btn_refresh = QPushButton("⟳")
        self.btn_refresh.setFixedSize(35, 35)
        self.btn_refresh.clicked.connect(self.refresh_ports)
        
        self.btn_connect = QPushButton("BAĞLAN")
        self.btn_connect.setObjectName("connectBtn")
        self.btn_connect.setCheckable(True)
        self.btn_connect.setMinimumHeight(35)
        self.btn_connect.setMinimumWidth(120)
        self.btn_connect.clicked.connect(self.toggle_connection)

        header_layout.addWidget(title_lbl)
        header_layout.addWidget(spacer)
        header_layout.addWidget(QLabel("PORT:"))
        header_layout.addWidget(self.combo_ports)
        header_layout.addWidget(self.btn_refresh)
        header_layout.addWidget(self.btn_connect)
        
        main_layout.addLayout(header_layout)

        # --- ÇİZGİ ---
        line = QFrame()
        line.setFrameShape(QFrame.HLine)
        line.setFrameShadow(QFrame.Sunken)
        line.setStyleSheet("background-color: #313244;")
        main_layout.addWidget(line)

        # --- İÇERİK ---
        content_layout = QHBoxLayout()

        # SOL: Telemetri Grid
        tel_group = QGroupBox("FLIGHT DATA")
        tel_layout = QGridLayout()
        tel_layout.setSpacing(10)
        self.cards = {}
        
        sensor_map = [
            # Packet 1 Verileri
            ('roll', 'ROLL', 'deg'), ('pitch', 'PITCH', 'deg'), ('yaw', 'YAW', 'deg'), ('altitude', 'ALTITUDE', 'm'),
            # Packet 2 Verileri
            ('hspeed', 'H. SPEED', 'm/s'), ('vspeed', 'V. SPEED', 'm/s'), ('sats', 'SATS', '#'), ('bat', 'BATTERY', '%'),
            ('lat', 'LATITUDE', ''), ('lon', 'LONGITUDE', ''), 
            # Packet 3 Verileri
            ('model_id', 'MODEL ID', ''), ('free_1', 'FREE VAR', ''),
            # PWM Kanalları
            ('ch1', 'CH1', ''), ('ch2', 'CH2', ''), ('ch3', 'CH3', ''), ('ch4', 'CH4', ''),
            ('ch5', 'CH5', ''), ('ch6', 'CH6', ''), ('ch7', 'CH7', ''), ('ch8', 'CH8', '')
        ]

        for i, (key, title, unit) in enumerate(sensor_map):
            card = TelemetryCard(title, unit)
            self.cards[key] = card
            row = i // 4
            col = i % 4
            tel_layout.addWidget(card, row, col)

        tel_group.setLayout(tel_layout)
        content_layout.addWidget(tel_group, 65)

        # SAĞ: PID Kontrol
        pid_group = QGroupBox("TUNING")
        pid_layout = QVBoxLayout()
        
        self.tabs = QTabWidget()
        self.pid_widgets = {}
        for pid_id, name in PID_IDS.items():
            w = PIDWidget(pid_id, name, self.worker)
            self.pid_widgets[pid_id] = w
            self.tabs.addTab(w, name)
            
        pid_layout.addWidget(self.tabs)
        
        btn_read_all = QPushButton("TÜM PARAMETRELERİ GETİR")
        btn_read_all.setObjectName("actionBtn")
        btn_read_all.setMinimumHeight(45)
        btn_read_all.clicked.connect(self.worker.request_all_pids)
        pid_layout.addWidget(btn_read_all)

        pid_group.setLayout(pid_layout)
        content_layout.addWidget(pid_group, 35)

        main_layout.addLayout(content_layout)
        
        # STATUS BAR
        self.statusBar().setStyleSheet("color: #a6adc8; background: #181825;")
        self.statusBar().showMessage("Ready.")
        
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
            self.btn_connect.setText("BAĞLANTIYI KES")
        else:
            self.worker.disconnect_serial()
            self.btn_connect.setText("BAĞLAN")

    def handle_connection_status(self, connected, msg):
        # Bağlantı başarısız olursa butonu eski haline getir
        if not connected and self.btn_connect.isChecked():
            self.btn_connect.setChecked(False)
            self.btn_connect.setText("BAĞLAN")
            
            # Still güncellemesi (polish/unpolish)
            self.btn_connect.style().unpolish(self.btn_connect)
            self.btn_connect.style().polish(self.btn_connect)
        
        self.statusBar().showMessage(msg)

    def update_telemetry(self, data):
        for key, val in data.items():
            if key in self.cards:
                self.cards[key].set_value(val)

    def update_pid_tab(self, pid_id, p, i, d, e):
        if pid_id in self.pid_widgets:
            self.pid_widgets[pid_id].update_values(p, i, d, e)

    # --- ÖNEMLİ: SPYDER PORT KİLİTLENMESİNİ ENGELLEYEN KISIM ---
    def closeEvent(self, event):
        """Uygulama kapatılırken seri portu ve thread'i serbest bırakır."""
        print("Kapatılıyor, portlar temizleniyor...")
        if self.worker.isRunning():
            self.worker.disconnect_serial() # While döngüsünü kır
            self.worker.quit()              # Thread event loop'unu durdur
            self.worker.wait(1000)          # Max 1 sn thread'in kapanmasını bekle
        
        event.accept()

if __name__ == '__main__':
    app = QApplication(sys.argv)
    app.setStyle('Fusion')
    window = MainWindow()
    window.show()
    sys.exit(app.exec_())
