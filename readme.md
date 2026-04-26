# Smart Access Security System (Arduino)
Sistem Smart Access Security berbasis Arduino yang mengintegrasikan autentikasi password dan kontrol analog untuk mensimulasikan sistem keamanan pintu secara realistis.

Kelompok 7 - Smart Access Security System
Platform: Arduino + Tinkercad

---

## Fitur Utama
- Input password menggunakan push button (3 digit)
- Kontrol pintu menggunakan servo motor
- Potentiometer sebagai simulasi handle pintu dari dalam (ADC)
- LCD 16x2 untuk menampilkan status sistem
- Buzzer sebagai feedback audio
- RGB LED sebagai indikator kondisi sistem
- Sistem lock otomatis setelah 3 kali kesalahan
- Reset system

---

## Konsep Sistem

Sistem ini menggunakan kombinasi:
- **Input digital** → push button (password)
- **Input analog (ADC)** → potentiometer (handle pintu)
- **State system** → memisahkan kondisi pintu terbuka & tertutup

---

## Komponen yang Digunakan

- Arduino Uno  
- LCD 16x2 (I2C)  
- Servo Motor  
- Push Button (4 buah)  
- Potentiometer  
- Buzzer  
- RGB LED  
- Breadboard & Jumper  

---

## Cara Kerja

1. Sistem menyala → LCD menampilkan `Enter Password`
2. User memasukkan password melalui tombol (1-2-3)
3. Jika benar:
   - Pintu terbuka (servo 90°)
   - LED hijau
   - Buzzer berbunyi
4. Jika salah:
   - LED merah
   - Attempt bertambah
5. Jika salah 3x:
   - Sistem terkunci (LOCKED)
6. Potentiometer dapat digunakan untuk:
   - Membuka/menutup pintu dari dalam
7. Saat pintu ditutup:
   - Sistem kembali ke mode password
8. Tombol reset:
   - Mengembalikan sistem ke kondisi awal

---

## Diagram Schematic
![Diagram Schematic (1)](image-1.png)
![Diagam Schematic (2)](<Smart Access Security (1).png>)

## Struktur Program

- Setup → inisialisasi sistem  
- Loop → kontrol utama  
- Fungsi:
  - `accessGranted()`
  - `accessDenied()`
  - `resetSystem()`
  - `beep()`
  - `setColor()`

---

#### Video Presentasi
[Video_Presentasi](https://img.youtube.com/vi/ATKDyE-9jYE/0.jpg)](https://youtu.be/ATKDyE-9jYE)
#### Lingkungan Pengembangan
[Tinkercad](https://www.tinkercad.com/things/2A458Apynvh-smart-access-security/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard&sharecode=2g9JQRgQP7kvgFAkANiepPjjnobGm5uKANzEPqM9lQM)
---