#include <time.h>
#include <WiFiClientSecure.h>
#include <secrets.h.ino>
#include <WiFi.h>
#include <WiFiMulti.h>
#include <Wire.h>
#include <HTTPClient.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

const char* root_ca = R"EOF(-----BEGIN CERTIFICATE-----
MIIFazCCA1OgAwIBAgIRAIIQz7DSQONZRGPgu2OCiwAwDQYJKoZIhvcNAQELBQAw
TzELMAkGA1UEBhMCVVMxKTAnBgNVBAoTIEludGVybmV0IFNlY3VyaXR5IFJlc2Vh
cmNoIEdyb3VwMRUwEwYDVQQDEwxJU1JHIFJvb3QgWDEwHhcNMTUwNjA0MTEwNDM4
WhcNMzUwNjA0MTEwNDM4WjBPMQswCQYDVQQGEwJVUzEpMCcGA1UEChMgSW50ZXJu
ZXQgU2VjdXJpdHkgUmVzZWFyY2ggR3JvdXAxFTATBgNVBAMTDElTUkcgUm9vdCBY
MTCCAiIwDQYJKoZIhvcNAQEBBQADggIPADCCAgoCggIBAK3oJHP0FDfzm54rVygc
h77ct984kIxuPOZXoHj3dcKi/vVqbvYATyjb3miGbESTtrFj/RQSa78f0uoxmyF+
0TM8ukj13Xnfs7j/EvEhmkvBioZxaUpmZmyPfjxwv60pIgbz5MDmgK7iS4+3mX6U
A5/TR5d8mUgjU+g4rk8Kb4Mu0UlXjIB0ttov0DiNewNwIRt18jA8+o+u3dpjq+sW
T8KOEUt+zwvo/7V3LvSye0rgTBIlDHCNAymg4VMk7BPZ7hm/ELNKjD+Jo2FR3qyH
B5T0Y3HsLuJvW5iB4YlcNHlsdu87kGJ55tukmi8mxdAQ4Q7e2RCOFvu396j3x+UC
B5iPNgiV5+I3lg02dZ77DnKxHZu8A/lJBdiB3QW0KtZB6awBdpUKD9jf1b0SHzUv
KBds0pjBqAlkd25HN7rOrFleaJ1/ctaJxQZBKT5ZPt0m9STJEadao0xAH0ahmbWn
OlFuhjuefXKnEgV4We0+UXgVCwOPjdAvBbI+e0ocS3MFEvzG6uBQE3xDk3SzynTn
jh8BCNAw1FtxNrQHusEwMFxIt4I7mKZ9YIqioymCzLq9gwQbooMDQaHWBfEbwrbw
qHyGO0aoSCqI3Haadr8faqU9GY/rOPNk3sgrDQoo//fb4hVC1CLQJ13hef4Y53CI
rU7m2Ys6xt0nUW7/vGT1M0NPAgMBAAGjQjBAMA4GA1UdDwEB/wQEAwIBBjAPBgNV
HRMBAf8EBTADAQH/MB0GA1UdDgQWBBR5tFnme7bl5AFzgAiIyBpY9umbbjANBgkq
hkiG9w0BAQsFAAOCAgEAVR9YqbyyqFDQDLHYGmkgJykIrGF1XIpu+ILlaS/V9lZL
ubhzEFnTIZd+50xx+7LSYK05qAvqFyFWhfFQDlnrzuBZ6brJFe+GnY+EgPbk6ZGQ
3BebYhtF8GaV0nxvwuo77x/Py9auJ/GpsMiu/X1+mvoiBOv/2X/qkSsisRcOj/KK
NFtY2PwByVS5uCbMiogziUwthDyC3+6WVwW6LLv3xLfHTjuCvjHIInNzktHCgKQ5
ORAzI4JMPJ+GslWYHb4phowim57iaztXOoJwTdwJx4nLCgdNbOhdjsnvzqvHu7Ur
TkXWStAmzOVyyghqpZXjFaH3pO3JLF+l+/+sKAIuvtd7u+Nxe5AW0wdeRlN8NwdC
jNPElpzVmbUq4JUagEiuTDkHzsxHpFKVK7q4+63SM1N95R1NbdWhscdCb+ZAJzVc
oyi3B43njTOQ5yOf+1CceWxG1bQVs5ZufpsMljq4Ui0/1lvh+wjChP4kqKOJ2qxq
4RgqsahDYVvTH9w7jXbyLeiNdd8XM2w9U/t7y0Ff/9yi0GE44Za4rF2LN9d11TPA
mRGunUHBcnWEvgJBQl9nJEiU0Zsnvgc/ubhPgXRR4Xq37Z0j4r7g1SgEEzwxA57d
emyPxgcYxn/eR44/KJ4EBs+lVDR3veyJm+kXQ99b21/+jh5Xos1AnX5iItreGCc=
-----END CERTIFICATE-----)EOF";

