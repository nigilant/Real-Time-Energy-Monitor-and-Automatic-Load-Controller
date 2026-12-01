#include "secrets.h"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// =====================================================
// WIFI
// =====================================================

char ssid[] = WIFI_SSID;
char pass[] = WIFI_PASS;

// =====================================================
// LCD
// =====================================================

LiquidCrystal_I2C lcd(0x27, 16, 2);

// =====================================================
// BLYNK
// =====================================================

BlynkTimer timer;

// =====================================================
// RELAY
// =====================================================

// Relay IN1 is connected to GPIO 27
#define RELAY_PIN 27

// Your relay module is ACTIVE LOW
// LOW  = Relay ON
// HIGH = Relay OFF

// =====================================================
// DEMO MODE
// =====================================================

#define DEMO_MODE true

// =====================================================
// FSM STATES
// =====================================================

enum SystemState {
  NORMAL,
  WARNING,
  OVERLOAD,
  CUT_OFF,
  RECOVERY
};

SystemState currentState = NORMAL;

// =====================================================
// SIMULATED MEASUREMENTS
// =====================================================

float voltage = 230.0;
float current = 0.0;
float power = 0.0;
float energy = 0.0;

// =====================================================
// FSM THRESHOLDS
// =====================================================

// These are DEMO values, not final real-world thresholds.

const float WARNING_POWER = 80.0;
const float OVERLOAD_POWER = 100.0;
const float CUTOFF_POWER = 120.0;

// Recovery threshold
const float RECOVERY_POWER = 70.0;

// =====================================================
// DEMO POWER PROFILE
// =====================================================

// Each stage lasts 10 seconds.

unsigned long demoStartTime = 0;

// =====================================================
// ENERGY TIMING
// =====================================================

unsigned long previousMillis = 0;

// =====================================================
// STATE NAME
// =====================================================

String getStateName() {

  switch (currentState) {

    case NORMAL:
      return "NORMAL";

    case WARNING:
      return "WARNING";

    case OVERLOAD:
      return "OVERLOAD";

    case CUT_OFF:
      return "CUT OFF";

    case RECOVERY:
      return "RECOVERY";
  }

  return "UNKNOWN";
}

// =====================================================
// SIMULATED POWER
// =====================================================

float getDemoPower() {

  unsigned long elapsed =
      (millis() - demoStartTime) / 1000;

  int stage = elapsed / 10;

  stage = stage % 5;

  switch (stage) {

    // 0 - NORMAL
    case 0:
      return 50.0;

    // 1 - WARNING
    case 1:
      return 90.0;

    // 2 - OVERLOAD
    case 2:
      return 110.0;

    // 3 - CUT-OFF
    case 3:
      return 130.0;

    // 4 - RECOVERY
    case 4:
      return 50.0;
  }

  return 50.0;
}

// =====================================================
// FSM
// =====================================================

void updateFSM() {

  switch (currentState) {

    // -------------------------------------------------
    // NORMAL
    // -------------------------------------------------

    case NORMAL:

      if (power >= CUTOFF_POWER) {

        currentState = CUT_OFF;

      }
      else if (power >= OVERLOAD_POWER) {

        currentState = OVERLOAD;

      }
      else if (power >= WARNING_POWER) {

        currentState = WARNING;
      }

      break;


    // -------------------------------------------------
    // WARNING
    // -------------------------------------------------

    case WARNING:

      if (power >= CUTOFF_POWER) {

        currentState = CUT_OFF;

      }
      else if (power >= OVERLOAD_POWER) {

        currentState = OVERLOAD;

      }
      else if (power < WARNING_POWER) {

        currentState = NORMAL;
      }

      break;


    // -------------------------------------------------
    // OVERLOAD
    // -------------------------------------------------

    case OVERLOAD:

      if (power >= CUTOFF_POWER) {

        currentState = CUT_OFF;

      }
      else if (power < WARNING_POWER) {

        currentState = RECOVERY;
      }

      break;


    // -------------------------------------------------
    // CUT OFF
    // -------------------------------------------------

    case CUT_OFF:

      // Relay remains OFF until power becomes safe

      if (power <= RECOVERY_POWER) {

        currentState = RECOVERY;
      }

      break;


    // -------------------------------------------------
    // RECOVERY
    // -------------------------------------------------

    case RECOVERY:

      if (power >= CUTOFF_POWER) {

        currentState = CUT_OFF;

      }
      else if (power >= OVERLOAD_POWER) {

        currentState = OVERLOAD;

      }
      else if (power >= WARNING_POWER) {

        currentState = WARNING;

      }
      else if (power <= RECOVERY_POWER) {

        currentState = NORMAL;
      }

      break;
  }
}

