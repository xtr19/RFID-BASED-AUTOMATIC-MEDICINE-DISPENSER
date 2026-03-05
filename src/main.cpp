#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <MFRC522.h>
#include <RTClib.h>

#define SS_PIN   5    // RFID SDA  -> GPIO 5
#define RST_PIN  13   // RFID RST  -> GPIO 13

#define RED_LED   2   // Red LED   -> GPIO 2
#define GREEN_LED 4   // Green LED -> GPIO 4
#define BUZZER    32  // Buzzer    -> GPIO 32

// Servo signal pins (for future use)
#define SERVO1_PIN 25
#define SERVO2_PIN 26
#define SERVO3_PIN 27

MFRC522 rfid(SS_PIN, RST_PIN);
RTC_DS3231 rtc;

int alarmHour = 21;
int alarmMinute = 21;

bool alarmActive = false;

// Your card UID (scanned: 69 A2 C7 01)
byte allowedUID[4] = {0x69, 0xA2, 0xC7, 0x01};

bool checkCard() {
  for (byte i = 0; i < 4; i++) {
    if (rfid.uid.uidByte[i] != allowedUID[i]) {
      return false;
    }
  }
  return true;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BUZZER, LOW);

  Wire.begin();
  SPI.begin();

  rfid.PCD_Init();
  delay(500);

  // Verify RFID module
  byte version = rfid.PCD_ReadRegister(rfid.VersionReg);
  Serial.print("MFRC522 Firmware: 0x");
  Serial.println(version, HEX);

  if (version == 0x00 || version == 0xFF) {
    Serial.println("ERROR: MFRC522 not detected!");
    while (true) { delay(1000); }
  }

  if (!rtc.begin()) {
    Serial.println("ERROR: RTC not detected!");
    while (true) { delay(1000); }
  }

  // Upload once with this line uncommented, then comment it back!
  rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

  Serial.println("System Ready");
}

void loop() {
  DateTime now = rtc.now();

  Serial.print("Time: ");
  Serial.print(now.hour());
  Serial.print(":");
  if (now.minute() < 10) Serial.print("0");
  Serial.println(now.minute());

  if (now.hour() == alarmHour && now.minute() == alarmMinute) {
    alarmActive = true;
  }

  if (alarmActive) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);
    Serial.println("Medicine Time! Scan your card...");

    if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {

      if (checkCard()) {
        Serial.println(">> Correct Card - Dispensing medicine");

        digitalWrite(BUZZER, LOW);
        digitalWrite(RED_LED, LOW);
        digitalWrite(GREEN_LED, HIGH);

        // TODO: Add servo dispensing here later

        delay(3000);
        digitalWrite(GREEN_LED, LOW);

        alarmActive = false;
      }
      else {
        Serial.println(">> Wrong Card!");

        // Triple beep for wrong card
        for (int i = 0; i < 3; i++) {
          digitalWrite(BUZZER, HIGH);
          delay(200);
          digitalWrite(BUZZER, LOW);
          delay(200);
        }
        digitalWrite(BUZZER, HIGH);  // Resume alarm buzzer
      }

      rfid.PICC_HaltA();
      rfid.PCD_StopCrypto1();
    }
  }

  delay(alarmActive ? 100 : 1000);
}