#include <Wire.h>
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

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_AHTX0 aht;

bool ahtFound = false;

void setup() {
  Serial.begin(115200);

  // Configure LED pins as outputs
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);

  // Initialize I2C bus with custom SDA and SCL pins
  Wire.begin(I2C_SDA, I2C_SCL);

  // Initialize OLED display (Address 0x3C)
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed!");
  }

  // Initialize AHT20 sensor
  if (aht.begin(&Wire)) {
    ahtFound = true;
  } else {
    Serial.println("AHT20 sensor not found!");
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
}

void loop() {
  // 1. Keep status LEDs ON
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_RED, HIGH);

  // 2. Read sensor measurements
  float temperature = 0.0;
  float humidity = 0.0;

  if (ahtFound) {
    sensors_event_t humEvent, tempEvent;
    aht.getEvent(&humEvent, &tempEvent);
    temperature = tempEvent.temperature;
    humidity = humEvent.relative_humidity;
  }

  // 3. Update OLED display
  display.clearDisplay();
  
  // Header title
  display.setTextSize(2);
  display.setCursor(35, 5);
  display.print("AMINE");

  // Horizontal divider line
  display.drawLine(10, 25, 118, 25, WHITE);

  // Environmental metrics readout
  display.setTextSize(1);
  display.setCursor(15, 33);
  if (ahtFound) {
    display.print("Temp: ");
    display.print(temperature, 1);
    display.print(" C");

    display.setCursor(15, 46);
    display.print("Hum:  ");
    display.print(humidity, 1);
    display.print(" %");

    display.setCursor(20, 56);
    display.print("[ SENSORS OK ]");
  } else {
    display.setCursor(10, 40);
    display.print("AHT20 Not Found!");
  }

  display.display();
}