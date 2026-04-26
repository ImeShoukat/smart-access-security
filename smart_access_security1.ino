//import library
#include <Adafruit_LiquidCrystal.h>
#include <Servo.h>

// LCD
Adafruit_LiquidCrystal lcd(0);

// SERVO
Servo door;

// PIN
const int btn1 = 5; // tombol pass 1
const int btn2 = 4; // tombol pass 1
const int btn3 = 3; // tombol pass 1
const int btnReset = 2; // tombol reset

const int buzzer = 8; // pin buzzer
const int servoPin = 9; // pin servo

// POT
const int POT = A0; // pin potentiometer

// RGB
#define RED 10 //led merah
#define GREEN 6 // led hijau
#define BLUE 11 // led biru

// PASSWORD
String inputPassword = ""; // menyimpan input password sementara
String correctPassword = "123"; //password yang benar

// STATE
int attempt = 0; //hitung jumlah percobaan
bool locked = false; //cek status sistem terkunci atau tidak
bool doorOpen = false; // cek status pintu terbuka atau tidak
int lastPotVal = -1; // menyimpan nilai potensiometer terakhir untuk deteksi perubahan

// ================= SETUP =================
void setup() {
  lcd.begin(16, 2); //inisialisasi LCD 16x2
  lcd.setBacklight(1); //nyalakan backlight

  //mengatur tombol sebagain input
  pinMode(btn1, INPUT_PULLUP);
  pinMode(btn2, INPUT_PULLUP);
  pinMode(btn3, INPUT_PULLUP);
  pinMode(btnReset, INPUT_PULLUP);

  //mengatau buzzer dan RGB sebagai output
  pinMode(buzzer, OUTPUT);
  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BLUE, OUTPUT);

  //mengatur led menjadi biru saat awal
  setColor(0, 0, 255);

  door.attach(servoPin); //menghubungkan servo ke pin
  door.write(0); // mengatur servo ke posisi tertutup (0 derajat)

  lcd.setCursor(0,0); 
  lcd.print("Enter Password"); // menampilkan pesan awal
}

// ================= LOOP =================
void loop() {

  int potVal = analogRead(POT); // membaca nilai dari potentiometer
  if (abs(potVal - lastPotVal) > 10) { 
    int angle = map(potVal, 0, 1023, 0, 90); // mengubah nilai potensiometer menjadi sudut servo (0-90 derajat)

    // ===== SERVO CONTROL =====
    door.write(angle); // menggerakan servo sesuai dengan sudut yang dihitung
    lastPotVal = potVal; // Perbarui memori posisi terakhir

    // ===== DETEKSI STATUS PINTU =====
    if (angle > 70) {
      doorOpen = true; // pintu dianggap terbuka apabila sudut servo lebih dari 70 derajat
    } 
    else if (angle < 20) { // pintu dianggap tertutup apabila sudut servo kurang dari 20 derajat
      if (doorOpen == true) { 
        doorOpen = false; //status pintu menjadi tertutup
        inputPassword = ""; 

        lcd.clear();
        lcd.print("Enter Password");

        setColor(0, 0, 255);
      }
    }
  }

  // ===== RESET  =====
  if (digitalRead(btnReset) == LOW) { //pengondisian apabila tombol reset ditekan
    resetSystem(); //memanggil fungsi resetSystem untuk mereset sistem 
    while(digitalRead(btnReset) == LOW); 
  }

  // ===== LOCK MODE =====
  if (locked) {
    lcd.setCursor(0,1);
    lcd.print("SYSTEM LOCKED "); // lcd menampilkan status terkunci saat sistem terkunci

    setColor(255, 0, 0); //rgm merah menyala
    tone(buzzer, 1000); // buzzer menyala terus dengan frekuensi 1000 Hz
    return;
  }

  // ===== INPUT PASSWORD =====
  if (!doorOpen) {

    if (digitalRead(btn1) == LOW) {
      inputPassword += "1";
      setColor(255, 255, 0);
      beep();
      while(digitalRead(btn1) == LOW);
    } // membaca button 1 sebagai input 1, rgb menyala kuning, memanggil fungsi beep

    if (digitalRead(btn2) == LOW) {
      inputPassword += "2";
      setColor(255, 255, 0);
      beep();
      while(digitalRead(btn2) == LOW);
    }// membaca button 2 sebagai input 2, rgb menyala kuning, memanggil fungsi beep

    if (digitalRead(btn3) == LOW) {
      inputPassword += "3";
      setColor(255, 255, 0);
      beep();
      while(digitalRead(btn3) == LOW);
    }// membaca button 3 sebagai input 3, rgb menyala kuning, memanggil fungsi beep

    lcd.setCursor(0,1);
    lcd.print("Input: " + inputPassword + "   "); //tampilkan input

    // ===== VALIDASI =====
    if (inputPassword.length() == 3) { //pengkondisian jika pass sudah 3 digit

      if (inputPassword == correctPassword) {
        accessGranted(); // jika benar akan memanggil fungsi accessGranted untuk memberikan akses
      } else {
        accessDenied(); // jika salah akan memanggil fungsi accessDenied untuk memberikan akses ditolak
      }

      inputPassword = "";
      delay(200);
    }
  }
}

