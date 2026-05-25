// FLife – Arduino Mega Motor Controller
// Serial protocol (ESP8266 → Mega): "M<n>:<dir>:<steps>:<speed>\n"
// Serial protocol (Mega → ESP8266): "M<n>:OK:<pos>/<max>\n"
//                                   "M<n>:LIMIT_MAX:<pos>/<max>\n"
//                                   "M<n>:LIMIT_MIN:<pos>/<max>\n"

#define MOTOR_COUNT   3
#define MAX_POS       2000   // batas maksimum step per motor
#define SERIAL_BAUD   115200

// ── Pin stepper RAMPS 1.4 (X / Y / Z axis) ────────────────────
// A4988: EN active LOW, step pulse min 1µs
const uint8_t PIN_STEP[MOTOR_COUNT] = {54, 60, 46}; // X=A0, Y=A6, Z=46
const uint8_t PIN_DIR [MOTOR_COUNT] = {55, 61, 48}; // X=A1, Y=A7, Z=48
const uint8_t PIN_EN  [MOTOR_COUNT] = {38, 56, 62}; // X=38, Y=A2, Z=A8  — LOW=enable

// ── State ──────────────────────────────────────────────────────
int32_t pos[MOTOR_COUNT] = {0, 0, 0};

// ── Helpers ────────────────────────────────────────────────────
void stepMotor(uint8_t m, bool forward, int steps, int speed) {
  digitalWrite(PIN_EN[m], LOW);
  digitalWrite(PIN_DIR[m], forward ? HIGH : LOW);

  unsigned long delayUs = 1000000UL / (speed * 2);
  for (int i = 0; i < steps; i++) {
    digitalWrite(PIN_STEP[m], HIGH);
    delayMicroseconds(delayUs);
    digitalWrite(PIN_STEP[m], LOW);
    delayMicroseconds(delayUs);
  }
  digitalWrite(PIN_EN[m], HIGH);
}

void respond(uint8_t m, const char* status) {
  Serial.print("M");
  Serial.print(m + 1);
  Serial.print(":");
  Serial.print(status);
  Serial.print(":");
  Serial.print(pos[m]);
  Serial.print("/");
  Serial.println(MAX_POS);
}

// ── Command parser ─────────────────────────────────────────────
// Format: "M1:fwd:200:100"
void processCommand(const String& cmd) {
  if (cmd.length() < 4 || cmd.charAt(0) != 'M') return;

  int s1 = cmd.indexOf(':');
  int s2 = cmd.indexOf(':', s1 + 1);
  int s3 = cmd.indexOf(':', s2 + 1);

  if (s1 < 0 || s2 < 0 || s3 < 0) return;

  uint8_t m     = cmd.substring(1, s1).toInt() - 1;
  String  dir   = cmd.substring(s1 + 1, s2);
  int32_t steps = cmd.substring(s2 + 1, s3).toInt();
  int     speed = cmd.substring(s3 + 1).toInt();

  if (m >= MOTOR_COUNT || steps < 1 || speed < 1) return;

  if (dir == "stop") {
    respond(m, "OK");
    return;
  }

  bool forward = (dir == "fwd");

  // Cek limit
  if (forward && pos[m] >= MAX_POS) {
    respond(m, "LIMIT_MAX"); return;
  }
  if (!forward && pos[m] <= 0) {
    respond(m, "LIMIT_MIN"); return;
  }

  // Clamp steps agar tidak melewati batas
  int32_t allowed = forward ? (MAX_POS - pos[m]) : pos[m];
  if (steps > allowed) steps = allowed;

  // Gerak
  stepMotor(m, forward, steps, speed);

  // Update posisi
  pos[m] += forward ? steps : -steps;

  respond(m, "OK");
}

// ── Setup & Loop ───────────────────────────────────────────────
void setup() {
  for (uint8_t i = 0; i < MOTOR_COUNT; i++) {
    pinMode(PIN_STEP[i], OUTPUT);
    pinMode(PIN_DIR[i],  OUTPUT);
    pinMode(PIN_EN[i],   OUTPUT);
    digitalWrite(PIN_EN[i], HIGH); // disable saat idle
  }
  Serial.begin(SERIAL_BAUD);
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd.length() > 0) processCommand(cmd);
  }
}
