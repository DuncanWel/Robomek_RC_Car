#include <WiFi.h>
#include <esp_now.h>
#include <ESP32Servo.h>

const int servoPin = 13;
Servo myServo;

const int motorPin = 14;
Servo escPulse;

unsigned long lastMsgReceived = 0;
const unsigned long signalLossLimit = 500;

int steering = 0;
int throttle = 0;
int currentMotorSpeed = 1500;

bool motorArmed = false;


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
  escPulse.setPeriodHertz(50);
  escPulse.attach(motorPin, 1000, 2000);
  escPulse.writeMicroseconds(1500);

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

  bool signalLost = (millis() - lastMsgReceived >= signalLossLimit);

  if (signalLost) {
    motorArmed = false;
    steering = 0;
    throttle = 0;
    currentMotorSpeed = 1500;
  }

  bool newPacket = (xQueueReceive(controlQueue, &received, 0) == pdTRUE);

  if (newPacket) {
    steering = received.steering;
    throttle = received.throttle;
    lastMsgReceived = millis();
  }

  if (!motorArmed && newPacket && throttle == 0) {
    motorArmed = true;
  }

  int servoAngle = map(steering, -100, 100, 45, 135);
  int targetMotorSpeed = map(throttle, -100, 100, 1000, 2000);

  if (!motorArmed) {
    currentMotorSpeed = 1500;
  }
  else {
    currentMotorSpeed += rate(targetMotorSpeed, currentMotorSpeed);
  }

  Serial.print("Throttle: ");
  Serial.print(throttle);
  Serial.print(" | motorSpeed: ");
  Serial.print(currentMotorSpeed);
  Serial.print(" | Steering: ");
  Serial.print(steering);
  Serial.print(" | servoAngle: ");
  Serial.print(servoAngle);
  Serial.print(" | motorArmed: ");
  Serial.println(motorArmed);

  myServo.write(servoAngle);
  escPulse.writeMicroseconds(currentMotorSpeed);

  delay(50);
}

int rate(int target, int current) {
  int change = target - current;
  return constrain(change, -25, 25);
}
