// Traffic Light with Motion Sensor + LCD + Countdown - Arduino UNO Q
// Red on D2, Yellow on D3, Green on D4, PIR sensor OUT on D5
// LCD (I2C backpack) on SDA / SCL

#include <Wire.h>
#include <LiquidCrystal_PCF8574.h>
#include <Arduino_RouterBridge.h>

const int RED_PIN    = 2;
const int YELLOW_PIN = 3;
const int GREEN_PIN  = 4;
const int MOTION_PIN = 5;

const unsigned long YELLOW_TIME   = 2000;
const unsigned long RED_HOLD_TIME = 5000;

LiquidCrystal_PCF8574 lcd(0x27);

bool isRed = false;
unsigned long lastMotionTime = 0;
int lastShownSeconds = -1;

volatile bool shutdownRequested = false;  // Set by Python when the app is stopping

// Called by Python through the Bridge. Only sets a flag, and loop() does the
// actual clearing, so the LCD is never used from two places at once.
void requestShutdown() {
  shutdownRequested = true;
}

void printCentered(const char* text, int row) {
  lcd.setCursor(0, row);
  lcd.print("                ");
  lcd.setCursor((16 - strlen(text)) / 2, row);
  lcd.print(text);
}

void setLight(int pinToTurnOn, const char* word) {
  digitalWrite(RED_PIN,    LOW);
  digitalWrite(YELLOW_PIN, LOW);
  digitalWrite(GREEN_PIN,  LOW);
  digitalWrite(pinToTurnOn, HIGH);

  lcd.clear();
  printCentered(word, 0);
  lastShownSeconds = -1;
}

void showCountdown(int secondsLeft) {
  if (secondsLeft == lastShownSeconds) return;
  char text[17];
  snprintf(text, sizeof(text), "Green in %d s", secondsLeft);
  printCentered(text, 1);
  lastShownSeconds = secondsLeft;
}

void setup() {
  pinMode(RED_PIN,    OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
  pinMode(GREEN_PIN,  OUTPUT);
  pinMode(MOTION_PIN, INPUT);

  Wire.begin();
  lcd.begin(16, 2);
  lcd.setBacklight(255);

  Bridge.begin();
  Bridge.provide("shutdown_display", requestShutdown);

  setLight(GREEN_PIN, "GO");
}

void loop() {
  if (shutdownRequested) {
    digitalWrite(RED_PIN,    LOW);
    digitalWrite(YELLOW_PIN, LOW);
    digitalWrite(GREEN_PIN,  LOW);
    lcd.clear();
    lcd.setBacklight(0);
    while (true) { delay(100); }  // Do nothing until the app stops
  }

  bool motionDetected = (digitalRead(MOTION_PIN) == HIGH);

  if (motionDetected) {
    lastMotionTime = millis();
    if (!isRed) {
      setLight(YELLOW_PIN, "WAIT");
      delay(YELLOW_TIME);
      setLight(RED_PIN, "STOP");
      isRed = true;
      lastMotionTime = millis();
    }
  }

  if (isRed) {
    unsigned long elapsed = millis() - lastMotionTime;
    if (!motionDetected && elapsed >= RED_HOLD_TIME) {
      setLight(GREEN_PIN, "GO");
      isRed = false;
    } else {
      int secondsLeft = (RED_HOLD_TIME - elapsed + 999) / 1000;
      showCountdown(secondsLeft);
    }
  }

  delay(50);
}