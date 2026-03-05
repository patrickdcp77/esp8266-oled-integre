#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// ESP8266 custom I2C pins
constexpr uint8_t OLED_SDA = 5;  // GPIO5
constexpr uint8_t OLED_SCL = 4;  // GPIO4

// Change to 128x32 if your module is a 0.91" display
constexpr uint8_t SCREEN_WIDTH = 128;
constexpr uint8_t SCREEN_HEIGHT = 64;
constexpr uint8_t OLED_ADDR = 0x3C;

// DHT22 data pin (change if needed)
constexpr uint8_t DHT_PIN = 14;  // GPIO14
constexpr uint8_t DHT_TYPE = DHT22;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  Serial.begin(115200);
  delay(200);

  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED init failed");
    while (true) {
      delay(1000);
    }
  }

  dht.begin();

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("ESP8266 + OLED + DHT22");
  display.print("DHT pin GPIO");
  display.println(DHT_PIN);
  display.display();
}

void loop() {
  static uint32_t last = 0;

  // DHT22 should be read at about 2s interval
  if (millis() - last >= 2000) {
    last = millis();

    float humidity = dht.readHumidity();
    float temperatureC = dht.readTemperature();

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);

    if (isnan(humidity) || isnan(temperatureC)) {
      Serial.println("DHT read failed");
      display.println("DHT22: erreur lecture");
      display.println("Verifie cablage");
    } else {
      Serial.print("Humidite: ");
      Serial.print(humidity, 1);
      Serial.print(" %  Temp: ");
      Serial.print(temperatureC, 1);
      Serial.println(" C");

      display.println("DHT22 mesure");
      display.print("Temp: ");
      display.print(temperatureC, 1);
      display.println(" C");
      display.print("Hum : ");
      display.print(humidity, 1);
      display.println(" %");
    }

    display.display();
  }
}