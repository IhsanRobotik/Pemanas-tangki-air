#define BLYNK_TEMPLATE_ID "TMPL6C186Nq6M"
#define BLYNK_TEMPLATE_NAME "PEMANAS TANGKI AIR"
#define BLYNK_AUTH_TOKEN "PQa7qmrqja_nOjg3ZzwfIS6HEYWWpd9-"

#include <ESPmDNS.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <OneWire.h>
#include <DallasTemperature.h>

char ssid[] = "QORI";
char pass[] = "Padang@2024";

#define RELAY 23
#define DS18B20_PIN 22

OneWire oneWire(DS18B20_PIN);
DallasTemperature sensors(&oneWire);
double temperature = 0.0;

WiFiServer telnetServer(23);
WiFiClient telnetClient;



void log(const String& msg) {
  if (telnetClient && telnetClient.connected()) {
    telnetClient.print(msg);
  }
}

BLYNK_WRITE(V2) {
  double receivedValue = param.asDouble();
  log("Received V2: " + String(receivedValue) + "\n");

  if (receivedValue > 0) {
    digitalWrite(RELAY, HIGH);
  } else {
    digitalWrite(RELAY, LOW);
  }
}

void setup() {

  pinMode(RELAY, OUTPUT);
  digitalWrite(RELAY, LOW);

  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  telnetServer.begin();
  telnetServer.setNoDelay(true);

  sensors.begin();
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  ArduinoOTA
  .onStart([]() {
    log("OTA Start\n");
  })
  .onEnd([]() {
    log("OTA End\n");
  })
  .onProgress([](unsigned int progress, unsigned int total) {
    log("OTA Progress: " + String(progress / (total / 100)) + "%\n");
  })
  .onError([](ota_error_t error) {
    log("OTA Error[" + String(error) + "]\n");
  });

ArduinoOTA.begin();

}

void loop() {
  digitalWrite(RELAY, HIGH);
  delay(1000);
  digitalWrite(RELAY, LOW);
  delay(1000);

  ArduinoOTA.handle();

  Blynk.run();

  if (telnetServer.hasClient()) {
    if (telnetClient && telnetClient.connected()) telnetClient.stop();
    telnetClient = telnetServer.available();
  }

  static unsigned long lastRead = 0;
  if (millis() - lastRead > 2000) {
    lastRead = millis();
    sensors.requestTemperatures();
    temperature = sensors.getTempCByIndex(0);
    log("Temperature: " + String(temperature) + "\n");
    Blynk.virtualWrite(V1, temperature);
  }
}

// #include <Arduino.h>
// #include <WiFi.h>
// #include <ESPmDNS.h>
// #include <WiFiUdp.h>
// #include <ArduinoOTA.h>

// #define relay 23

// const char* ssid = "QORI";
// const char* password = "Padang@2024";

// void setup() {
//   Serial.begin(115200);
//   Serial.println("Booting");
//   WiFi.mode(WIFI_STA);
//   WiFi.begin(ssid, password);
//   while (WiFi.waitForConnectResult() != WL_CONNECTED) {
//     Serial.println("Connection Failed! Rebooting...");
//     delay(5000);
//     ESP.restart();
//   }

//   ArduinoOTA
//     .onStart([]() {
//       String type;
//       if (ArduinoOTA.getCommand() == U_FLASH)
//         type = "sketch";
//       else // U_SPIFFS
//         type = "filesystem";

//       // NOTE: if updating SPIFFS this would be the place to unmount SPIFFS using SPIFFS.end()
//       Serial.println("Start updating " + type);
//     })
//     .onEnd([]() {
//       Serial.println("\nEnd");
//     })
//     .onProgress([](unsigned int progress, unsigned int total) {
//       Serial.printf("Progress: %u%%\r", (progress / (total / 100)));
//     })
//     .onError([](ota_error_t error) {
//       Serial.printf("Error[%u]: ", error);
//       if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
//       else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
//       else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
//       else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
//       else if (error == OTA_END_ERROR) Serial.println("End Failed");
//     });

//   ArduinoOTA.begin();

//   Serial.println("Ready");
//   Serial.print("IP address: ");
//   Serial.println(WiFi.localIP());
// }

// void loop() {
//   ArduinoOTA.handle();
// }

