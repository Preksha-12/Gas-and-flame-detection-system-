/*
 * Gas and Flame Detection System
 * Course  : UE23CS251B - Microprocessors and Computer Architecture (MPCA)
 * Section : G, Team No. 6, 4th Semester
 * Team    : Preksha       (PES2UG23CS443)
 *           Prathama P.B. (PES2UG23CS439)
 *           Priyanka S.N. (PES2UG23CS451)
 *
 * Description:
 *   Monitors gas levels (MQ-2), flame presence (IR sensor), and temperature
 *   (DHT11). Triggers a buzzer and LED indicators when hazardous conditions
 *   are detected. Prints real-time readings to the Serial Monitor.
 *
 * Components:
 *   - Arduino Uno
 *   - MQ-2 Gas Sensor        (Analog pin A0)
 *   - IR Flame Sensor         (Digital pin 2)
 *   - DHT11 Temperature Sensor(Digital pin 3)
 *   - Buzzer                  (Digital pin 8)
 *   - Red LED  (Gas/Flame)    (Digital pin 9)
 *   - Yellow LED (Temp)       (Digital pin 10)
 *   - Breadboard + Jumper wires
 */

#include <DHT.h>

// ── Pin Definitions ──────────────────────────────────────────────────────────
#define MQ2_PIN        A0   // MQ-2 analog output
#define FLAME_PIN       2   // IR flame sensor (LOW = flame detected)
#define DHT_PIN         3   // DHT11 data pin
#define BUZZER_PIN      8   // Buzzer
#define LED_GAS_PIN     9   // Red LED  — gas or flame alert
#define LED_TEMP_PIN   10   // Yellow LED — high temperature alert

// ── Thresholds (tune these for your environment) ─────────────────────────────
#define GAS_THRESHOLD       400   // MQ-2 analog value (0–1023); ~400 ≈ 200 ppm LPG
#define TEMP_THRESHOLD      50.0  // °C — alert above this temperature
#define BUZZER_FREQ_GAS     1000  // Hz  — tone for gas / flame alert
#define BUZZER_FREQ_TEMP     500  // Hz  — lower tone for temperature alert

// ── DHT Sensor Setup ─────────────────────────────────────────────────────────
#define DHT_TYPE DHT11
DHT dht(DHT_PIN, DHT_TYPE);

// ── State variables ───────────────────────────────────────────────────────────
bool gasAlert  = false;
bool flameAlert = false;
bool tempAlert  = false;

// ── Setup ─────────────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);

  pinMode(FLAME_PIN,    INPUT);
  pinMode(BUZZER_PIN,   OUTPUT);
  pinMode(LED_GAS_PIN,  OUTPUT);
  pinMode(LED_TEMP_PIN, OUTPUT);

  dht.begin();

  // Startup blink — confirms system is live
  Serial.println("=== Gas & Flame Detection System Initialised ===");
  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_GAS_PIN,  HIGH);
    digitalWrite(LED_TEMP_PIN, HIGH);
    delay(200);
    digitalWrite(LED_GAS_PIN,  LOW);
    digitalWrite(LED_TEMP_PIN, LOW);
    delay(200);
  }

  Serial.println("Monitoring started. Thresholds:");
  Serial.print("  Gas   : MQ-2 analog value > "); Serial.println(GAS_THRESHOLD);
  Serial.print("  Temp  : DHT11 reading > ");      Serial.print(TEMP_THRESHOLD); Serial.println(" °C");
  Serial.println("  Flame : IR sensor LOW signal");
  Serial.println("─────────────────────────────────────────────────");
}

// ── Main Loop ─────────────────────────────────────────────────────────────────
void loop() {
  // 1. Read sensors
  int  gasValue   = analogRead(MQ2_PIN);
  bool flameRaw   = (digitalRead(FLAME_PIN) == LOW); // LOW = flame present
  float tempC     = dht.readTemperature();
  float humidity  = dht.readHumidity();

  // 2. Check DHT11 validity
  bool dhtOk = !(isnan(tempC) || isnan(humidity));

  // 3. Evaluate thresholds
  gasAlert   = (gasValue  > GAS_THRESHOLD);
  flameAlert = flameRaw;
  tempAlert  = (dhtOk && tempC > TEMP_THRESHOLD);

  // 4. Serial output — always printed for monitoring
  Serial.println("─── Sensor Readings ───────────────────────────");
  Serial.print("Gas Level (MQ-2 analog) : "); Serial.println(gasValue);
  Serial.print("Flame Detected (IR)     : "); Serial.println(flameAlert ? "YES ⚠" : "No");

  if (dhtOk) {
    Serial.print("Temperature (DHT11)     : "); Serial.print(tempC);    Serial.println(" °C");
    Serial.print("Humidity (DHT11)        : "); Serial.print(humidity); Serial.println(" %");
  } else {
    Serial.println("Temperature (DHT11)     : Read error — check wiring");
  }

  // 5. Alerts
  if (gasAlert || flameAlert) {
    Serial.println("⚠  ALERT: Gas/Flame hazard detected!");
    digitalWrite(LED_GAS_PIN, HIGH);
    tone(BUZZER_PIN, BUZZER_FREQ_GAS);
  } else {
    digitalWrite(LED_GAS_PIN, LOW);
    if (!tempAlert) noTone(BUZZER_PIN); // Only silence if no other alert either
  }

  if (tempAlert) {
    Serial.print("⚠  ALERT: High temperature! "); Serial.print(tempC); Serial.println(" °C");
    digitalWrite(LED_TEMP_PIN, HIGH);
    tone(BUZZER_PIN, BUZZER_FREQ_TEMP);
  } else {
    digitalWrite(LED_TEMP_PIN, LOW);
    if (!gasAlert && !flameAlert) noTone(BUZZER_PIN);
  }

  if (!gasAlert && !flameAlert && !tempAlert) {
    Serial.println("✔  All readings normal.");
  }

  delay(1000); // Read sensors every second
}
