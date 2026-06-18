#include <Wire.h>
#include <MPU6050_light.h>
#include <WiFi.h>
#include <PubSubClient.h>

// Wi-Fi credentials
const char* ssid = "User ID";
const char* password = "passward";

// ✅ Correct MQTT Broker IP or Hostname
const char* mqtt_server = "192.168.1.100";  // <-- Replace with actual broker IP or hostname

WiFiClient espClient;
PubSubClient client(espClient);
MPU6050 mpu(Wire);

// Vibration sensor pins
#define VIB1 34
#define VIB2 35

void setup_wifi() {
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ WiFi connected");
  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT...");
    if (client.connect("ESP32Client")) {
      Serial.println("✅ Connected to MQTT Broker");
      client.publish("fall/status", "ESP32 connected");
    } else {
      Serial.print("❌ MQTT connection failed, rc=");
      Serial.println(client.state());
      delay(3000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Booting...");

  pinMode(VIB1, INPUT);
  pinMode(VIB2, INPUT);

  Wire.begin(); // SDA = GPIO21, SCL = GPIO22
  setup_wifi();
  client.setServer(mqtt_server, 1883);

  if (mpu.begin() != 0) {
    Serial.println("❌ MPU6050 initialization failed");
    while (1);
  }

  Serial.println("✅ MPU6050 ready, calibrating...");
  delay(1000);
  mpu.calcOffsets(true, true); // Auto-calibration
  Serial.println("✅ Calibration done");
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  mpu.update();
  float ax = mpu.getAccX();
  float ay = mpu.getAccY();
  float az = mpu.getAccZ();

  int vib1 = digitalRead(VIB1);
  int vib2 = digitalRead(VIB2);

  char payload[200];
  snprintf(payload, sizeof(payload),
    "{\"ax\":%.2f,\"ay\":%.2f,\"az\":%.2f,\"vib1\":%d,\"vib2\":%d}",
    ax, ay, az, vib1, vib2);

  client.publish("fall/data", payload);

  // ➤ Debug print
  Serial.println("---- Sensor Readings ----");
  Serial.printf("Accel X: %.2f, Y: %.2f, Z: %.2f\n", ax, ay, az);
  Serial.printf("Vibration Sensors: VIB1=%d, VIB2=%d\n", vib1, vib2);
  Serial.println(payload);
  Serial.println("-------------------------");

  float magnitude = sqrt(ax * ax + ay * ay + az * az);
  if (magnitude < 2.0 || vib1 == HIGH || vib2 == HIGH) {
    client.publish("fall/alert", "FALL DETECTED!");
    Serial.println("🚨 FALL DETECTED!");
  }

  delay(500);
}