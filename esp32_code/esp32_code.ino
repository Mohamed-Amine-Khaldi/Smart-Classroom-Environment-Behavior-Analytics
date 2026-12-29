#include <Wire.h>
#include <WiFi.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_AHTX0.h>
#include <Adafruit_BMP280.h>
#include <driver/i2s.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Pin Definitions
#define I2C_SDA 4
#define I2C_SCL 5
#define LED_GREEN 1
#define LED_RED 2

// I2S Microphone Pins (INMP441)
#define I2S_WS 16
#define I2S_SD 17
#define I2S_SCK 15
#define I2S_PORT I2S_NUM_0

// Wi-Fi Credentials
const char* ssid = "Redmi Note 14 Pro";
const char* password = "Amine2004@@@";

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_AHTX0 aht;
Adafruit_BMP280 bmp;

bool ahtFound = false;
bool bmpFound = false;
unsigned long lastWifiCheck = 0;

void setupI2S() {
  i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate = 16000,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 4,
    .dma_buf_len = 64,
    .use_apll = false
  };

  i2s_pin_config_t pin_config = {
    .bck_io_num = I2S_SCK,
    .ws_io_num = I2S_WS,
    .data_out_num = -1,
    .data_in_num = I2S_SD
  };

  i2s_driver_install(I2S_PORT, &i2s_config, 0, NULL);
  i2s_set_pin(I2S_PORT, &pin_config);
}

int getNoiseLevel() {
  int32_t samples[128];
  size_t bytes_read = 0;
  i2s_read(I2S_PORT, &samples, sizeof(samples), &bytes_read, portMAX_DELAY);

  int32_t maxSample = -2147483647;
  int32_t minSample = 2147483647;
  int count = bytes_read / 4;

  for (int i = 0; i < count; i++) {
    int32_t val = samples[i] >> 14;
    if (val > maxSample) maxSample = val;
    if (val < minSample) minSample = val;
  }

  // Peak-to-Peak eliminates DC bias completely
  return (count > 0) ? (maxSample - minSample) : 0;
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);

  // Initialize I2C
  Wire.begin(I2C_SDA, I2C_SCL);

  // Initialize OLED
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(WHITE);

  // Initialize AHT20
  if (aht.begin(&Wire)) ahtFound = true;

  // Initialize BMP280 (Try 0x77 then 0x76)
  if (bmp.begin(0x77)) {
    bmpFound = true;
  } else if (bmp.begin(0x76)) {
    bmpFound = true;
  }

  // Initialize Microphone
  setupI2S();

  // Non-blocking Wi-Fi connection with 15s timeout
  display.setTextSize(1);
  display.setCursor(10, 20);
  display.print("Connecting Wi-Fi...");
  display.display();

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 15000) {
    digitalWrite(LED_RED, !digitalRead(LED_RED));
    delay(250);
  }

  if (WiFi.status() == WL_CONNECTED) {
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, HIGH);
  } else {
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_RED, HIGH);
  }
}

void loop() {
  // Background Auto-Reconnect check every 15s
  if (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_RED, HIGH);
    if (millis() - lastWifiCheck > 15000) {
      WiFi.reconnect();
      lastWifiCheck = millis();
    }
  } else {
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, HIGH);
  }

  // Read AHT20
  float temp = 0.0, hum = 0.0;
  if (ahtFound) {
    sensors_event_t h, t;
    aht.getEvent(&h, &t);
    temp = t.temperature;
    hum = h.relative_humidity;
  }

  // Read BMP280
  float press = bmpFound ? (bmp.readPressure() / 100.0F) : 0.0;

  // Read Microphone
  int noise = getNoiseLevel();

  // Render to OLED
  display.clearDisplay();
  display.setTextSize(1);

  // Line 1: Header
  display.setCursor(35, 0);
  display.print("AMINE NODE");
  display.drawLine(0, 10, 127, 10, WHITE);

  // Line 2: Temp & Humidity
  display.setCursor(0, 14);
  display.print("T:");
  display.print(temp, 1);
  display.print("C  H:");
  display.print(hum, 0);
  display.print("%");

  // Line 3: Pressure
  display.setCursor(0, 26);
  display.print("Press: ");
  if (bmpFound) {
    display.print(press, 0);
    display.print(" hPa");
  } else {
    display.print("N/A");
  }

  // Line 4: Noise Level
  // Graphic Voice / VU Meter with noise threshold
  display.setCursor(0, 38);
  display.print("Mic: ");
  display.drawRect(30, 37, 95, 9, WHITE);

  // Filter out electrical baseline hum
  int cleanNoise = (noise > 60) ? (noise - 60) : 0;
  int barWidth = map(cleanNoise, 0, 1500, 0, 91);
  barWidth = constrain(barWidth, 0, 91);

  // Render dynamic intensity
  display.fillRect(32, 39, barWidth, 5, WHITE);

  display.drawLine(0, 49, 127, 49, WHITE);

  // Line 5: Network Status
  display.setCursor(0, 54);
  if (WiFi.status() == WL_CONNECTED) {
    display.print("IP: ");
    display.print(WiFi.localIP());
  } else {
    display.print("Wi-Fi: OFFLINE MODE");
  }

  display.display();
  delay(300);
}