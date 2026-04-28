#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

#define SERVO_PIN    9
#define SERVO_CLOSED 0
#define SERVO_OPEN   90
#define LOCK_DELAY   5000

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo lockServo;

bool doorOpen = false;
unsigned long openStartTime = 0;

void lcdShowWelcome() {
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("== SMART  LOCK ==");
//   lcd.setCursor(0, 1); lcd.print("E=ouvrir F=fermer");
}

void lcdShowOpen() {
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print(" PORTE  OUVERTE ");
  lcd.setCursor(0, 1); lcd.print("  Bienvenue !   ");
}

void lcdShowClosed() {
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("  PORTE FERMEE  ");
  //lcd.setCursor(0, 1); lcd.print("E=ouvrir F=fermer");
}

void openDoor() {
  doorOpen = true;
  openStartTime = millis();
  lockServo.write(SERVO_OPEN);
  lcdShowOpen();
  Serial.println(">>> PORTE OUVERTE - fermeture dans 5s");
}

void closeDoor() {
  doorOpen = false;
  lockServo.write(SERVO_CLOSED);
  lcdShowClosed();
  Serial.println(">>> PORTE FERMEE  [E pour ouvrir]");
}

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  lockServo.attach(SERVO_PIN);
  lockServo.write(SERVO_CLOSED);

  lcdShowWelcome();

//   Serial.println("=========================");
//   Serial.println("  E = Ouvrir la porte");
//   Serial.println("  F = Fermer la porte");
//   Serial.println("=========================");
}

void loop() {
  if (doorOpen && millis() - openStartTime >= LOCK_DELAY) {
    Serial.println("[AUTO] Fermeture automatique !");
    closeDoor();
  }

  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'e' || c == 'E') {
      if (!doorOpen) openDoor();
      else Serial.println("[INFO] Porte deja ouverte.");
    }
    else if (c == 'f' || c == 'F') {
      if (doorOpen) closeDoor();
      else Serial.println("[INFO] Porte deja fermee.");
    }
  }
}