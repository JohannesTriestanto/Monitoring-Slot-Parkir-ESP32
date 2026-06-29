# Monitoring Ketersediaan Slot Parkir via ThingSpeak Menggunakan ESP32

## Deskripsi Proyek
Proyek ini merupakan implementasi Internet of Things (IoT) untuk memantau ketersediaan slot parkir secara real-time menggunakan mikrokontroler ESP32 dan sensor ultrasonik HC-SR04. Data hasil monitoring dikirim ke platform ThingSpeak menggunakan protokol HTTP sehingga dapat dipantau melalui internet.

## Tujuan
1. Membangun sistem monitoring ketersediaan slot parkir berbasis IoT.
2. Mendeteksi keberadaan kendaraan menggunakan sensor HC-SR04.
3. Menampilkan status slot parkir melalui LED dan LCD.
4. Mengirim data monitoring ke ThingSpeak secara real-time.

## Komponen yang Digunakan

### Hardware
- ESP32
- Sensor Ultrasonik HC-SR04
- LED Merah
- LED Hijau
- LCD I2C 16x2
- Resistor 220 Ω

### Software
- Arduino IDE
- Wokwi Simulator

### Platform IoT
- ThingSpeak

### Protokol IoT
- HTTP

## Konfigurasi Pin

| Komponen | Pin ESP32 |
|-----------|-----------|
| TRIG HC-SR04 | GPIO 5 |
| ECHO HC-SR04 | GPIO 18 |
| LED Merah | GPIO 4 |
| LED Hijau | GPIO 2 |
| LCD SDA | GPIO 21 |
| LCD SCL | GPIO 22 |

## Cara Kerja Sistem

1. ESP32 terhubung ke jaringan WiFi.
2. Sensor HC-SR04 membaca jarak objek.
3. Jika jarak < 10 cm, slot dianggap TERISI.
4. Jika jarak ≥ 10 cm, slot dianggap KOSONG.
5. Status ditampilkan pada LED dan LCD.
6. Data status dan jarak dikirim ke ThingSpeak menggunakan HTTP.
7. Data diperbarui setiap 15 detik.

## Struktur Data ThingSpeak

### Field 1
Status Slot
- 0 = Kosong
- 1 = Terisi

### Field 2
Jarak Kendaraan (cm)

## Hasil

Sistem berhasil:
- Mendeteksi keberadaan kendaraan.
- Menampilkan status slot parkir secara lokal.
- Mengirim data ke ThingSpeak secara real-time.
- Menampilkan grafik monitoring pada dashboard ThingSpeak.

## Author

Nama: Johannes Triestanto  
Mata Kuliah: Sistem Mikrokontroler  
Proyek Akhir 2026
