#include <Wire.h>
#include <WiFi.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_AHTX0.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Pin Definitions
#define I2C_SDA 4
#define I2C_SCL 5
#define LED_GREEN 1
#define LED_RED 2

// Wi-Fi Credentials 
const char* ssid = "Redmi Note 14 Pro";
const char* password = "YOUR_WIFI_PASSWORD";

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_AHTX0 aht;
bool ahtFound = false;

void setup() {
  Serial.begin(115200);

  // Configure LED pins
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);

  // Default LED state: Red ON (Connecting), Green OFF
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_RED, HIGH);

  // Initialize I2C Bus
  Wire.begin(I2C_SDA, I2C_SCL);

  // Initialize OLED Display
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed!");
  }

  // Initialize AHT20 Sensor
  if (aht.begin(&Wire)) {
    ahtFound = true;
  } else {
    Serial.println("AHT20 sensor not found!");
  }

  // Display initial connecting status
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.setCursor(10, 20);
  display.print("Connecting Wi-Fi...");
  display.setCursor(10, 35);
  display.print(ssid);
  display.display();

  // Start Wi-Fi Connection
  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");

  // Blink Red LED while connecting
  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_RED, !digitalRead(LED_RED));
    delay(300);
    Serial.print(".");
  }

  // Connected successfully: Green ON, Red OFF
  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_GREEN, HIGH);
  Serial.println("\nWi-Fi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // Read Temperature & Humidity from AHT20
  float temperature = 0.0;
  float humidity = 0.0;

  if (ahtFound) {
    sensors_event_t humEvent, tempEvent;
    aht.getEvent(&humEvent, &tempEvent);
    temperature = tempEvent.temperature;
    humidity = humEvent.relative_humidity;
  }

  // Render to OLED
  display.clearDisplay();

  // Header Title
  display.setTextSize(2);
  display.setCursor(35, 2);
  display.print("AMINE");

  display.drawLine(5, 20, 123, 20, WHITE);

  // Sensor Telemetry
  display.setTextSize(1);
  display.setCursor(5, 25);
  display.print("Temp: ");
  display.print(temperature, 1);
  display.print(" C");

  display.setCursor(5, 36);
  display.print("Hum:  ");
  display.print(humidity, 1);
  display.print(" %");

  display.drawLine(5, 48, 123, 48, WHITE);

  // Wi-Fi Network Telemetry
  display.setCursor(5, 52);
  if (WiFi.status() == WL_CONNECTED) {
    display.print("IP: ");
    display.print(WiFi.localIP());
  } else {
    display.print("Wi-Fi: Disconnected");
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_RED, HIGH);
  }

  display.display();
  delay(1000);
}