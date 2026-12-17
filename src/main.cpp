#include <Arduino.h>
#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();
  
  Serial.println("========================================");
  Serial.println("ESP32 Command Parser Ready");
  Serial.println("Type 'STATUS' and press Enter");
  Serial.println("========================================");
}

void loop() {
  // Check if any serial command has arrived
  if (Serial.available() > 0) {
    // Read input until newline
    String command = Serial.readStringUntil('\n');
    command.trim(); // Strip carriage return (\r) and trailing whitespaces

    if (command.equalsIgnoreCase("STATUS")) {
      // Calculate system uptime
      unsigned long totalSeconds = millis() / 1000;
      unsigned long minutes = totalSeconds / 60;
      unsigned long seconds = totalSeconds % 60;

      // Sample DHT22 sensor readings
      float humidity = dht.readHumidity();
      float temperature = dht.readTemperature();

      Serial.println("\n--- SYSTEM STATUS ---");
      Serial.printf("Uptime: %lu min %lu sec (%lu total seconds)\n", minutes, seconds, totalSeconds);
      
      if (isnan(humidity) || isnan(temperature)) {
        Serial.println("DHT22 Sensor: Error reading data");
      } else {
        Serial.printf("Temperature: %.2f °C\n", temperature);
        Serial.printf("Humidity: %.2f %%\n", humidity);
      }
      Serial.println("---------------------\n");
    } else if (command.length() > 0) {
      Serial.print("Unknown command: '");
      Serial.print(command);
      Serial.println("'. Try typing 'STATUS'.");
    }
  }
}