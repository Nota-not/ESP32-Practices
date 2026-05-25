Touch Sensor (ESP32)
=====================

This small project reads a capacitive touch sensor on an ESP32 and lights an external LED when touch is detected.

Pins used in `src/main.cpp`
- TOUCH_PIN: GPIO 4 (touch-capable pin)
- LED_PIN: GPIO 5 (external LED output)

Wiring
- External LED:
  - LED anode -> 220Ω resistor -> GPIO 5 (LED_PIN)
  - LED cathode -> GND
- Touch pad / module:
  - Connect the module's touch pad to GPIO 4 or use a bare copper pad/wire connected to GPIO 4
  - Connect module VCC to 3.3V and GND to GND
  - If the touch module has its own indicator LED or jumper, ensure you aren't powering your external LED from the module's VCC or indicator output.

Troubleshooting: touch reads 0 and doesn't change
- Confirm touch-capable pin: Not all GPIOs support touchRead; GPIO 4 is touch-capable on most ESP32 variants but check your board's datasheet.
- Grounding: Capacitive touch requires a proper ground reference. Make sure the ESP32 GND is connected to the touch module GND and you are touching relative to that ground.
- Wiring: Make sure your external LED isn't tied to or powered by the touch module's indicator pin.
- Polarity of readings: On some boards touching the pad decreases the raw `touchRead()` value (touchValue becomes smaller). The sketch assumes `touchValue > threshold` indicates a touch. If you see lower values when touched, invert the comparison (use `touchValue < threshold`).
- Calibration: Print raw values to Serial while touching and not touching. Use those numbers to choose an appropriate `threshold`.
- Noise: If readings are unstable, average several `touchRead()` samples or add simple debounce logic (require several consecutive readings above/below threshold).
- Boot pins: Avoid using pins that affect ESP32 boot mode for LEDs or sensors (GPIO0, GPIO2, GPIO15). GPIO5 is typically safe but verify your board.

Quick debugging steps
1. Open Serial Monitor (9600 baud) and watch the printed "Touch Value" while touching and not touching the pad. Note the numbers.
2. If values stay 0, check wiring and whether `touchRead()` is supported on your pin.
3. Try a different touch-capable pin (e.g., 0, 2, 12, 13, 14, 15, 27, 33, 32 depending on board) and update `TOUCH_PIN` in `main.cpp`.

If you want, I can add a small calibration routine to the sketch that prints min/max idle and touched values and suggests a threshold automatically.