# DC Motor Forward/Backward

**Components:** ESP32 · L293D · DC motor (3-6V) · 2 buttons · supply module · 9V battery  
**Concepts:** H-bridge, PWM, motor control  

---

## Objective

Spin a DC motor in both directions using two buttons: one for on/off, one to switch the direction of rotation.

---

## Wiring

### L293D → ESP32

| L293D         | ESP32      | Role                  |
|---------------|------------|-----------------------|
| PIN 1 (EN1)   | GPIO 4     | Enable (PWM)          |
| PIN 2 (IN1)   | GPIO 18    | Direction wire 1      |
| PIN 7 (IN2)   | GPIO 19    | Direction wire 2      |
| PIN 16 (VCC1) | 5V supply  | Logic power           |
| PIN 8 (VCC2)  | 5V supply  | Motor power           |
| PIN 4, 5      | Common GND | Ground                |

### L293D → Motor

| L293D        | Motor |
|--------------|-------|
| PIN 3 (OUT1) | M+    |
| PIN 6 (OUT2) | M−    |

### Buttons

| Button    | GPIO | Pull resistor  |
|-----------|------|----------------|
| On/off    | 32   | Internal pullup |
| Direction | 26   | Internal pullup |

---

## Control Logic

The L293D is an **H-bridge**: it allows current to flow in either direction through the motor depending on the state of IN1/IN2.

| EN1 | IN1  | IN2  | Motor    |
|-----|------|------|----------|
| PWM | HIGH | LOW  | Forward  |
| PWM | LOW  | HIGH | Backward |
| 0   | X    | X    | Stop     |

---

## Key Concepts

**H-bridge**  
4 transistors arranged in an H shape that reverse the polarity across the motor terminals. This is the fundamental principle behind every DC motor driver.

**Debouncing**  
Mechanical button contacts bounce for 5-20ms on press. Without debouncing, a single press can be read as multiple triggers. Handled here in software with a timer, or in hardware with a 100nF capacitor between the pin and GND.

---
