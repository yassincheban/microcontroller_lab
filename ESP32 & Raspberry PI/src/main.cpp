#include <Arduino.h>
#include <U8g2lib.h>               // SH1106 OLED
#include <MPU9250_asukiaaa.h>      // MPU9250 IMU
#include <BME280.h>                // BME280 env sensor

#include <WiFi.h>
#include <PubSubClient.h>
#include <math.h>                  // fabs()
#include <cstring>                 // strlen()

#ifdef __has_include
#if __has_include("secrets.h")
#include "secrets.h"
#endif
#endif

#ifndef WIFI_SSID
#define WIFI_SSID ""
#endif
#ifndef WIFI_PASSWORD
#define WIFI_PASSWORD ""
#endif
#ifndef MQTT_HOST
#define MQTT_HOST ""
#endif
#ifndef MQTT_PORT
#define MQTT_PORT 1883
#endif
#ifndef MQTT_USER
#define MQTT_USER ""
#endif
#ifndef MQTT_PASSWORD
#define MQTT_PASSWORD ""
#endif
#ifndef MQTT_CLIENT_ID
#define MQTT_CLIENT_ID ""
#endif
#ifndef MQTT_TOPIC
#define MQTT_TOPIC "tempMonitoring"
#endif

// --------------------
// WiFi + MQTT configuration (from secrets.h or build flags)
const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;

const char* mqtt_server = MQTT_HOST;
const int   mqtt_port = MQTT_PORT;
const char* mqtt_user = MQTT_USER;
const char* mqtt_password = MQTT_PASSWORD;
const char* mqtt_id = MQTT_CLIENT_ID;
const char* topic_data = MQTT_TOPIC;

static bool network_enabled = false;

static bool isEmpty(const char* value) {
  return (value == nullptr) || (value[0] == '\0');
}

WiFiClient espClient;
PubSubClient client(espClient);

// --------------------
#ifdef U8X8_HAVE_HW_SPI
#include <SPI.h>
#endif
#ifdef U8X8_HAVE_HW_I2C
#include <Wire.h>
#endif

// OLED display object
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// ESP32 default I2C pins
#ifdef _ESP32_HAL_I2C_H_
#define SDA_PIN 21
#define SCL_PIN 22
#endif

// -------------------- Sensors
BME280_Class BME280;
MPU9250_asukiaaa MPU9250;

// -------------------- globals for sensor values
// BME raw (x100)
static int32_t temperature = 0, humidity = 0, pressure = 0;
// MPU values
float aX = 0, aY = 0, aZ = 0;
float gX = 0, gY = 0, gZ = 0;

// Max values per 6s interval
static float aXmax = 0, aYmax = 0;
static float gXmax = 0, gYmax = 0, gZmax = 0;

// display page toggle
static bool showBMEPage = true;

// ------------------------------------------
// Prepare OLED display
void u8g2_prepare(void) {
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.setFontRefHeightExtendedText();
  u8g2.setDrawColor(1);
  u8g2.setFontPosTop();
  u8g2.setFontDirection(0);
}

// ------------------------------------------
// Reconnect MQTT if disconnected
void reconnect() {
  if (!network_enabled) {
    return;
  }
  if (WiFi.status() != WL_CONNECTED) {
    return;
  }
  if (isEmpty(mqtt_server) || isEmpty(mqtt_id)) {
    Serial.println("[CONFIG] MQTT config missing. Skipping reconnect.");
    return;
  }
  while (!client.connected()) {
    if (client.connect(mqtt_id, mqtt_user, mqtt_password)) {
      Serial.println("Connected to MQTT broker");
    } else {
      Serial.print("Failed to connect, rc=");
      Serial.println(client.state());
      delay(5000);
    }
  }
}

// -------------------- MPU init + read
void MPU9250_init() {
  MPU9250.setWire(&Wire);   // Wire already started in setup
  MPU9250.beginAccel();
  MPU9250.beginGyro();
}

void readAccel() {
  int result = MPU9250.accelUpdate();
  if (result == 0) {
    aX = MPU9250.accelX();
    aY = MPU9250.accelY();
    aZ = MPU9250.accelZ();
  }
}

void readGyro() {
  int result = MPU9250.gyroUpdate();
  if (result == 0) {
    gX = MPU9250.gyroX();
    gY = MPU9250.gyroY();
    gZ = MPU9250.gyroZ();
  }
}

// -------------------- Display pages
void drawBMEPage(float temp_f, float hum_f, float press_f) {
  String msg;
  u8g2.clearBuffer();
  u8g2_prepare();
  u8g2.drawStr(18, 0, "Mikrocontroller");

  msg = "Temp.: " + String(temp_f, 2) + " C";
  u8g2.drawStr(10, 18, msg.c_str());

  msg = "Humid: " + String(hum_f, 2) + " %";
  u8g2.drawStr(10, 30, msg.c_str());

  msg = "Press: " + String(press_f, 2) + " hPa";
  u8g2.drawStr(10, 42, msg.c_str());

  u8g2.sendBuffer();
}

