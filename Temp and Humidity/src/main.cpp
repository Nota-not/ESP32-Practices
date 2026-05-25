#include <Arduino.h>
#include <DHT.h>

// put function declarations here:
int myFunction(int, int);
#define DHTPIN 22
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  // put your setup code here, to run once:
  pinMode(2, OUTPUT);
  int result = myFunction(2, 3);
  dht.begin();
  Serial.begin(9600);
  delay(1000);
  Serial.println(F("booting up..."));

  
  
}

void loop() {
  delay(2000); // Delay between readings
      float h = dht.readHumidity();
      float t = dht.readTemperature();

      if (isnan(h) || isnan(t)) {
        Serial.println(F("Failed to read from DHT sensor!"));
        return;
      }

      Serial.print(F("Humidity: "));
      Serial.print(h);
      Serial.print(F("%  Temperature: "));
      Serial.print(t);
      Serial.println(F("°C"));

}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}