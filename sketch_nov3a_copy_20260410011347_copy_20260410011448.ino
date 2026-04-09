#define BLYNK_TEMPLATE_ID "TMPL33M0dIe05"
#define BLYNK_TEMPLATE_NAME "Air Quality Monitor1"
#define BLYNK_AUTH_TOKEN "1ET6N_SeyudXJYSYh6sJuNeJymLyrlFZ"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// 🔹 WiFi credentials
char ssid[] = "Galaxy A14 5G 623D";
char pass[] = "jerrypearl";

// 🔹 DHT settings
#define DHTPIN 4        // GPIO where DHT11 is connected
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// 🔹 MQ sensor pin
#define MQ_PIN 34       // Analog pin

// 🔹 Blynk timer
BlynkTimer timer;

// 🔹 Function to send data
void sendData() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int airValue = analogRead(MQ_PIN);

  // Check if DHT works
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  // Print in Serial Monitor
  Serial.print("Temp: ");
  Serial.print(temperature);
  Serial.print(" °C | Hum: ");
  Serial.print(humidity);
  Serial.print(" % | Air: ");
  Serial.println(airValue);

  // 🔥 Send to Blynk (IMPORTANT)
  Blynk.virtualWrite(V0, temperature);
  Blynk.virtualWrite(V1, humidity);
  Blynk.virtualWrite(V2, airValue);
}

void setup() {
  Serial.begin(115200);

  dht.begin();

  // Connect to Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Run sendData every 2 seconds
  timer.setInterval(2000L, sendData);
}

void loop() {
  Blynk.run();
  timer.run();
}
