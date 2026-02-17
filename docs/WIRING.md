# Wiring Diagram: ESP32 Grain Vending Machine

⚠️ **IMPORTANT:** ESP32 uses **3.3V Logic**.
- **DO NOT** feed 12V directly to ESP32 pins. Use the Buck Converter (12V -> 5V) to power the ESP32 (Vin pin).
- **DO NOT** feed 5V signals directly to ESP32 inputs (e.g., from Coin Acceptor if it outputs 5V logic). Use a Voltage Divider or Level Shifter if needed (most coin acceptors are Open Collector, so pull-up to 3.3V is fine).

## 🔌 Power Distribution
```mermaid
graph TD
    PSU[12V 10A PSU] -->|12V| DRV[Stepper Drivers A4988]
    PSU -->|12V| BUCK[Buck Converter LM2596]
    PSU -->|12V| COIN[Coin Acceptor 12V]
    BUCK -->|5V| ESP[ESP32 VIN Pin]
    BUCK -->|5V| LCD[LCD 2004 VCC]
    BUCK -->|5V| HX711[Load Cell VCC]
```

## 🧠 Pin Mapping (ESP32 DOIT DevKit V1)

| Component | Pin Function | ESP32 GPIO | Note |
|-----------|--------------|------------|------|
| **I2C LCD** | SDA | 21 | Data |
| | SCL | 22 | Clock |
| **Coin Acceptor** | Pulse | 27 | Use 10k Pull-up Resistor to 3.3V |
| **Load Cell (HX711)** | DT (Data) | 32 | |
| | SCK (Clock) | 33 | |
| **Buttons** | Button 1 (Rice 1) | 34 | Input Only (Use External Pull-up 10k) |
| | Button 2 (Rice 2) | 35 | Input Only (Use External Pull-up 10k) |
| | Button 3 (Beans) | 36 | Input Only (Use External Pull-up 10k) |
| | Button Confirm | 39 | Input Only (Use External Pull-up 10k) |
| **Stepper 1 (Rice)** | Step | 16 | |
| | Dir | 17 | |
| | Enable | 12 | Shared Enable (Active Low) |
| **Stepper 2 (Rice)** | Step | 18 | |
| | Dir | 19 | |
| **Stepper 3 (Beans)** | Step | 4 | |
| | Dir | 5 | |
| **Ultrasonic** | Trig | 25 | Optional |
| | Echo | 26 | Optional |

## 🧵 Detailed Connections

### 1. Stepper Motor (A4988 Driver)
*   **VMOT:** 12V from PSU (Add 100uF Capacitor across VMOT/GND)
*   **GND:** Common Ground
*   **VDD:** 3.3V from ESP32
*   **1A, 1B, 2A, 2B:** To Stepper Motor Coils
*   **STEP:** To ESP32 GPIO (16, 18, 4)
*   **DIR:** To ESP32 GPIO (17, 19, 5)
*   **ENABLE:** To ESP32 GPIO 12 (All drivers share same Enable pin to save pins)
*   **SLEEP & RESET:** Jump together

### 2. Coin Acceptor (Multi-Coin)
*   **Red (DC 12V):** To PSU 12V
*   **Black (GND):** To PSU GND
*   **White (Coin Signal):** To ESP32 GPIO 27
    *   *Note:* Set Coin Acceptor switch to "NO" (Normally Open) and "Fast" pulse.
    *   *Circuit:* Connect a 10k Resistor from 3.3V to GPIO 27 (Pull-up). The Coin Acceptor pulls this line LOW when a coin drops.

### 3. Load Cell (HX711)
*   **VCC:** 5V (or 3.3V depending on module)
*   **GND:** GND
*   **DT:** GPIO 32
*   **SCK:** GPIO 33
*   **E+, E-, A+, A-:** To Load Cell Wires (Red, Black, White, Green)

### 4. LCD Display (I2C)
*   **VCC:** 5V
*   **GND:** GND
*   **SDA:** GPIO 21
*   **SCL:** GPIO 22
