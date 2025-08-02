# ESP32-CAM Smart Video Doorbell 🚪

A power-efficient, Wi-Fi enabled smart doorbell built around the ESP32-CAM. When triggered, it provides instant user feedback, captures an image, and sends it directly to a Discord channel via a webhook. This project is designed for low power consumption and user-friendly maintenance.

---

## ✨ Key Features

- **Instant Feedback:** A touch-sensitive button immediately activates LEDs and a buzzer, completely independent of the microcontroller's wake-up sequence.
- **Power Efficiency:** Utilizes the ESP32's deep sleep mode to achieve ultra-low power consumption, only waking when the button is pressed.
- **Discord Integration:** Connects to your Wi-Fi to send a photo of your visitor to a specified Discord channel as a webhook notification.
- **Battery Level Monitoring:** An integrated voltage divider allows the ESP32 to estimate the remaining Li-Ion battery charge.
- **User-Friendly Mechanical Design:** Features a hinged enclosure, allowing easy access to the 18650 battery for replacement without disassembling the entire unit.

---

## 🛠️ Hardware Components

- **Microcontroller:** ESP32-CAM
- **Power Source:** 18650 Li-Ion cell with a 5V UPS regulator and charging module.
- **User Input:** Capacitive Touch Button Module (TTP223).
- **Visual Feedback:** 4x White LEDs.
- **Audible Feedback:** Passive Buzzer.
- **Transistor:** BC547B NPN transistor to drive the LEDs.
- **Resistors:** 100kΩ and 1kΩ for the voltage divider.

---

## ⚙️ How It Works

The project's functionality is designed for maximum efficiency and responsiveness.

1.  **Deep Sleep State:** By default, the ESP32-CAM is in a deep sleep state to conserve battery life. The entire system draws minimal current.

2.  **Button Press & Instant Feedback:** When a visitor presses the touch button, two things happen simultaneously:

    - **Hardware-Level Feedback:** A purely electrical circuit is completed, which instantly powers the four white LEDs and the passive buzzer. This provides immediate visual and audible feedback to the user without waiting for the microcontroller to boot.
    - **Wake-Up Signal:** The same button press sends a signal to a GPIO pin on the ESP32, waking it from deep sleep.

3.  **Microcontroller Actions:** Once awake, the ESP32 executes its programmed task:

    - It connects to the pre-configured Wi-Fi network.
    - It initializes the camera and captures a photo.
    - It sends the captured image to the specified Discord webhook URL.

4.  **Return to Sleep:** After successfully sending the notification, the ESP32-CAM's role is complete. It immediately re-enters deep sleep mode to await the next event.

---

## 🔌 Key Design Choices

Several key decisions were made to optimize the doorbell's performance and usability.

### LED Driver

To ensure the LEDs are bright, they are powered directly from the 5V supply rail. A **BC547B transistor** acts as an electronic switch. The low-current signal from the touch button controls the transistor, allowing it to switch the much higher current required to brightly illuminate the four LEDs without risking damage to the microcontroller.

### Battery Monitoring 🔋

To enable battery life estimation, a **voltage divider** is used. The circuit reduces the Li-Ion battery's voltage (which can be up to 4.2V) to a level that is safe for the ESP32's Analog-to-Digital Converter (ADC) pin (typically max 3.3V). The voltage is calculated using the formula:

$$ V*{out} = V*{in} \times \frac{R_2}{R_1 + R_2} $$

Where $R_1 = 100k\Omega$ and $R_2 = 1k\Omega$. The ESP32 reads the $V_{out}$ and the firmware calculates the approximate battery level.

### Mechanical Design

The enclosure is designed with a **hinged cover for the battery compartment**. This practical feature allows the 18650 cell to be quickly swapped without needing any tools or requiring the disassembly of the main housing, making maintenance simple and fast.

### Gallery

![Showcase](/Images/Showcase1.jpeg)
![Showcase1](/Images/Showcase.jpeg)
![Showcase2](/Images/Showcase3.jpeg)
![Inside](/Images/Inside.jpeg)
![Inside1](/Images/Inside1.jpg)
![Result](/Images/Result.png)
