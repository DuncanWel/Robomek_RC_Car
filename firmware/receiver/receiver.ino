// RoboMEK receiver — working wireless steering snapshot, 2026-11-13
// MG996R signal GPIO13; ESC signal planned GPIO14, NOT YET DRIVEN.
// Servo external 5–6 V power needs a COMMON GROUND with receiver ESP32.
#include <WiFi.h>
#include <esp_now.h>
#include <ESP32Servo.h>

const int servoPin = 13;
Servo myServo;

unsigned long lastMsgReceived = 0;
const unsigned long signalLossLimit = 500;

int steering = 0;
int throttle = 0;

struct ControlData {
  int steering;
  int throttle;
};

QueueHandle_t controlQueue;

void onDataReceive(
  const esp_now_recv_info_t *info,
  const uint8_t *data,
  int len
) {
  if (len != sizeof(ControlData)) {
    return;
  }

  ControlData received;
  memcpy(&received, data, sizeof(received));

  if (received.steering < -100 || received.steering > 100 || received.throttle < -100 || received.throttle > 100) {
    return;
  }

  xQueueOverwrite(controlQueue, &received);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  myServo.attach(servoPin);

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW initialization failed!");
    return;
  }

  controlQueue = xQueueCreate(1, sizeof(ControlData));

  if (controlQueue == nullptr) {
    Serial.println("Queue creation failed!");
    return;
  }

  esp_now_register_recv_cb(onDataReceive);
  Serial.println("Receiver ready!");
}

void loop() {
  ControlData received;

  if (xQueueReceive(controlQueue, &received, 0) == pdTRUE) {
    steering = received.steering;
    throttle = received.throttle;
    lastMsgReceived = millis();
  }

  if (millis() - lastMsgReceived >= signalLossLimit) {
    steering = 0;
    throttle = 0;
  }

  int servoAngle = map(steering, -100, 100, 45, 135);

  Serial.print("Throttle: ");
  Serial.print(throttle);
  Serial.print(" | Steering: ");
  Serial.print(steering);
  Serial.print(" | servoAngle: ");
  Serial.println(servoAngle);
  myServo.write(servoAngle);

  delay(50);
}
