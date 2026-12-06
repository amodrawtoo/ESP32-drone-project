#include <WiFi.h>
#include <WiFiUdp.h>

const char* WIFI_SSID = "ESP32-Drone";
const char* WIFI_PASS = "12345678";

const IPAddress DRONE_IP(192, 168, 43, 42);
const uint16_t TARGET_PORT = 2390;
const uint16_t RX_PORT = 2390;
const unsigned long TX_INTERVAL_MS = 10;

WiFiUDP udpClient;

enum FlightStage {
  STAGE_UNLOCK,
  STAGE_TEST_SPIN,
  STAGE_STOP_MOTORS,
  STAGE_IDLE
};

// CRTP packet format for drone flight commands
struct __attribute__((packed)) CommanderPacket {
  uint8_t header;
  float roll;
  float pitch;
  float yaw;
  uint16_t thrust;
};

FlightStage activeStage = STAGE_UNLOCK;
unsigned long stageTimer = 0;
unsigned long lastTxTime = 0;

float targetRoll = 0.0f;
float targetPitch = 0.0f;
float targetYaw = 0.0f;
uint16_t targetThrust = 0;

// Connect ESP32 to the drone's Wi-Fi network
void initNetwork(unsigned long timeout = 10000) {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Establishing WiFi link");

  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(200);
    Serial.print(".");
    if (millis() - startAttempt > timeout) {
      Serial.println("\nWiFi connection timed out.");
      return;
    }
  }

  Serial.println("\nWiFi link active.");
  Serial.print("Assigned IP: ");
  Serial.println(WiFi.localIP());
}

// Send flight control values over UDP
void sendCommanderPacket(float roll, float pitch, float yaw, uint16_t thrust) {
  if (thrust > 65535) {
    thrust = 65535;
  }

  CommanderPacket payload;
  payload.header = 0x30;
  payload.roll = roll;
  payload.pitch = pitch;
  payload.yaw = yaw;
  payload.thrust = thrust;

  udpClient.beginPacket(DRONE_IP, TARGET_PORT);
  udpClient.write(reinterpret_cast<uint8_t*>(&payload), sizeof(payload));
  udpClient.endPacket();
}

// Run step-by-step motor safety test
void handleTestSequence(unsigned long now) {
  switch (activeStage) {
    case STAGE_UNLOCK:
      targetRoll = 0.0f;
      targetPitch = 0.0f;
      targetYaw = 0.0f;
      targetThrust = 0;
      if (now - stageTimer > 100) {
        Serial.println("Safety unlocked. Running motor spin test...");
        activeStage = STAGE_TEST_SPIN;
        stageTimer = now;
      }
      break;

    case STAGE_TEST_SPIN:
      targetRoll = 0.0f;
      targetPitch = 0.0f;
      targetYaw = 0.0f;
      targetThrust = 10000;
      if (now - stageTimer > 1000) {
        Serial.println("Test duration complete. Cutting thrust...");
        activeStage = STAGE_STOP_MOTORS;
        stageTimer = now;
      }
      break;

    case STAGE_STOP_MOTORS:
      targetRoll = 0.0f;
      targetPitch = 0.0f;
      targetYaw = 0.0f;
      targetThrust = 0;
      if (now - stageTimer > 100) {
        Serial.println("Motors stopped. Entering idle state.");
        activeStage = STAGE_IDLE;
      }
      break;

    case STAGE_IDLE:
      break;
  }
}

void readTelemetry() {
  int incomingBytes = udpClient.parsePacket();
  if (incomingBytes > 0) {
    Serial.print("Incoming UDP telemetry bytes: ");
    Serial.println(incomingBytes);
  }
}

void setup() {
  Serial.begin(115200);
  delay(10);
  Serial.println("\n=== LiteWing ESP32 CRTP Controller ===");

  initNetwork();

  if (!udpClient.begin(RX_PORT)) {
    Serial.println("UDP socket initialization failed.");
  } else {
    Serial.print("Listening on UDP port ");
    Serial.println(RX_PORT);
  }

  delay(1000);
  Serial.println("Initializing safety unlock sequence...");
  stageTimer = millis();
}

void loop() {
  unsigned long now = millis();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi link lost. Reconnecting...");
    initNetwork(5000);
    stageTimer = millis();
  }

  handleTestSequence(now);

  // Maintain 100 Hz packet transmission while active
  if (activeStage != STAGE_IDLE && (now - lastTxTime >= TX_INTERVAL_MS)) {
    sendCommanderPacket(targetRoll, targetPitch, targetYaw, targetThrust);
    lastTxTime = now;
  }

  readTelemetry();
}
nothing

