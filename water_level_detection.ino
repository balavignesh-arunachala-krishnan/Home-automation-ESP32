#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>

// --- Configuration ---
const char* ssid = "Wifi name";
const char* password = "pwd";

// HiveMQ Cloud Details
const char* mqtt_server = "Server";
const int mqtt_port = 0000; // Standard port for MQTT over TLS/SSL
const char* mqtt_user = "username";
const char* mqtt_pass = "pwd";

const char* topic = "home/esp32/ESP32-C3-005/waterlevel";

// ========== Ultrasonic ==========
#define TRIG_PIN 6
#define ECHO_PIN 7

#define TANK_HEIGHT_CM 200
#define SENSOR_OFFSET_CM 30

WiFiClientSecure espClient;
PubSubClient client(espClient);

// ---------- WiFi Scan ----------
void scanWiFi() {
  Serial.println("\nScanning WiFi...");
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(1000);

  int n = WiFi.scanNetworks();

  if (n == 0) {
    Serial.println("No networks found");
  } else {
    for (int i = 0; i < n; i++) {
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(WiFi.SSID(i));
      Serial.print(" (");
      Serial.print(WiFi.RSSI(i));
      Serial.println(" dBm)");
    }
  }
  Serial.println("------------------\n");
}

// ---------- Ultrasonic Read ----------
float readDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 60000);

  if (duration == 0) return -1;

  return duration * 0.0343 / 2.0;
}

// ---------- WiFi Connect ----------
void setup_wifi() {
  scanWiFi();

  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  int attempts = 0;

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");

    attempts++;

    if (attempts % 20 == 0) {
      Serial.println("\nStill connecting... rescanning:");
      scanWiFi();
    }
  }

  Serial.println("\nWiFi connected!");
  Serial.println(WiFi.localIP());
}

// ---------- MQTT reconnect ----------
void reconnect() {
  while (!client.connected()) {
    Serial.print("MQTT connecting...");

    String clientId = "ESP32C3-" + String(random(0xffff), HEX);

    if (client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.println(client.state());
      delay(3000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  setup_wifi();

  espClient.setInsecure();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // ---------- FILTERED READING ----------
  float d1 = readDistanceCM();
  delay(50);
  float d2 = readDistanceCM();

  Serial.println("========== RAW SENSOR ==========");
  Serial.print("d1: "); Serial.println(d1);
  Serial.print("d2: "); Serial.println(d2);

  if (d1 < 0 || d2 < 0) {
    Serial.println("Invalid reading (ignored)");
    delay(1200);
    return;
  }

  float distance = (d1 + d2) / 2.0;

  Serial.print("Filtered Distance: ");
  Serial.println(distance);
  Serial.println("================================");

  // ---------- VALIDATION ----------
  if (distance > 400) {
    Serial.println("Out of range");
    delay(1200);
    return;
  }

  // ---------- WATER LEVEL CALC ----------
  float adjustedDistance = distance - SENSOR_OFFSET_CM;
  if (adjustedDistance < 0) adjustedDistance = 0;

  float waterLevel = TANK_HEIGHT_CM - adjustedDistance;
  if (waterLevel < 0) waterLevel = 0;
  if (waterLevel > TANK_HEIGHT_CM) waterLevel = TANK_HEIGHT_CM;

  float percentage = (waterLevel / TANK_HEIGHT_CM) * 100.0;

  Serial.println("========== WATER LEVEL ==========");
  Serial.print("Distance: "); Serial.println(distance);
  Serial.print("Water Level: "); Serial.println(waterLevel);
  Serial.print("Fill %: "); Serial.println(percentage);
  Serial.println("=================================");

  // ---------- MQTT ----------
  String payload = String("{\"distance\":") + distance +
                   ",\"waterLevel\":" + waterLevel +
                   ",\"percentage\":" + percentage + "}";

  client.publish(topic, payload.c_str());

  delay(1200);
}