// =====================================================
// RELAY CONTROL
// =====================================================

void controlRelay() {

  if (currentState == CUT_OFF) {

    // CUT-OFF state
    // Relay OFF

    digitalWrite(RELAY_PIN, HIGH);

  }
  else {

    // NORMAL / WARNING / OVERLOAD / RECOVERY
    // Relay ON

    digitalWrite(RELAY_PIN, LOW);
  }
}

// =====================================================
// ENERGY
// =====================================================

void calculateEnergy() {

  unsigned long currentMillis = millis();

  float elapsedHours =
      (currentMillis - previousMillis) / 3600000.0;

  previousMillis = currentMillis;

  energy += (power * elapsedHours) / 1000.0;
}

// =====================================================
// LCD
// =====================================================

void updateLCD() {

  lcd.clear();

  lcd.setCursor(0, 0);

  lcd.print("P:");
  lcd.print(power, 0);
  lcd.print("W ");

  lcd.print("I:");
  lcd.print(current, 2);

  lcd.setCursor(0, 1);

  lcd.print(getStateName());
}

// =====================================================
// BLYNK
// =====================================================

void sendToBlynk() {

  // ---------------------------------------------
  // DEMO MEASUREMENTS
  // ---------------------------------------------

  if (DEMO_MODE) {

    power = getDemoPower();

    voltage = 230.0;

    current = power / voltage;
  }

  // ---------------------------------------------
  // FSM
  // ---------------------------------------------

  updateFSM();

  // ---------------------------------------------
  // RELAY CONTROL
  // ---------------------------------------------

  controlRelay();

  // ---------------------------------------------
  // ENERGY
  // ---------------------------------------------

  calculateEnergy();

  // ---------------------------------------------
  // BLYNK
  // ---------------------------------------------

  Blynk.virtualWrite(V0, voltage);

  Blynk.virtualWrite(V1, current * 1000.0);

  Blynk.virtualWrite(V2, power);

  Blynk.virtualWrite(V3, energy);

  // FSM state
  Blynk.virtualWrite(V4, getStateName());

  // ---------------------------------------------
  // SERIAL MONITOR
  // ---------------------------------------------

  Serial.println();
  Serial.println("==============================");

  Serial.print("Mode: ");
  Serial.println(DEMO_MODE ? "DEMO" : "REAL");

  Serial.print("Voltage: ");
  Serial.print(voltage, 1);
  Serial.println(" V");

  Serial.print("Current: ");
  Serial.print(current, 3);
  Serial.println(" A");

  Serial.print("Power: ");
  Serial.print(power, 1);
  Serial.println(" W");

  Serial.print("Energy: ");
  Serial.print(energy, 4);
  Serial.println(" kWh");

  Serial.print("FSM State: ");
  Serial.println(getStateName());

  Serial.print("Relay: ");

  if (currentState == CUT_OFF) {
    Serial.println("OFF");
  }
  else {
    Serial.println("ON");
  }

  Serial.print("Load: ");

  if (currentState == CUT_OFF) {
    Serial.println("OFF");
  }
  else {
    Serial.println("ON");
  }

  Serial.println("==============================");

  // ---------------------------------------------
  // LCD
  // ---------------------------------------------

  updateLCD();
}

// =====================================================
// SETUP
// =====================================================

void setup() {

  Serial.begin(115200);

  // ADC configuration
  analogReadResolution(12);

  // =================================================
  // RELAY INITIALIZATION
  // =================================================

  pinMode(RELAY_PIN, OUTPUT);

  // Start with relay ON because initial state is NORMAL
  // Active LOW relay
  digitalWrite(RELAY_PIN, LOW);

  // =================================================
  // LCD
  // =================================================

  Wire.begin(21, 22);

  lcd.init();

  lcd.backlight();

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Energy Monitor");

  lcd.setCursor(0, 1);
  lcd.print("DEMO + FSM");

  delay(2000);

  // =================================================
  // WIFI + BLYNK
  // =================================================

  Blynk.begin(
    BLYNK_AUTH_TOKEN,
    ssid,
    pass
  );

  // =================================================
  // START DEMO
  // =================================================

  demoStartTime = millis();

  previousMillis = millis();

  // Update every 1 second
  timer.setInterval(1000L, sendToBlynk);

  lcd.clear();
}

// =====================================================
// LOOP
// =====================================================

void loop() {

  Blynk.run();

  timer.run();
}