# Doorbell ESP32-CAM Case Files

This folder contains all 3D-printable case parts designed for an ESP32-CAM based smart doorbell. The design allows easy maintenance, modular access, and includes space for all necessary electronics. Below is a description of each component and its purpose.

---

## 🧩 Components Overview

### `Doorbell_Midframe`

- **Print this part first** – it is the core structural frame.
- Holds the main electronics:
  - Prototype board with solderable holes
  - ESP32-CAM socket
  - Voltage divider
  - Transistor (for LED control using 5V regulated power from the 18650 Li-ion UPS circuit)
  - Header pins for the touch button and LED connections

---

### `Doorbell_top1`

- A top cover for the ESP32-CAM module
- Provides protection for the upper part of the doorbell
- Can be printed in standard opaque material

---

### `Doorbell_top2`

- Holds the **glass panel** with the touch button behind it
- Recommended to print with **semi-transparent filament** so the white LEDs underneath can shine through

---

### `Doorbell_bottom`

- The bottom part that connects to `Midframe`, `top1`, and `top2`
- Should only be mounted **after all components are assembled**
- Contains **4 M3 mounting holes** for attachment to any surface
- I used **two small hinges** to allow:
  - Easy access to the battery
  - Adjustable tilt for the doorbell module

---

### `Doorbell_bottomLid`

- A detachable lid for the 18650 battery compartment
- Enables quick battery swaps **without disassembling the entire case**

---

## 🔧 Assembly Notes

1. Start with printing and assembling the `Doorbell_Midframe`.
2. Secure your electronics inside.
3. Mount `top1` and `top2` to the top of the midframe.
4. Use `bottom` and `bottomLid` once everything is connected and finalized.
5. Optionally install hinges for ergonomic access and alignment adjustment.

---

## 📦 File Summary

| File Name            | Purpose                                                      |
| -------------------- | ------------------------------------------------------------ |
| `Doorbell_top1`      | Protective cover for ESP32-CAM upper area                    |
| `Doorbell_top2`      | Panel holder for glass + touch sensor, should be translucent |
| `Doorbell_Midframe`  | Core structural frame with all electronics                   |
| `Doorbell_bottom`    | Bottom shell with M3 holes, connects all other parts         |
| `Doorbell_bottomLid` | Easy-access lid for 18650 battery compartment                |

---

## 🛠 Suggested Tools & Parts

- ESP32-CAM
- Capacitive Touch Button (e.g., TP223)
- White LEDs
- BC547B transistor
- 18650 Li-ion cell with 5V UPS module
- Voltage divider (100kΩ + 1kΩ)
- Header pins, solderable prototype board
- Hinges (optional)

---

## 🛠 Assembly pictures

![pic1](/Images/Assembled_render.png)
![pic2](/Images/Assembled_render1.png)
![pic3](/Images/Assembled_render2.png)
![pic4](/Images/Assembled_render3.png)
Happy printing! 🧪