// ================= FUNCTIONS =================

// ACCESS GRANTED
void accessGranted() {
  lcd.clear();
  lcd.print("Access Granted"); //lcd menampilkan akses diterima

  setColor(0, 255, 0); //rgb hijau menyala
  tone(buzzer, 2000, 200); // buzzer berbunyi dengan frekuensi 2000 Hz selama 200 ms

  door.write(90); // membuka pintu dengan menggerakkan servo ke 90 derajat
  doorOpen = true; //pintu (servo) terbuka
}

// ACCESS DENIED
void accessDenied() {
  attempt++; // menambah jumlah percobaan

  lcd.clear();
  lcd.print("Access Denied"); //lcd menampilkan akses ditolak

  setColor(255, 0, 0); //rgb merah menyala
  tone(buzzer, 500, 200); // buzzer berbunyi dengan frekuensi 500 Hz selama 200 ms
  delay(200); 
  tone(buzzer, 500, 200); // buzzer berbunyi lagi dengan frekuensi 500 Hz selama 200 ms untuk memberikan efek bunyi yang lebih panjang

  if (attempt >= 3) {
    locked = true;
    lcd.clear();
    lcd.print("LOCKED!");
  } // apabila jumlah percobaan sudah mencapai 3 kali, sistem akan terkunci dan lcd menampilkan status terkunci

  delay(800); // memberikan jeda sebelum kembali ke tampilan awal (apabila percobaan belum mencapai 3 kali)

  setColor(0, 0, 255); //rgb biru menyala kembali

  lcd.clear();
  lcd.print("Enter Password"); //lcd menampilkan pesan awal kembali
}

// RESET SYSTEM
void resetSystem() {
  locked = false; // membuka kunci sistem
  doorOpen = false; // memastikan pintu dalam keadaan tertutup
  attempt = 0; // reset jumlah percobaan
  inputPassword = ""; //reset input password

  noTone(buzzer); // mematikan buzzer
  door.write(0); // mengatur servo ke posisi tertutup (0 derajat)
  lastPotVal = -1; // reset memori posisi terakhir untuk deteksi perubahan potensiometer

  setColor(0, 0, 255);

  lcd.clear();
  lcd.print("RESET...");
  delay(500);

  lcd.clear();
  lcd.print("Enter Password");
}

// BEEP INPUT
void beep() {
  tone(buzzer, 800, 100); // buzzer berbunyi dengan frekuensi 800 Hz selama 100 ms untuk memberikan umpan balik saat tombol ditekan
}

// RGB FUNCTION
void setColor(int r, int g, int b) {
  analogWrite(RED, r); // mengatur intensitas warna merah
  analogWrite(GREEN, g); // mengatur intensitas warna hijau
  analogWrite(BLUE, b); // mengatur intensitas warna biru
}