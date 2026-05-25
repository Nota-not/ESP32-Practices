#include <Arduino.h>

// put function declarations here:
int myFunction(int, int);

const int gasSensorPin = A0; // Connect the MQ sensor's AO pin to Arduino's A0

void setup() {
  Serial.begin(9600); // Initialize serial communication at 9600 baud rate
  pinMode(gasSensorPin, INPUT); // Set the sensor pin as an input
}

void loop() {
  int sensorValue = analogRead(gasSensorPin); // Read the analog value from the sensor

  Serial.print("Gas Sensor Analog Value: ");
  Serial.println(sensorValue); // Print the analog value to the Serial Monitor

  delay(1000); // Wait for a short period before taking the next reading
}