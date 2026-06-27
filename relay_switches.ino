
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

// MQTT Topics (Based on your base topic template)
const char* topic_relay1 = "home/esp32/ESP32-C3-002/relay/1";
const char* topic_relay2 = "home/esp32/ESP32-C3-002/relay/2";
const char* topic_relay3 = "home/esp32/ESP32-C3-002/relay/3";
const char* topic_relay4 = "home/esp32/ESP32-C3-002/relay/4";

// Worry-Free GPIO Pins for ESP32-C3 Super Mini
const int RELAY_PIN_1 = 2;
const int RELAY_PIN_2 = 3;
const int RELAY_PIN_3 = 4;
const int RELAY_PIN_4 = 5;

// --- Objects ---
WiFiClientSecure espClient;
PubSubClient client(espClient);

// --- Functions ---
void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

// Handles incoming MQTT messages
void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");
  
  String message = "";
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  Serial.println(message);
// Relay 1 Control
// Relay 1 Control
if (String(topic) == topic_relay1) {
  if (message == "1" || message == "ON") {
    digitalWrite(RELAY_PIN_1, HIGH);
    Serial.println("RELAY 1 -> HIGH");
  } 
  else if (message == "0" || message == "OFF") {
    digitalWrite(RELAY_PIN_1, LOW);
    Serial.println("RELAY 1 -> LOW");
  }
}

// Relay 2 Control
else if (String(topic) == topic_relay2) {
  if (message == "1" || message == "ON") {
    digitalWrite(RELAY_PIN_2, HIGH);
    Serial.println("RELAY 2 -> HIGH");
  } 
  else if (message == "0" || message == "OFF") {
    digitalWrite(RELAY_PIN_2, LOW);
    Serial.println("RELAY 2 -> LOW");
  }
}

// Relay 3 Control
else if (String(topic) == topic_relay3) {
  if (message == "1" || message == "ON") {
    digitalWrite(RELAY_PIN_3, HIGH);
    Serial.println("RELAY 3 -> HIGH");
  } 
  else if (message == "0" || message == "OFF") {
    digitalWrite(RELAY_PIN_3, LOW);
    Serial.println("RELAY 3 -> LOW");
  }
}

// Relay 4 Control
else if (String(topic) == topic_relay4) {
  if (message == "1" || message == "ON") {
    digitalWrite(RELAY_PIN_4, HIGH);
    Serial.println("RELAY 4 -> HIGH");
  } 
  else if (message == "0" || message == "OFF") {
    digitalWrite(RELAY_PIN_4, LOW);
    Serial.println("RELAY 4 -> LOW");
  }
}

}
void reconnect() {
  // Loop until we're reconnected
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    
    // Create a random client ID
    String clientId = "ESP32C3Client-";
    clientId += String(random(0xffff), HEX);
    
    // Attempt to connect
    if (client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      Serial.println("connected");
      
      // Resubscribe to all relay topics
      client.subscribe(topic_relay1);
      client.subscribe(topic_relay2);
      client.subscribe(topic_relay3);
      client.subscribe(topic_relay4);
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  // Initialize GPIO pins as OUTPUTs
  pinMode(RELAY_PIN_1, OUTPUT);
  pinMode(RELAY_PIN_2, OUTPUT);
  pinMode(RELAY_PIN_3, OUTPUT);
  pinMode(RELAY_PIN_4, OUTPUT);
  
  // Set relays to default OFF state initially
  digitalWrite(RELAY_PIN_1, LOW);
  digitalWrite(RELAY_PIN_2, LOW);
  digitalWrite(RELAY_PIN_3, LOW);
  digitalWrite(RELAY_PIN_4, LOW);

  setup_wifi();

  // Configure SSL Client to ignore certificate validation (necessary for HiveMQ cloud without manual root CA uploading)
  espClient.setInsecure(); 

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}
