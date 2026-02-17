# Code Documentation: Smart Grain Vending Machine
**Version:** 1.0.0 (MVP)
**Author:** เก๋า (Gao) for คุณอภิวัฒน์ ชาววิไล

## 1. Overview
The firmware controls 3 stepper motors to dispense grains based on coin inputs. It uses an interrupt-driven approach for accurate coin counting and non-blocking motor control.

---

## 2. Key Features
- **Multi-Coin Support:** Interrupt-based pulse counting (GPIO 27).
- **Smooth Dispensing:** Acceleration/Deceleration control via `AccelStepper`.
- **User Interface:** 20x4 LCD Display (I2C) shows credit & menu.
- **Load Cell Ready:** `HX711` library integrated for future weight-based dispensing.

---

## 3. Pin Configuration (ESP32)
| Component | Pin | Function |
|-----------|-----|----------|
| **Coin Acceptor** | 27 | Pulse Input (Interrupt) |
| **LCD (I2C)** | 21 (SDA), 22 (SCL) | Display |
| **Load Cell** | 32 (DT), 33 (SCK) | Weight Sensor |
| **Buttons** | 34, 35, 36, 39 | Input Selection |
| **Stepper 1** | 16 (Step), 17 (Dir) | Rice A |
| **Stepper 2** | 18 (Step), 19 (Dir) | Rice B |
| **Stepper 3** | 4 (Step), 5 (Dir) | Beans |
| **Enable** | 12 | Motor Enable (Active LOW) |

---

## 4. Code Logic Explained

### 4.1 Coin Handling (Interrupt)
The coin acceptor sends pulses (e.g., 1 pulse = 1 Baht). We use an interrupt to catch these fast signals without blocking the main loop.
```cpp
void IRAM_ATTR onCoinPulse() {
  coinPulses++;
  lastPulseTime = millis();
}
```
*   **Debounce Logic:** In `loop()`, we wait for `500ms` of silence after the last pulse to confirm the total amount inserted.

### 4.2 Dispensing Mechanism
The `dispenseItem(index, price)` function handles the motor movement.
*   **Current Logic (Time/Step Based):** Rotates the motor for a fixed number of steps (`targetPos + 4000`).
*   **Future Logic (Weight Based):** Will read `scale.get_units()` inside the `while` loop and stop when target weight is reached.

### 4.3 Calibration
You MUST calibrate the Load Cell before deployment:
1.  Uncomment `Serial.println(scale.get_units())` in `loop()`.
2.  Place a known weight (e.g., 1kg) on the scale.
3.  Adjust `calibration_factor` in `main.cpp` until the output matches the known weight.

---

## 5. How to Flash
1.  Install **VS Code** + **PlatformIO** extension.
2.  Open this project folder.
3.  Connect ESP32 via USB.
4.  Click **Upload** (Arrow icon) in the bottom toolbar.
5.  Open **Serial Monitor** (Plug icon) to debug (Baud Rate: 115200).

---

## 6. Troubleshooting
*   **Motor Vibrates but doesn't turn:** Check wiring pairs (A+/A- and B+/B-). Try swapping one pair.
*   **LCD Blank:** Adjust the potentiometer (contrast knob) on the back of the I2C module.
*   **Coin Count Wrong:** Check if coin acceptor is set to "Fast" or "Medium" speed. ESP32 might miss very fast pulses if code is heavy (optimize interrupt).
