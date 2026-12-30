#include <WiFi.h>
#include <esp_now.h>

const int joystickLY = 2;
const int joystickRX = 4;

// Set to the receiver board's Wi-Fi station MAC before uploading.
const uint8_t receiverMAC[] = {0, 0, 0, 0, 0, 0};
const uint8_t unsetMAC[] = {0, 0, 0, 0, 0, 0};

// Adjust these independently if the joystick centres or travel differ.
struct JoystickCalibration { int minimum, centre, maximum; };
constexpr JoystickCalibration steeringCalibration{0, 2048, 4095};
constexpr JoystickCalibration throttleCalibration{0, 2048, 4095};
static_assert(steeringCalibration.minimum < steeringCalibration.centre &&
              steeringCalibration.centre < steeringCalibration.maximum, "Check steering calibration");
static_assert(throttleCalibration.minimum < throttleCalibration.centre &&
              throttleCalibration.centre < throttleCalibration.maximum, "Check throttle calibration");

struct ControlData {
  int32_t steering;
  int32_t throttle;
};

static_assert(sizeof(ControlData) == 8, "Check receiver layout");
ControlData controls;

void failStop(const char *reason) {
    for (;;) {
      Serial.println(reason);
      delay(1000);
    }
}

int normalizeJoystick(int input, const JoystickCalibration &cal) {
    input = constrain(input, cal.minimum, cal.maximum);
    if (input < cal.centre) return map(input, cal.minimum, cal.centre, -100, 0);
    return map(input, cal.centre, cal.maximum, 0, 100);
}

void setup() {
    Serial.begin(115200);
    delay(1000);

    analogReadResolution(12);
    if (!WiFi.mode(WIFI_STA)) failStop("WiFi failed");
    Serial.print("Controller station MAC: ");
    Serial.println(WiFi.macAddress());
    if (memcmp(receiverMAC, unsetMAC, sizeof receiverMAC) == 0)
      failStop("Set receiverMAC before use");

    if (esp_now_init() != ESP_OK) {
      failStop("ESP-NOW initialization failed!");
    }

    esp_now_peer_info_t peerInfo = {};
    memcpy(peerInfo.peer_addr, receiverMAC, 6);
    peerInfo.channel = 0;
    peerInfo.encrypt = false;

    if (esp_now_add_peer(&peerInfo) != ESP_OK) {
      failStop("Failed to add receiver!");
    }
    Serial.println("Transmitter Ready!");
}

void loop() {
    int x = analogRead(joystickRX);
    int y = analogRead(joystickLY);

    controls.steering = normalizeJoystick(x, steeringCalibration);
    controls.throttle = normalizeJoystick(y, throttleCalibration);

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

