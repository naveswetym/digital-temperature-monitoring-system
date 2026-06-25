/*
 * ============================================================
 *   DIGITAL TEMPERATURE MONITORING SYSTEM
 * ============================================================
 * Author     : Naveswety M
 * College    : Sathyabama Institute of Science and Technology
 * Board      : Arduino UNO
 * Simulation : Wokwi
 *
 * Description:
 *   Monitors ambient temperature using a DS18B20 digital
 *   temperature sensor. Displays live readings on a 16x2 I2C
 *   LCD and indicates temperature zones using a 3-colour LED
 *   system (Green / Yellow / Red). Triggers a buzzer alert
 *   when temperature exceeds 50°C.
 *
 * Temperature Zones:
 *   Below  0°C  → VERY COLD  (Green LED blinks)
 *    0–15°C     → COOL       (Green LED ON)
 *   15–35°C     → WARM       (Yellow LED ON)
 *   35–50°C     → HOT        (Red LED ON)
 *   Above 50°C  → HOT ALERT  (Red LED blinks + Buzzer)
 *
 * Components:
 *   - Arduino UNO
 *   - DS18B20 Digital Temperature Sensor
 *   - 16x2 I2C LCD Display
 *   - Green, Yellow, Red LEDs
 *   - Buzzer
 *
 * Pin Configuration:
 *   Pin 2       → DS18B20 Data (OneWire bus)
 *   Pin 6       → Green LED
 *   Pin 7       → Yellow LED
 *   Pin 8       → Red LED
 *   Pin 9       → Buzzer
 *   SDA/SCL     → I2C LCD (address 0x27)
 * ============================================================
 */

#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ── OneWire & Sensor Setup ───────────────────────────────────
#define ONE_WIRE_BUS 2

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// ── LCD Setup ────────────────────────────────────────────────
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ── Pin Definitions ──────────────────────────────────────────
const int greenLED  = 6;
const int yellowLED = 7;
const int redLED    = 8;
const int buzzer    = 9;

// ============================================================
void setup() {
  pinMode(greenLED,  OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED,    OUTPUT);
  pinMode(buzzer,    OUTPUT);

  sensors.begin();

  lcd.init();
  lcd.backlight();

  // Splash screen
  lcd.setCursor(0, 0);
  lcd.print("Digital Temp");
  lcd.setCursor(0, 1);
  lcd.print("Monitoring");
  delay(2000);
  lcd.clear();

  Serial.begin(9600);
}

// ── Helper: turn off all LEDs and buzzer ─────────────────────
void clearOutputs() {
  digitalWrite(greenLED,  LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(redLED,    LOW);
  noTone(buzzer);
}

// ============================================================
void loop() {

  // ── Read temperature from DS18B20 ────────────────────────
  sensors.requestTemperatures();
  float temp = sensors.getTempCByIndex(0);

  // Display temperature on LCD row 0
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temp, 1);
  lcd.print((char)223);   // Degree symbol °
  lcd.print("C   ");

  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.println(" C");

  // ── Zone 1: Below 0°C — VERY COLD ────────────────────────
  if (temp < 0) {
    clearOutputs();
    lcd.setCursor(0, 1);
    lcd.print("VERY COLD    ");

    // Blink green LED to indicate abnormally cold
    digitalWrite(greenLED, HIGH);
    delay(500);
    digitalWrite(greenLED, LOW);
    delay(500);
  }

  // ── Zone 2: 0–15°C — COOL ────────────────────────────────
  else if (temp >= 0 && temp < 15) {
    clearOutputs();
    digitalWrite(greenLED, HIGH);

    lcd.setCursor(0, 1);
    lcd.print("COOL         ");
    delay(1000);
  }

  // ── Zone 3: 15–35°C — WARM (Normal) ─────────────────────
  else if (temp >= 15 && temp < 35) {
    clearOutputs();
    digitalWrite(yellowLED, HIGH);

    lcd.setCursor(0, 1);
    lcd.print("WARM         ");
    delay(1000);
  }

  // ── Zone 4: 35–50°C — HOT ────────────────────────────────
  else if (temp >= 35 && temp <= 50) {
    clearOutputs();
    digitalWrite(redLED, HIGH);

    lcd.setCursor(0, 1);
    lcd.print("HOT          ");
    delay(1000);
  }

  // ── Zone 5: Above 50°C — CRITICAL ALERT ──────────────────
  else {
    clearOutputs();
    lcd.setCursor(0, 1);
    lcd.print("HOT ALERT!   ");

    // Blink red LED and sound buzzer
    digitalWrite(redLED, HIGH);
    tone(buzzer, 1000);
    delay(500);
    digitalWrite(redLED, LOW);
    noTone(buzzer);
    delay(500);
  }
}
