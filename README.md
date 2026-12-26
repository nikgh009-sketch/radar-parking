# Non-Blocking Ultrasonic Parking Radar (Arduino C++)

An embedded Arduino project that reads distance with an **HC-SR04** ultrasonic sensor, drives a **TMB12A05** active buzzer with non-blocking `millis()` timing, and moves a servo motor (`Servo.h`) across distance zones without using `delay()`.

## Demo Video
[Watch the project demo](https://drive.google.com/file/d/1ERFgwJb7kPTSpiSBQWpJGvcl_GQNwixl/view?usp=drive_link)

## How It Works
- **Non-blocking sensor polling:** `getDistanceCm()` measures distance every `50 ms` (`MeasureTime`) using `millis()` and returns `999` on timeout (`25000 us`) so the main loop never freezes.
- **Non-blocking buzzer control:** `updateBuzzer()` toggles sound (`HIGH`) and pause (`LOW`) intervals using `millis()` and a boolean state flag instead of `delay()` loops.
- **Zone-based servo & alert behavior:**
  - **Far (`>= 40 cm` or timeout `999`):** buzzer off (`LOW`), servo at base position (`Open[0]`).
  - **Medium (`15–39 cm`):** slower buzzer pulses, servo at intermediate angle (`Open[1]`).
  - **Close (`< 15 cm`):** faster buzzer pulses, servo at alert angle (`Open[2]`).

## Hardware & Pins
- **Ultrasonic Sensor (HC-SR04):** `TRIG_PIN` -> `8`, `ECHO_PIN` -> `9`
- **Active Buzzer (TMB12A05):** `SOUND_PIN` -> `6`
- **Servo Motor:** `SERVO_PIN` -> `2`

## Key Concepts Practiced
- Replacing blocking `delay()` calls with `millis()` timestamps and state flags
- Modular functions (`getDistanceCm`, `updateBuzzer`) and `if / else if / else` zone logic
- Timeout handling (`999`) for missing ultrasonic echo pulses
