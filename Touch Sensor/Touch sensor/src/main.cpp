#include <Arduino.h>
#define TOUCH_PIN 4  // Choose a touch-enabled GPIO pin
// Use the onboard LED pin (GPIO2) so the board's built-in LED indicates touch
// Note: GPIO2 is often safe but is a strapping/boot pin on some boards; if you have boot issues, pick another pin.
#define LED_PIN 2


// put function declarations here:
int myFunction(int, int);
// runtime-calculated threshold (set by calibration)
int threshold = 400;
// if true: touch when value > threshold; if false: touch when value < threshold
bool thresholdGreater = true;
// If true, use digitalRead on TOUCH_PIN (useful for breakout modules like TTP223)
bool useDigital = false;
// If using digital, digitalActiveHigh==true means digital HIGH == touch
bool digitalActiveHigh = true;

// calibration parameters (increased so user has more time and samples are more stable)
const int CAL_SAMPLES = 120;
const int CAL_SAMPLE_DELAY_MS = 40;
// debounce/stability window for touch state changes (ms)
const unsigned long DEBOUNCE_MS = 50;
// Digital-only mode confirmation: require this many consecutive active reads to accept a touch
const int DIGITAL_CONFIRM_READS = 6;

// calibration helper
int sampleAverage(int pin, int samples, int delayMs) {
  long sum = 0;
  for (int i = 0; i < samples; ++i) {
    sum += touchRead(pin);
    delay(delayMs);
  }
  return (int)(sum / samples);
}

int sampleDigitalCount(int pin, int samples, int delayMs) {
  int highCount = 0;
  for (int i = 0; i < samples; ++i) {
    if (digitalRead(pin) == HIGH) highCount++;
    delay(delayMs);
  }
  return highCount;
}

void calibrateTouch() {
  Serial.println("--- Touch calibration ---");
  Serial.println("Make sure you DO NOT touch the pad. Sampling baseline...");
  int idle = sampleAverage(TOUCH_PIN, CAL_SAMPLES, CAL_SAMPLE_DELAY_MS);
  Serial.print("Idle average: "); Serial.println(idle);

  Serial.println("Now touch the pad and hold for several seconds...");
  delay(5000);
  int touched = sampleAverage(TOUCH_PIN, CAL_SAMPLES, CAL_SAMPLE_DELAY_MS);
  Serial.print("Touched average: "); Serial.println(touched);

  int diff = abs(touched - idle);
  // If analog touchRead doesn't change meaningfully, try digitalRead fallback (TTP223-style modules)
  if (diff < 8 || (idle == 0 && touched == 0)) {
    Serial.println("Analog touchRead shows no meaningful change. Trying digitalRead fallback (for sensor modules)...");
  // configure pin as digital input
  pinMode(TOUCH_PIN, INPUT);
  delay(200);
  Serial.println("Sampling digital output while untouched...");
  int idleHigh = sampleDigitalCount(TOUCH_PIN, CAL_SAMPLES, CAL_SAMPLE_DELAY_MS);
  Serial.print("Idle HIGH count: "); Serial.println(idleHigh);
  Serial.println("Now touch the module (or press) and hold for several seconds...");
  delay(5000);
  int touchedHigh = sampleDigitalCount(TOUCH_PIN, CAL_SAMPLES, CAL_SAMPLE_DELAY_MS);
    Serial.print("Touched HIGH count: "); Serial.println(touchedHigh);

    if (idleHigh == touchedHigh) {
      Serial.println("Digital sampling also shows no change. Calibration failed. Check wiring and module type.");
      return;
    }

    useDigital = true;
    // If touchedHigh > idleHigh then HIGH corresponds to touch
    digitalActiveHigh = (touchedHigh > idleHigh);
    Serial.print("Digital mode: touch is "); Serial.println(digitalActiveHigh ? "HIGH" : "LOW");
    Serial.println("Calibration complete (digital mode).");
    Serial.println("--------------------------");
    return;
  }

  // Decide detection direction and midpoint threshold for analog mode
  thresholdGreater = (touched > idle);
  threshold = (idle + touched) / 2;
  Serial.print("Calibration complete. threshold="); Serial.print(threshold);
  Serial.print("  detection: ");
  Serial.println(thresholdGreater ? "touch when value > threshold" : "touch when value < threshold");
  Serial.println("--------------------------");
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  int result = myFunction(2, 3);
  // Ensure the onboard LED (GPIO2) can be driven; external LED (if used) should have a resistor
  pinMode(LED_PIN, OUTPUT);
  pinMode(TOUCH_PIN, INPUT);
  digitalWrite(LED_PIN, LOW); // turn the LED off by making the voltage LOW

  // Skip calibration entirely and operate in digital-only mode.
  useDigital = true;
  // If your module outputs HIGH on touch, keep digitalActiveHigh = true; set to false if it outputs LOW on touch.
  digitalActiveHigh = true;
  if (digitalActiveHigh) pinMode(TOUCH_PIN, INPUT); else pinMode(TOUCH_PIN, INPUT_PULLUP);
  Serial.println("Running in digital-only mode (no calibration). Adjust DIGITAL_CONFIRM_READS if needed.");
}

void loop() {
  // put your main code here, to run repeatedly:
  static unsigned long lastPrint = 0;
  const unsigned long PRINT_INTERVAL = 200; // ms, throttle serial prints
  static bool lastTouched = false;
  static bool pendingTouched = false;
  static unsigned long lastChangeTime = 0;

  bool touched = false;
  if (useDigital) {
    int state = digitalRead(TOUCH_PIN);
    touched = digitalActiveHigh ? (state == HIGH) : (state == LOW);
    // debounce: require stability for DEBOUNCE_MS before committing change
    if (touched != pendingTouched) {
      // state changed; start time window
      pendingTouched = touched;
      lastChangeTime = millis();
    } else {
      // state is same as pending; if stable long enough, commit
      if ((millis() - lastChangeTime) >= DEBOUNCE_MS && pendingTouched != lastTouched) {
        digitalWrite(LED_PIN, pendingTouched ? HIGH : LOW);
        lastTouched = pendingTouched;
      }
    }
    // throttle serial prints
    if (millis() - lastPrint > PRINT_INTERVAL) {
      Serial.print("Digital Touch State: ");
      Serial.println(state == HIGH ? "HIGH" : "LOW");
      if (touched) Serial.println("Touch Detected (digital)!");
      lastPrint = millis();
    }
  } else {
    int touchValue = touchRead(TOUCH_PIN);
    touched = thresholdGreater ? (touchValue > threshold) : (touchValue < threshold);
    // debounce: require stability for DEBOUNCE_MS before committing change
    if (touched != pendingTouched) {
      pendingTouched = touched;
      lastChangeTime = millis();
    } else {
      if ((millis() - lastChangeTime) >= DEBOUNCE_MS && pendingTouched != lastTouched) {
        digitalWrite(LED_PIN, pendingTouched ? HIGH : LOW);
        lastTouched = pendingTouched;
      }
    }
    // throttle serial prints
    if (millis() - lastPrint > PRINT_INTERVAL) {
      Serial.print("Touch Value: ");
      Serial.println(touchValue);
      if (touched) Serial.println("Touch Detected!");
      lastPrint = millis();
    }
  }


}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
} 
 