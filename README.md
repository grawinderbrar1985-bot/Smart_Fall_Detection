# Adafruit Bus IO Library [![Build Status](https://github.com/adafruit/Adafruit_BusIO/workflows/Arduino%20Library%20CI/badge.svg)](https://github.com/adafruit/Adafruit_BusIO/actions)


This is a helper library to abstract away I2C, SPI, and 'generic transport' (e.g. UART) transactions and registers

Adafruit invests time and resources providing this open source code, please support Adafruit and open-source hardware by purchasing products from Adafruit!

MIT license, all text above must be included in any redistribution




 Abstract: Summarize your project,
     including:



 Objective: Prevent fall-related
     injuries in elderly
 Hardware: ESP32, MPU6050,
     Vibration Sensor
 Software: MQTT, Node-RED
     Dashboard
 Real-time alert system through
     Wi-Fi
 Outcome: Reliable and affordable
     fall detection


 Introduction


 Global aging population and risk
     of falls
 Stats on fall-related injuries
     and fatalities in elderly
 Limitations of conventional
     detection (manual calls, wearables without sensors)
 Objective of the project:
     “To create a real-time, wireless fall detection system using MPU6050 and
     ESP32 that can publish data and alerts through MQTT for further analysis
     and remote notification.”


Literature Review


 Survey of similar research
     papers (brief summaries of 2–3 works):


o   Fall detection using thresholding
(MPU6050 + Arduino)

o   Use of machine learning for posture
recognition

o   SMS/GSM alert systems vs.
MQTT/IoT-based systems


 Highlight how your project
     improves upon these (real-time MQTT + Node-RED + low cost)


 

Hardware & Components


 ESP32: Overview, pinout, Wi-Fi
     capability
 MPU6050: Accelerometer and gyroscope,
     I²C communication
 Vibration Sensor: Digital output detection
 Connection Diagram: (Let me know if you want a
     visual here!)
 Wiring Table: GPIO assignments
 Optional: discuss power supply
     for portability


Software Architecture


 Arduino IDE Code Flow:
 
  Wi-Fi setup
  Sensor initialization
  Real-time loop to gather and
      transmit data
  Fall detection logic:
      acceleration magnitude + vibration
 
 MQTT Setup:



 Broker info
 Topics used: fall/data,
     fall/alert, fall/status


 

 

Code:-

#include <Wire.h>

#include <MPU6050_light.h>

#include <WiFi.h>

#include <PubSubClient.h>

 

// Wi-Fi credentials

const char* ssid = "MandeepBrar";

const char* password = "Mandeep@brar";

 

// ✅ Correct MQTT Broker IP or Hostname

const char* mqtt_server = "192.168.1.100";
 // <-- Replace with actual broker IP or hostname

 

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

client.publish("fall/status", "ESP32
connected");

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

Serial.printf("Accel X: %.2f, Y: %.2f, Z:
%.2f\n", ax, ay, az);

Serial.printf("Vibration Sensors: VIB1=%d,
VIB2=%d\n", vib1, vib2);

Serial.println(payload);

Serial.println("-------------------------");

 

float magnitude = sqrt(ax * ax + ay * ay + az * az);

if (magnitude < 2.0 || vib1 == HIGH || vib2 ==
HIGH) {

client.publish("fall/alert", "FALL
DETECTED!");

Serial.println("🚨 FALL DETECTED!");

}

 

delay(500);

}

 

Node-RED Integration

·       
MQTT-IN
nodes to receive ESP32 data

·       
JSON
parsing and UI blocks (Gauge, Chart, Notifications)

·       
Conditional
triggers (e.g., if magnitude < 2.0)

·       
Dashboard
design sample (describe layout: live values, logs, alert banner)

·       
Optional:
logic for sending Telegram or WhatsApp alerts via APIs

 

 

Results & Discussion


 Output logs of fall detection
     (include screenshots or print statements)
 MQTT messages in Node-RED
 Discussion of:



 Accuracy and responsiveness
 False positives and how
     vibration helps filter them
 Limitations: no GPS, indoor-only
     usage, no battery monitoring (yet)


 

Conclusion & Future Work


 Recap system performance and
     real-world impact
 Emphasis on cost-effectiveness
     and real-time capability
 Future enhancements:



 Add GPS module for geolocation
 Enable wearable battery and
     power optimization
 Implement machine learning for
     more accurate classification
 Send alert to caregivers’ phone



<img width="489" height="382" alt="Screenshot_20260618_122438_Word" src="https://github.com/user-attachments/assets/83058018-4559-43f2-8ac2-d9abc29c8bc1" />

