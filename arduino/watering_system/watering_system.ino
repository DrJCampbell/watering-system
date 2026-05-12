/*
  Plant Watering System - Arduino Nano

  Default mode:
  - Open solenoid valve for VALVE_OPEN_MS every WATER_INTERVAL_MS.

  Optional moisture mode:
  - Set ENABLE_MOISTURE_MODE to true.
  - Water only when analog reading indicates dry soil.

  Power keepalive:
  - KEEPALIVE_LED_PIN pulses on/off at KEEPALIVE_ON_MS / KEEPALIVE_OFF_MS to
    prevent a USB battery pack from cutting power due to low idle current.

  Status LED:
  - STATUS_LED_PIN blinks at STATUS_LED_ON_MS / STATUS_LED_OFF_MS while the
    valve is open, providing a visual indication that the valve is active.
*/

const int VALVE_PIN = 8;           // Digital output to MOSFET/transistor gate/base driver
const int MOISTURE_PIN = A0;       // Optional soil moisture analog input
const int KEEPALIVE_LED_PIN = 7;   // LED to keep USB battery pack active
const int STATUS_LED_PIN = 6;      // LED that mirrors solenoid valve state

const unsigned long WATER_INTERVAL_MS = 24UL * 60UL * 60UL * 1000UL; // 24 hours
const unsigned long VALVE_OPEN_MS = 1200UL * 1000UL;                 // 20 minutes (20*60 seconds)

// Keepalive LED timing: 10 s on, 10 s off (20 s total cycle)
const unsigned long KEEPALIVE_ON_MS  = 10UL * 1000UL;
const unsigned long KEEPALIVE_OFF_MS = 10UL * 1000UL;

// Status LED blink timing while valve is open
const unsigned long STATUS_LED_ON_MS  = 2UL * 1000UL;
const unsigned long STATUS_LED_OFF_MS = 2UL * 1000UL;

const bool ENABLE_MOISTURE_MODE = false;
const int MOISTURE_DRY_THRESHOLD = 520; // Tune during calibration

unsigned long lastWaterStartMs = 0;
unsigned long cycleCount = 0;

bool keepaliveLedOn = false;
unsigned long lastKeepaliveToggleMs = 0;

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

  // Blink status LED while valve is open
  unsigned long valveStartMs = millis();
  bool statusLedOn = true;
  unsigned long lastStatusToggleMs = valveStartMs;
  digitalWrite(STATUS_LED_PIN, HIGH);

  while ((millis() - valveStartMs) < VALVE_OPEN_MS) {
    unsigned long now = millis();
    unsigned long statusDuration = statusLedOn ? STATUS_LED_ON_MS : STATUS_LED_OFF_MS;
    if ((now - lastStatusToggleMs) >= statusDuration) {
      statusLedOn = !statusLedOn;
      digitalWrite(STATUS_LED_PIN, statusLedOn ? HIGH : LOW);
      lastStatusToggleMs = now;
    }
  }

  setValve(false);
  digitalWrite(STATUS_LED_PIN, LOW);

  Serial.print("Completed cycle #");
  Serial.print(cycleCount);
  Serial.print(" (valve open ms: ");
  Serial.print(VALVE_OPEN_MS);
  Serial.println(")");
}

void setup() {
  pinMode(VALVE_PIN, OUTPUT);
  setValve(false);

  pinMode(KEEPALIVE_LED_PIN, OUTPUT);
  digitalWrite(KEEPALIVE_LED_PIN, LOW);

  pinMode(STATUS_LED_PIN, OUTPUT);
  digitalWrite(STATUS_LED_PIN, LOW);

  pinMode(MOISTURE_PIN, INPUT);

  Serial.begin(9600);

  Serial.println("Plant watering system started.");
  Serial.print("Mode: ");
  Serial.println(ENABLE_MOISTURE_MODE ? "moisture-aware" : "fixed-interval");
  
  if (ENABLE_MOISTURE_MODE) {
    if (shouldWaterByMoisture()) {
      performWateringCycle();
    } else {
      Serial.println("Skipping cycle: soil is sufficiently moist.");
    }
  } else {
    performWateringCycle();
  }
  
  lastWaterStartMs = millis();
}

void loop() {
  unsigned long now = millis();

  // Keepalive LED: pulse on/off to maintain USB battery pack activity
  unsigned long keepaliveDuration = keepaliveLedOn ? KEEPALIVE_ON_MS : KEEPALIVE_OFF_MS;
  if ((now - lastKeepaliveToggleMs) >= keepaliveDuration) {
    keepaliveLedOn = !keepaliveLedOn;
    digitalWrite(KEEPALIVE_LED_PIN, keepaliveLedOn ? HIGH : LOW);
    lastKeepaliveToggleMs = now;
  }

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
