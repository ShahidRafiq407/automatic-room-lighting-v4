// ============================================================
//  WASHROOM AUTO-LIGHT — v4.1 (FILTERED TOGGLE)
//
//  LOGIC:
//    Pehli baar detect → Light ON
//    Doosri baar detect → Light OFF
//
//  FALSE TRIGGER FIX:
//    Ek reading pe toggle NAHI hoga.
//    3 consecutive readings (300ms) < 50cm → TAB toggle hoga.
//    Isse echo bounce / noise / hawa se false trigger nahi hoga.
//
//  PIR: COMPLETELY REMOVED (code + hardware dono se nikalo)
//
//  Hardware:
//    Arduino Uno
//    HC-SR04 Ultrasonic  (darwaze pe)
//    LDR Module 3-pin    (DO pin)
//    Active-LOW Relay
//
//  NOTE: PIR sensor ka wire bhi NIKAAL do Arduino se.
//        Agar connected rahega toh floating pin noise de sakta hai.
// ============================================================

// --- PINS ---
#define TRIG_PIN   9
#define ECHO_PIN   8
#define LDR_PIN    2
#define RELAY_PIN  7

// PIR_PIN 3 — USE NAHI HO RAHA, WIRE NIKAAL DO

// --- RELAY (Active LOW) ---
#define RELAY_ON   LOW
#define RELAY_OFF  HIGH

// --- LDR ---
#define DARK_STATE HIGH

// --- PARAMETERS ---
const int           DIST_THRESHOLD   = 50;    // cm
const unsigned long ULTRA_COOLDOWN   = 3000;  // 3s toggle cooldown
const int           CONFIRM_COUNT    = 3;     // 3 consecutive readings chahiye
                                              // (false trigger filter)

// ============================================================
//  VARIABLES
// ============================================================
bool          isLightOn        = false;
int           detectCount      = 0;     // Consecutive detect counter
unsigned long lastToggleTime   = 0;

// ============================================================
void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN,  OUTPUT);
  pinMode(ECHO_PIN,  INPUT);
  pinMode(LDR_PIN,   INPUT);
  pinMode(RELAY_PIN, OUTPUT);

  // PIR pin — use nahi ho raha, wire nikalo Arduino se
  pinMode(3, INPUT);

  digitalWrite(RELAY_PIN, RELAY_OFF);

  Serial.println(F("=== WASHROOM LIGHT v4.1 (FILTERED) ==="));
  Serial.println(F("3 readings confirm = toggle"));
  Serial.println(F("PIR: NOT USED — wire nikalo!"));
  Serial.println(F("--------------------------------------"));
}

// ============================================================
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return 999;
  return (long)(duration * 0.034 / 2.0);
}

// ============================================================
void loop() {
  unsigned long now = millis();

  bool isDark   = (digitalRead(LDR_PIN) == DARK_STATE);
  long distance = getDistance();
  bool ultraNow = (distance > 0 && distance < DIST_THRESHOLD);

  // ========================================================
  //  CONSECUTIVE DETECTION FILTER
  //
  //  Ek reading = noise ho sakti hai
  //  3 consecutive readings < 50cm = PAKKA koi hai
  //
  //  Agar beech mein ek bhi reading > 50cm aaye → counter reset
  // ========================================================
  if (ultraNow) {
    detectCount++;
  } else {
    detectCount = 0;
  }

  // 3 readings confirm + cooldown khatam → toggle karo
  bool confirmedDetect = (detectCount == CONFIRM_COUNT)
                         && (now - lastToggleTime >= ULTRA_COOLDOWN);

  // ========================================================
  //  DAYLIGHT OVERRIDE
  // ========================================================
  if (isLightOn && !isDark) {
    digitalWrite(RELAY_PIN, RELAY_OFF);
    isLightOn = false;
    Serial.println(F(">>> DAYLIGHT: Light OFF"));
  }

  // ========================================================
  //  TOGGLE — 3 readings confirm ke baad
  // ========================================================
  if (confirmedDetect && isDark) {
    if (!isLightOn) {
      digitalWrite(RELAY_PIN, RELAY_ON);
      isLightOn = true;
      Serial.print(F(">>> ON  (dist: "));
      Serial.print(distance);
      Serial.println(F("cm)"));
    } else {
      digitalWrite(RELAY_PIN, RELAY_OFF);
      isLightOn = false;
      Serial.print(F(">>> OFF (dist: "));
      Serial.print(distance);
      Serial.println(F("cm)"));
    }
    lastToggleTime = now;
    detectCount = 0; // Reset taake dobara 3 readings lagein
  }

  delay(100);
}
