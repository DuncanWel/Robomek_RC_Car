// RoboMEK receiver — user-reported working dual-control snapshot, 2026-11-14
// MG996R servo GPIO13; bidirectional brushed ESC GPIO14.
// ESC motor and servo were both observed working on a shared bench supply.
// Motor failsafe has NOT yet been experimentally verified.
#include <WiFi.h>
#include <esp_now.h>
#include <ESP32Servo.h>

const int servoPin = 13;
Servo myServo;

const int motorPin = 14;
Servo myMotor;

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
  myMotor.setPeriodHertz(50);
  myMotor.attach(motorPin, 1000, 2000);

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
  int motorSpeed = map(throttle, -100, 100, 1000, 2000);

  Serial.print("Throttle: ");
  Serial.print(throttle);
  Serial.print(" | motorSpeed: ");
  Serial.print(motorSpeed);
  Serial.print(" | Steering: ");
  Serial.print(steering);
  Serial.print(" | servoAngle: ");
  Serial.println(servoAngle);
  myServo.write(servoAngle);
  myMotor.writeMicroseconds(motorSpeed);

  delay(50);
}
