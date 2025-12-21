# Stm32 Telemetry System

Bu projede STM32 NUCLEO-F446RE kartı ile bilgisayar arasında UART üzerinden haberleşme sağlanmaktadır.
Telemetri verileri, non-blocking yöntemle belirli periyotlarda paketler halinde bilgisayara iletilir.
Paket 1 kritik bilgileri içerir ve 20ms'de bir gönderilir. Paket 2 ve Paket 3 100ms'de bir gönderilir.
PID katsayıları hem okunabilir hem de Flash hafızaya yazılarak kalıcı hale getirilebilir.

- Paket 1
Roll, Pitch, Yaw, Altitude
Channel 1, Channel 2, Channel 3, Channel 4

- Paket 2
Latitude, Longitude, Connected Satellites, Battery Percentage
Channel 5, Channel 6, Horizontal Speed, Vertical Speed

- Paket 3
Model ID, FREE_BYTE, Channel 7, Channel 8

Ayrıca projede, PyQt kullanılarak geliştirilmiş bir test ve kontrol arayüzü bulunmaktadır.

🖥️ PyQt Test Arayüzü

Projede yer alan PyQt tabanlı arayüz ile:
-Anlık telemetri verileri görüntülenebilir.
-Mevcut PID katsayıları karttan okunabilir.
-Yeni PID katsayıları, kalıcı hafızaya (Flash) kaydedilmek üzere gönderilebilir.
