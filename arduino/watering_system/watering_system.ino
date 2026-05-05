/*
  Plant Watering System - Arduino Uno

  Default mode:
  - Open solenoid valve for VALVE_OPEN_MS every WATER_INTERVAL_MS.

  Optional moisture mode:
  - Set ENABLE_MOISTURE_MODE to true.
  - Water only when analog reading indicates dry soil.
*/

const int VALVE_PIN = 8;           // Digital output to MOSFET/transistor gate/base driver
const int MOISTURE_PIN = A0;       // Optional soil moisture analog input

const unsigned long WATER_INTERVAL_MS = 24UL * 60UL * 60UL * 1000UL; // 24 hours
const unsigned long VALVE_OPEN_MS = 10UL * 1000UL;                   // 10 seconds

const bool ENABLE_MOISTURE_MODE = false;
const int MOISTURE_DRY_THRESHOLD = 520; // Tune during calibration

unsigned long lastWaterStartMs = 0;
unsigned long cycleCount = 0;

void setValve(bool open) {
  digitalWrite(VALVE_PIN, open ? HIGH : LOW);
}

bool shouldWaterByMoisture() {
  int moistureValue = analogRead(MOISTURE_PIN);

  // Many resistive modules read higher values for drier soil,
  // but this can vary by sensor model and board trim pot.
  Serial.print("Moisture reading: ");
  Serial.println(moistureValue);

  return moistureValue >= MOISTURE_DRY_THRESHOLD;
}

void performWateringCycle() {
  cycleCount++;

  Serial.print("Starting watering cycle #");
  Serial.println(cycleCount);

  setValve(true);
  delay(VALVE_OPEN_MS);
  setValve(false);

  Serial.print("Completed cycle #");
  Serial.print(cycleCount);
  Serial.print(" (valve open ms: ");
  Serial.print(VALVE_OPEN_MS);
  Serial.println(")");
}

void setup() {
  pinMode(VALVE_PIN, OUTPUT);
  setValve(false);

  pinMode(MOISTURE_PIN, INPUT);

  Serial.begin(9600);
  while (!Serial) {
    ;
  }

  Serial.println("Plant watering system started.");
  Serial.print("Mode: ");
  Serial.println(ENABLE_MOISTURE_MODE ? "moisture-aware" : "fixed-interval");

  lastWaterStartMs = millis();
}

void loop() {
  unsigned long now = millis();

  if ((now - lastWaterStartMs) >= WATER_INTERVAL_MS) {
    lastWaterStartMs = now;

    if (ENABLE_MOISTURE_MODE) {
      if (shouldWaterByMoisture()) {
        performWateringCycle();
      } else {
        Serial.println("Skipping cycle: soil is sufficiently moist.");
      }
    } else {
      performWateringCycle();
    }
  }
}
