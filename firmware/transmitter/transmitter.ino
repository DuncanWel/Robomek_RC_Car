#include <WiFi.h>
#include <esp_now.h>

const int joystickLY = 2;
const int joystickRX = 4;

uint8_t receiverMAC[] = {
  0xF8, 0x5B, 0x1B,
  0x91, 0x11, 0xC4
};

struct ControlData {
  int steering;
  int throttle;
};

ControlData controls;

void setup() {
    Serial.begin(115200);
    delay(1000);

    analogReadResolution(12);
    WiFi.mode(WIFI_STA);

    if (esp_now_init() != ESP_OK) {
      Serial.println("ESP-NOW initialization failed!");
      return;
    }

    esp_now_peer_info_t peerInfo = {};
    memcpy(peerInfo.peer_addr, receiverMAC, 6);
    peerInfo.channel = 0;
    peerInfo.encrypt = false;

    if (esp_now_add_peer(&peerInfo) != ESP_OK) {
      Serial.println("Failed to add receiver!");
      return;
    }
    Serial.println("Transmitter Ready!");
}

void loop() {
    int x = analogRead(joystickRX);
    int y = analogRead(joystickLY);

    controls.steering = map(x, 0, 4095, -100, 100);
    controls.throttle = map(y, 0, 4095, -100, 100);

    if (abs(controls.steering) <= 10) {
      controls.steering = 0;
    }
    if (abs(controls.throttle) <= 10) {
      controls.throttle = 0;
    }

    esp_err_t result = esp_now_send(
      receiverMAC,
      (uint8_t *)&controls,
      sizeof(controls)
    );

    if (result != ESP_OK) {
      Serial.println("Send error!");
    }

    delay(100);
}