// -------- MULTIPLE WI-FI SETTINGS --------

WiFiMulti wifiMulti;

// Enter your actual Wi-Fi passwords privately.
const char* WIFI_1 = WIFI_SSID;
const char* PASS_1 = WIFI_PASSWORD;

const char* WIFI_2 = "YOUR_SECOND_WIFI_NAME";
const char* PASS_2 = "YOUR_SECOND_WIFI_PASSWORD";

const char* WIFI_3 = "Sam's IPhone 12";
const char* PASS_3 = "sam-1234";
const char* serverName = "https://skywatch-app.duckdns.org/update";

// -------- OLED SETTINGS --------

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

#define SDA_PIN 21
#define SCL_PIN 22

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// -------- DHT22 SETTINGS --------

#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// -------- WIFI CONNECTION --------

void connectWiFi() {

  Serial.println("Connecting to available WiFi...");

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 15);
  display.println("Connecting WiFi...");
  display.display();

  while (wifiMulti.run() != WL_CONNECTED) {
    Serial.println("Searching for WiFi...");
    delay(1000);
  }

  Serial.println("WiFi connected!");

  Serial.print("Connected network: ");
  Serial.println(WiFi.SSID());

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

// -------- SETUP --------

void setup() {

  Serial.begin(115200);
  wifiMulti.addAP(WIFI_1, PASS_1);
  wifiMulti.addAP(WIFI_2, PASS_2);
  wifiMulti.addAP(WIFI_3, PASS_3);

  Wire.begin(SDA_PIN, SCL_PIN);

  dht.begin();

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS)) {

    Serial.println("OLED initialization failed!");

    while (true);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 10);
  display.println("SkyWatch Starting...");
  display.display();

  // Register available WiFi networks

  wifiMulti.addAP(WIFI_1, PASS_1);
  wifiMulti.addAP(WIFI_2, PASS_2);
  wifiMulti.addAP(WIFI_3, PASS_3);

  connectWiFi();

  // Synchronize the ESP32 clock for HTTPS certificate validation
  configTime(0, 0, "pool.ntp.org", "time.nist.gov");

  struct tm timeinfo;
  if (!getLocalTime(&timeinfo, 10000)) {
    Serial.println("Failed to obtain time!");
  } else {
    Serial.println("Time synchronized successfully!");
  }

  delay(2000);
}

// -------- MAIN LOOP --------

void loop() {

  // Check WiFi connection

  if (wifiMulti.run() != WL_CONNECTED) {

    Serial.println("WiFi disconnected!");
    connectWiFi();
  }

  // Read DHT22

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
// Send temperature and humidity to SkyWatch
if (!isnan(temperature) && !isnan(humidity)) {

    WiFiClientSecure client;
    client.setCACert(root_ca);

    HTTPClient http;

    http.begin(client, serverName);
    http.addHeader("Content-Type", "application/json");

    String jsonData = "{\"temperature\":" + String(temperature) +
                      ",\"humidity\":" + String(humidity) + "}";

    Serial.println(" Sending POST request...");
    int httpResponseCode = http.POST(jsonData);
    if (httpResponseCode < 0) {
    Serial.print("HTTP error: ");
    Serial.println(http.errorToString(httpResponseCode).c_str());
}

    Serial.print("HTTP Response Code: ");
    Serial.println(httpResponseCode);

    http.end();
}

  if (isnan(temperature) || isnan(humidity)) {

    Serial.println("DHT22 reading failed!");

    delay(2000);
    return;
  }

  // Serial Monitor

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Connected WiFi: ");
  Serial.println(WiFi.SSID());

  Serial.println("----------------------");

  // OLED Display

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(15, 0);
  display.println("WEATHER MONITOR");

  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  display.setCursor(0, 20);
  display.print("Temperature:");

  display.setTextSize(2);
  display.setCursor(0, 30);
  display.print(temperature, 1);
  display.print(" C");

  display.setTextSize(1);
  display.setCursor(0, 52);
  display.print("Humidity: ");
  display.print(humidity, 1);
  display.print(" %");

  display.display();

  delay(2000);
}