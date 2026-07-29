# 🎮 ESP32 IR RGB Controller

Kontrol LED RGB menggunakan **ESP32** dan **Remote Infrared (IR)**. Proyek ini memungkinkan pengguna mengubah warna LED RGB atau menjalankan mode pergantian warna otomatis menggunakan remote IR.

---

## 📖 Deskripsi

Proyek ini memanfaatkan modul **IR Receiver** untuk menerima sinyal dari remote infrared. Setiap tombol pada remote dipetakan ke fungsi tertentu untuk mengendalikan LED RGB.

Program dibuat menggunakan **Arduino IDE** dan library **IRremote** sehingga mudah dimodifikasi untuk berbagai jenis remote maupun aplikasi IoT lainnya.

---

## ✨ Fitur

* Mengontrol LED RGB menggunakan remote IR.
* Menyalakan warna Merah.
* Menyalakan warna Hijau.
* Menyalakan warna Biru.
* Mematikan seluruh LED.
* Mode pergantian warna otomatis (Red → Green → Blue).
* Mudah dikembangkan untuk penambahan efek pencahayaan lainnya.

---

## 🛠️ Perangkat Keras

* ESP32 DevKit
* IR Receiver (VS1838B)
* Remote IR
* LED RGB (Common Cathode)
* Resistor 220 Ω (3 buah)
* Breadboard
* Kabel jumper
* Kabel USB

---

## 📚 Library

Library yang digunakan:

* IRremote

Install melalui **Arduino IDE**:

**Sketch → Include Library → Manage Libraries**

Cari:

```
IRremote
```

---

## 🔌 Wiring

| Komponen        | ESP32 GPIO |
| --------------- | ---------- |
| IR Receiver OUT | GPIO 2     |
| LED Red         | GPIO 25    |
| LED Green       | GPIO 26    |
| LED Blue        | GPIO 27    |
| VCC             | 3.3V       |
| GND             | GND        |

---

## 🎮 Mapping Tombol Remote

| Tombol | HEX Code     | Fungsi                             |
| ------ | ------------ | ---------------------------------- |
| 0      | `0xF20DFF00` | Semua LED Mati                     |
| 1      | `0xF30CFF00` | LED Merah                          |
| 2      | `0xE718FF00` | LED Hijau                          |
| 3      | `0xA15EFF00` | LED Biru                           |
| 4      | `0xF708FF00` | Mode Otomatis (Red → Green → Blue) |

---

## 🚀 Cara Menjalankan

1. Install Arduino IDE.
2. Install Board ESP32.
3. Install library **IRremote**.
4. Hubungkan rangkaian sesuai wiring.
5. Upload program ke ESP32.
6. Arahkan remote ke IR Receiver.
7. Tekan tombol sesuai fungsi yang diinginkan.

---

## 📂 Struktur Repository

```
ESP32-IR-RGB-Controller/
│
├── README.md
│
├── code/
│   └── RGB_IR_Controller.ino
│
├── images/
│   ├── wiring.png


```
---

## 💡 Pengembangan Selanjutnya

Beberapa fitur yang dapat ditambahkan:

* Kontrol tingkat kecerahan (PWM).
* Kontrol melalui Bluetooth.
* Kontrol melalui Wi-Fi.
* Integrasi dengan aplikasi Blynk atau MQTT.

---

## 👨‍💻 Dibuat Oleh

**Imam Syahputra Nasution**

---
