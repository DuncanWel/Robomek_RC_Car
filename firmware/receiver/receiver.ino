#include <WiFi.h>
#include <esp_now.h>
#include <ESP32Servo.h>

constexpr bool RIGHT_IS_POSITIVE = true;
constexpr int CENTRE_DEG = 90;
constexpr int RIGHT_TRAVEL = 30;
constexpr int LEFT_TRAVEL = 15;
constexpr int LOW_DEG = 90 - (RIGHT_IS_POSITIVE ? LEFT_TRAVEL : RIGHT_TRAVEL);
constexpr int HIGH_DEG = 90 + (RIGHT_IS_POSITIVE ? RIGHT_TRAVEL : LEFT_TRAVEL);
static_assert(LOW_DEG >= 0 && LOW_DEG < CENTRE_DEG &&
              CENTRE_DEG < HIGH_DEG && HIGH_DEG <= 180, "Check steering limits");

constexpr int NEUTRAL_US = 1500;
constexpr int LIMIT_US = 350;  // 1150–1850 us at full stick travel
constexpr int RAMP_US_PER_SECOND = 1500;  // 30 us per 20 ms nominal loop
constexpr uint32_t MAX_RAMP_INTERVAL_MS = 50;  // Avoid catch-up jumps after stalls
constexpr int DEADZONE = 3;
constexpr uint32_t TIMEOUT_MS = 500;
constexpr uint32_t ARM_MS = 400;
static_assert(LIMIT_US > 0 && LIMIT_US <= 500, "Invalid ESC travel");

// Set to the controller board's Wi-Fi station MAC before uploading.
const uint8_t transmitterMAC[] = {0, 0, 0, 0, 0, 0};
const uint8_t unsetMAC[] = {0, 0, 0, 0, 0, 0};

Servo steeringServo, esc;
struct ControlData { int32_t steering, throttle; };
static_assert(sizeof(ControlData) == 8, "Check transmitter layout");
struct Sample { ControlData cmd; uint32_t at; };
QueueHandle_t inbox = nullptr;
bool armed = false, holding = false, linked = false;
uint32_t lastRx = 0, neutralSince = 0, lastRamp = 0;
int pulse = NEUTRAL_US, steer = 0, throttle = 0;

int steeringAngle(int input) {
  input = constrain(input, -100, 100);
  if (input >= 0)
    return CENTRE_DEG + (input * (HIGH_DEG - CENTRE_DEG) + 50) / 100;
  return CENTRE_DEG - ((-input) * (CENTRE_DEG - LOW_DEG) + 50) / 100;
}

void onDataReceive(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  if (!info || !info->src_addr || !data || len != sizeof(ControlData)) return;
  if (memcmp(info->src_addr, transmitterMAC, sizeof transmitterMAC) != 0) return;
  Sample s;
  memcpy(&s.cmd, data, sizeof(ControlData));
  if (s.cmd.steering < -100 || s.cmd.steering > 100 ||
      s.cmd.throttle < -100 || s.cmd.throttle > 100) return;
  s.at = millis();
  xQueueOverwrite(inbox, &s);
}

void failStop(const char *reason) {
  for (;;) {
    if (esc.attached()) esc.writeMicroseconds(NEUTRAL_US);
    Serial.println(reason);
    delay(1000);
  }
}

void setup() {
  Serial.begin(115200);
  esc.setPeriodHertz(50);
  esc.attach(14, 1000, 2000);
  if (!esc.attached()) failStop("ESC attach failed");
  esc.writeMicroseconds(NEUTRAL_US);
  steeringServo.setPeriodHertz(50);
  steeringServo.attach(13);
  if (!steeringServo.attached()) failStop("Steering attach failed");
  steeringServo.write(CENTRE_DEG);
  inbox = xQueueCreate(1, sizeof(Sample));
  if (!inbox) failStop("Queue creation failed");
  if (!WiFi.mode(WIFI_STA)) failStop("WiFi failed");
  Serial.print("Receiver station MAC: ");
  Serial.println(WiFi.macAddress());
  if (memcmp(transmitterMAC, unsetMAC, sizeof transmitterMAC) == 0)
    failStop("Set transmitterMAC before use");
  if (esp_now_init() != ESP_OK) failStop("ESP-NOW failed");
  if (esp_now_register_recv_cb(onDataReceive) != ESP_OK)
    failStop("Callback registration failed");
  lastRamp = millis();
  Serial.println("Ready. Centre throttle to arm.");
}

void loop() {
  Sample s;
  bool fresh = xQueueReceive(inbox, &s, 0) == pdTRUE;
  uint32_t now = millis();
  uint32_t elapsed = now - lastRamp;
  lastRamp = now;
  if (elapsed > MAX_RAMP_INTERVAL_MS) elapsed = MAX_RAMP_INTERVAL_MS;
  const int step = RAMP_US_PER_SECOND * elapsed / 1000;
  if (linked && uint32_t(now - lastRx) >= TIMEOUT_MS) {
    linked = armed = holding = false;
    steer = throttle = 0;
    pulse = NEUTRAL_US;
  }
  if (fresh && uint32_t(now - s.at) < TIMEOUT_MS) {
    linked = true;
    lastRx = s.at;
    steer = s.cmd.steering;
    throttle = s.cmd.throttle;
    if (abs(throttle) <= DEADZONE) throttle = 0;
    if (!armed) {
      if (throttle != 0) holding = false;
      else if (!holding) {
        holding = true;
        neutralSince = lastRx;
      } else if (uint32_t(lastRx - neutralSince) >= ARM_MS) armed = true;
    }
  }

  int target = armed ? NEUTRAL_US + throttle * LIMIT_US / 100 : NEUTRAL_US;
  // Return to neutral on release, signal loss or reversal.
  if (target == NEUTRAL_US || (target - NEUTRAL_US) * (pulse - NEUTRAL_US) < 0)
    pulse = NEUTRAL_US;
  else if (abs(target - NEUTRAL_US) < abs(pulse - NEUTRAL_US))
    pulse = target;
  else
    pulse += constrain(target - pulse, -step, step);

  esc.writeMicroseconds(pulse);
  int angle = steeringAngle(steer);
  steeringServo.write(angle);
  static uint32_t lastLog = 0;
  if (uint32_t(now - lastLog) >= 250) {
    lastLog = now;
    Serial.printf("link=%d armed=%d throttle=%d ESC_us=%d steering=%d angle=%d\n",
                  linked, armed, throttle, pulse, steer, angle);
  }
  delay(20);
}