void drawMPUPage() {
  String msg;
  u8g2.clearBuffer();
  u8g2_prepare();
  u8g2.drawStr(18, 0, "MPU9250");

  msg = "Accel X: " + String(aX, 2);
  u8g2.drawStr(0, 16, msg.c_str());
  msg = "Accel Y: " + String(aY, 2);
  u8g2.drawStr(0, 26, msg.c_str());

  msg = "Gyro X: " + String(gX, 2);
  u8g2.drawStr(0, 38, msg.c_str());
  msg = "Gyro Y: " + String(gY, 2);
  u8g2.drawStr(0, 48, msg.c_str());
  msg = "Gyro Z: " + String(gZ, 2);
  u8g2.drawStr(0, 58, msg.c_str());

  u8g2.sendBuffer();
}

// ------------------------------------------
void setup() {
  Serial.begin(115200);
  while (!Serial);
  Serial.println("started");

  bool hasWifi = !isEmpty(ssid);
  bool hasMqtt = !isEmpty(mqtt_server) && !isEmpty(mqtt_id);
  if (!hasWifi) {
    Serial.println("[CONFIG] Missing WIFI_SSID. Set build flags or secrets.h.");
  }
  if (!hasMqtt) {
    Serial.println("[CONFIG] Missing MQTT_HOST and/or MQTT_CLIENT_ID.");
  }
  network_enabled = hasWifi && hasMqtt;
  if (!network_enabled) {
    Serial.println("[CONFIG] Network disabled. WiFi/MQTT will not start.");
  }

  if (network_enabled) {
    // --- WiFi
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
      delay(500);
      Serial.print(".");
    }
    Serial.println("\nWiFi connected");

    client.setServer(mqtt_server, mqtt_port);
  }

  // --- OLED
  u8g2.begin();
  u8g2_prepare();

  // --- I2C (only once)
#ifdef _ESP32_HAL_I2C_H_
  Wire.begin(SDA_PIN, SCL_PIN);
#endif

  // --- BME280 init (same as your working code)
  Serial.print(F("- Initializing BME280 sensor\n"));
  while (!BME280.begin(I2C_FAST_MODE_PLUS_MODE)) {
    Serial.println(F("- Unable to find BME280. Waiting 3 seconds."));
    delay(3000);
  }
  BME280.mode(NormalMode);
  BME280.setOversampling(TemperatureSensor, Oversample2);
  BME280.setOversampling(HumiditySensor,    Oversample2);
  BME280.setOversampling(PressureSensor,    Oversample16);
  BME280.iirFilter(IIR16);
  BME280.inactiveTime(inactiveHalf);

  // --- MPU9250 init
  Serial.println("Init MEMS");
  MPU9250_init();
}

// ------------------------------------------
void loop() {
  static uint8_t timer_100ms = 0;     // stays close to template
  static uint8_t pageTimer = 0;       // for display toggle

  // ---- read sensors
  BME280.getSensorData(temperature, humidity, pressure);
  readAccel();
  readGyro();

  // ---- update maxima (abs)
  aXmax = max(aXmax, (float)fabs(aX));
  aYmax = max(aYmax, (float)fabs(aY));
  gXmax = max(gXmax, (float)fabs(gX));
  gYmax = max(gYmax, (float)fabs(gY));
  gZmax = max(gZmax, (float)fabs(gZ));

  // ---- convert BME to float
  float temp_f  = temperature / 100.0f;
  float hum_f   = humidity    / 100.0f;
  float press_f = pressure    / 100.0f;

  // ---- display toggle every ~2s
  if (++pageTimer >= 20) {   // 20*100ms = 2s
    pageTimer = 0;
    showBMEPage = !showBMEPage;
  }
  if (showBMEPage) drawBMEPage(temp_f, hum_f, press_f);
  else             drawMPUPage();

  // ---- every 6s publish JSON
  if (++timer_100ms >= 60) {     // 60*100ms = 6s
    timer_100ms = 0;

    if (!network_enabled) {
      Serial.println("[MQTT] Network disabled. Skipping publish.");
    } else if (WiFi.status() != WL_CONNECTED) {
      Serial.println("[MQTT] WiFi not connected. Skipping publish.");
    } else {
      if (!client.connected()) reconnect();
      if (!client.connected()) {
        Serial.println("[MQTT] Not connected. Skipping publish.");
      } else {
        client.loop();

        char payload[256];
        sprintf(payload,
          "{"
            "\"device\":\"%s\","
            "\"temperature\":%.2f,"
            "\"humidity\":%.2f,"
            "\"pressure\":%.2f,"
            "\"accel\":{\"x\":%.2f,\"y\":%.2f},"
            "\"gyro\":{\"x\":%.2f,\"y\":%.2f,\"z\":%.2f}"
          "}",
          mqtt_id,
          temp_f, hum_f, press_f,
          aXmax, aYmax,
          gXmax, gYmax, gZmax
        );

        Serial.print("Publish: ");
        Serial.println(payload);

        client.publish(topic_data, payload);

        // reset maxima for next interval
        aXmax = aYmax = gXmax = gYmax = gZmax = 0;
      }
    }
  }

  delay(100);   // template timing
}
