#include <Adafruit_LiquidCrystal.h>
#include <Servo.h>

// LCD
Adafruit_LiquidCrystal lcd(0);

// SERVO
Servo door;

// PIN
const int btn1 = 5;
const int btn2 = 4;
const int btn3 = 3;
const int btnReset = 2;

const int buzzer = 8;
const int servoPin = 9;

// POT
const int POT = A0;

// RGB
#define RED 10
#define GREEN 6
#define BLUE 11

// PASSWORD
String inputPassword = "";
String correctPassword = "123";

// STATE
int attempt = 0;
bool locked = false;
bool doorOpen = false;
int lastPotVal = -1;

// ================= SETUP =================
void setup() {
  lcd.begin(16, 2);
  lcd.setBacklight(1);

  pinMode(btn1, INPUT_PULLUP);
  pinMode(btn2, INPUT_PULLUP);
  pinMode(btn3, INPUT_PULLUP);
  pinMode(btnReset, INPUT_PULLUP);

  pinMode(buzzer, OUTPUT);

  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BLUE, OUTPUT);

  setColor(0, 0, 255); // standby

  door.attach(servoPin);
  door.write(0);

  lcd.setCursor(0,0);
  lcd.print("Enter Password");
}

// ================= LOOP =================
void loop() {

  int potVal = analogRead(POT);
  if (abs(potVal - lastPotVal) > 10) {
    
    int angle = map(potVal, 0, 1023, 0, 90);

    // ===== SERVO CONTROL (HANDLE DALAM) =====
    door.write(angle);
    
    lastPotVal = potVal; // Perbarui memori posisi terakhir

    // ===== DETEKSI STATUS PINTU =====
    if (angle > 70) {
      doorOpen = true;
    } 
    else if (angle < 20) {
      // pintu ditutup → balik ke mode lock
      if (doorOpen == true) {
        doorOpen = false;
        inputPassword = "";

        lcd.clear();
        lcd.print("Enter Password");

        setColor(0, 0, 255);
      }
    }
  }

  // ===== RESET (SELALU AKTIF) =====
  if (digitalRead(btnReset) == LOW) {
    resetSystem();
    while(digitalRead(btnReset) == LOW);
  }

  // ===== LOCK MODE =====
  if (locked) {
    lcd.setCursor(0,1);
    lcd.print("SYSTEM LOCKED ");

    setColor(255, 0, 0);
    tone(buzzer, 1000);
    return;
  }

  // ===== INPUT PASSWORD (HANYA SAAT TERTUTUP) =====
  if (!doorOpen) {

    if (digitalRead(btn1) == LOW) {
      inputPassword += "1";
      setColor(255, 255, 0);
      beep();
      while(digitalRead(btn1) == LOW);
    }

    if (digitalRead(btn2) == LOW) {
      inputPassword += "2";
      setColor(255, 255, 0);
      beep();
      while(digitalRead(btn2) == LOW);
    }

    if (digitalRead(btn3) == LOW) {
      inputPassword += "3";
      setColor(255, 255, 0);
      beep();
      while(digitalRead(btn3) == LOW);
    }

    lcd.setCursor(0,1);
    lcd.print("Input: " + inputPassword + "   ");

    // ===== VALIDASI =====
    if (inputPassword.length() == 3) {

      if (inputPassword == correctPassword) {
        accessGranted();
      } else {
        accessDenied();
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
  lcd.print("Access Granted");

  setColor(0, 255, 0);
  tone(buzzer, 2000, 200);

  door.write(90);
  doorOpen = true;
}

// ACCESS DENIED
void accessDenied() {
  attempt++;

  lcd.clear();
  lcd.print("Access Denied");

  setColor(255, 0, 0);
  tone(buzzer, 500, 200);
  delay(200);
  tone(buzzer, 500, 200);

  if (attempt >= 3) {
    locked = true;
    lcd.clear();
    lcd.print("LOCKED!");
  }

  delay(800);

  setColor(0, 0, 255);

  lcd.clear();
  lcd.print("Enter Password");
}

// RESET SYSTEM
void resetSystem() {
  locked = false;
  doorOpen = false;
  attempt = 0;
  inputPassword = "";

  noTone(buzzer);
  door.write(0);
  lastPotVal = -1;

  setColor(0, 0, 255);

  lcd.clear();
  lcd.print("RESET...");
  delay(500);

  lcd.clear();
  lcd.print("Enter Password");
}

// BEEP INPUT
void beep() {
  tone(buzzer, 800, 100);
}

// RGB FUNCTION
void setColor(int r, int g, int b) {
  analogWrite(RED, r);
  analogWrite(GREEN, g);
  analogWrite(BLUE, b);
}