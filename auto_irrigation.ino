/*
 * Auto Irrigation System
 * -----------------------
 * Reads soil moisture with a capacitive/resistive soil sensor and switches
 * a water pump (through a relay module) on when the soil is dry, and off
 * once it is wet enough. Hysteresis (separate dry/wet thresholds) prevents
 * the pump from rapidly switching on and off near a single threshold.
 *
 * Author: Puneet Singh
 */

// ---- Pin configuration ----
const int SOIL_SENSOR_PIN = A0;  // Analog output of soil moisture sensor
const int RELAY_PIN       = 7;   // Relay module input (drives the pump)
const int LED_PIN         = 13;  // On-board LED mirrors pump state

// ---- Thresholds (ADC counts, 0-1023) ----
// For typical resistive sensors: dry soil reads HIGH, wet soil reads LOW.
// Calibrate these for your sensor by noting readings in dry and wet soil.
const int DRY_THRESHOLD = 600;  // Above this -> soil is dry, start watering
const int WET_THRESHOLD = 400;  // Below this -> soil is wet, stop watering

// ---- Safety / timing ----
const unsigned long MAX_PUMP_TIME_MS = 30000;  // Never run pump > 30 s at once
const int SAMPLE_COUNT   = 10;                 // Average readings to reduce noise
const int LOOP_DELAY_MS  = 1000;               // Check soil once per second

bool pumpOn = false;
unsigned long pumpStartTime = 0;

int readSoilMoisture() {
  long total = 0;
  for (int i = 0; i < SAMPLE_COUNT; i++) {
    total += analogRead(SOIL_SENSOR_PIN);
    delay(10);
  }
  return total / SAMPLE_COUNT;
}

void setPump(bool on) {
  pumpOn = on;
  // Most relay modules are active-LOW: LOW energises the relay.
  digitalWrite(RELAY_PIN, on ? LOW : HIGH);
  digitalWrite(LED_PIN, on ? HIGH : LOW);
  if (on) {
    pumpStartTime = millis();
  }
  Serial.println(on ? "Pump ON - watering..." : "Pump OFF");
}

void setup() {
  Serial.begin(9600);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  setPump(false);  // Always start with the pump off
  Serial.println("Auto irrigation system ready.");
}

void loop() {
  int moisture = readSoilMoisture();

  Serial.print("Soil moisture reading: ");
  Serial.print(moisture);
  Serial.print(" | Pump: ");
  Serial.println(pumpOn ? "ON" : "OFF");

  if (!pumpOn && moisture > DRY_THRESHOLD) {
    setPump(true);
  } else if (pumpOn && moisture < WET_THRESHOLD) {
    setPump(false);
  }

  // Safety cut-off: if the sensor fails or the tank is empty, don't let
  // the pump run forever.
  if (pumpOn && (millis() - pumpStartTime > MAX_PUMP_TIME_MS)) {
    Serial.println("Safety cut-off: max pump run time reached.");
    setPump(false);
  }

  delay(LOOP_DELAY_MS);
}
