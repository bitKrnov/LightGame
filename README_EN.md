# 🕹️ LightGame – 1D LED Arcade on Arduino

**LightGame** is a 1D electronic arcade game built on an Arduino Nano microcontroller, a 54-LED addressable WS2812B RGB LED strip, and 3 color buttons (with optional LED backlighting). The project features 9 integrated game modes—from reflex and rhythm games to memory challenges and 2-player duels—with built-in power safety management for standard USB-C power sources.

---

## ⚡ Main Features

* **9 Built-in Games:** Target Shooter, Color Mixer, Reflex Ping-Pong, Simon Says, Laser Dodger, Bomb Defuse, Speed Duel, 1D Guitar Hero, and 2-Player Tug of War.
* **Backlit & Standard Button Support:** The `HAS_BUTTON_LEDS` configuration flag lets you switch between backlit buttons (pins 10–12) and standard unlit buttons.
* **Visual Menu & Countdown:** Easy game selection using the buttons with visual feedback directly on the LED strip.
* **USB Power Safe:** Integrated power management ensures total current draw never exceeds $0.5\,\text{A}$ ($500\,\text{mA}$).

---

## 🛠️ Hardware Requirements

| Component | Description / Specification | Qty |
| :--- | :--- | :---: |
| **Microcontroller** | Arduino Nano (ATmega328P) | 1 |
| **LED Strip** | WS2812B / 5V / 60 LEDs/m (54 LEDs total) | 1 |
| **Buttons** | Push buttons (Red, Green, Blue) – backlit or standard | 3 |
| **Resistor** | $330\,\Omega$ to $470\,\Omega$ (data line protection) | 1 |
| **Capacitor** | Electrolytic $1000\,\mu\text{F} / 6.3\text{V}+$ (power filter) | 1 |
| **Power Supply** | USB-C cable + 5V USB charger / port (min. 0.5A) | 1 |

---

## 📐 Wiring Diagram

```text
               +-------------------+
               |   Arduino Nano    |
               |                   |
 USB 5V ------>| 5V                |
 GND ----------| GND               |
               |                   |
               |  D2 (Pull-Up) <---|---- [RED Button]   ---- GND
               |  D3 (Pull-Up) <---|---- [GREEN Button] ---- GND
               |  D4 (Pull-Up) <---|---- [BLUE Button]  ---- GND
               |                   |
               |  D10 (LED R)* --->|---- [RED Backlight] --- GND
               |  D11 (LED G)* --->|---- [GREEN Backlight] --- GND
               |  D12 (LED B)* --->|---- [BLUE Backlight]  --- GND
               |                   |
               |  D6 (Data) ------[ 330Ω Resistor ]----> WS2812B DIN
               +-------------------+
               * Only when HAS_BUTTON_LEDS is true (use series resistors as required by LEDs)

 Power Rails:
  5V  --------------------------------------------------+---> WS2812B VCC
                                                        |
 GND ---------------------------------------------------+---> WS2812B GND
                                                        |
                                            [ 1000µF Capacitor ]
```

---

## 💻 Setup and Installation

### 1. Software Requirements
* [Arduino IDE](https://www.arduino.cc/en/software) (version 1.8.x or 2.x)
* **FastLED** library (available via Library Manager)

### 2. Configuration and Uploading
1. Open **Arduino IDE**.
2. Install the FastLED library: Navigate to `Tools -> Manage Libraries...` (Ctrl+Shift+I) and search for **FastLED**.
3. Open the `LightGame.ino` sketch from this repository.
4. Set `#define HAS_BUTTON_LEDS true` at the top for backlit buttons on pins `10–12`, or `false` for standard unlit buttons.
5. Connect the Arduino Nano via USB cable, select `Arduino Nano` (and `ATmega328P (Old Bootloader)` if needed), and pick the correct COM Port.
6. Click **Upload**.

---

## 🎮 Games & Controls

### Menu Navigation
* **Red Button:** Previous game
* **Green Button:** Next game
* **Blue Button:** Confirm game selection

---

### Game Modes Overview

1. **Target Shooter:** Color targets approach from the far end. Press the corresponding color button to fire a projectile and destroy the target.
2. **Color Mixer:** Advanced shooter variant. Requires pressing 2 buttons simultaneously to shoot combined color projectiles (e.g., Red + Green = Yellow).
3. **Reflex Ping-Pong:** Bounce the ball near the player end by pressing the matching color button; the ball changes color when bouncing off the far end of the strip.
4. **Simon Says:** Starts with slower color playback (without a green "GO!" flash after countdown) and gradually speeds up. Memorize the sequence and repeat it.
5. **Laser Dodger:** Change your shield color to match the incoming obstacle. Obstacles keep moving smoothly even while a button is held down.
6. **Bomb Defuse:** Disarm the expanding red fuse by pressing the matching color button near the target LED. Hits push the fuse back and score points; misses push the fuse forward and speed up ticks.
7. **Speed Duel:** Multi-round reaction game with a `2000 ms` response window shown as a shrinking bar. Faster accurate presses earn more points and advance to the next round.
8. **Rhythm Game (1D Guitar Hero):** Starts slower with a 10-LED white hit zone. As your score increases, notes move faster and the hit zone shrinks down to 3 LEDs.
9. **Tug of War (2 Players):** Head-to-head battle. Player 1 (Red button) and Player 2 (Blue button) mash their buttons to pull the central light point to their side.

---

## ⚙️ Power Management & Safety

WS2812B LEDs can draw up to $60\,\text{mA}$ per LED at full white brightness (RGB). For a 54-LED strip, the theoretical maximum draw could reach $3.24\,\text{A}$.

This project uses two safety mechanisms to safely run from standard USB ports ($5\,\text{V} / 0.5\,\text{A}$):
* **Global Brightness Limit:** `FastLED.setBrightness(64);` (caps brightness at ~25%).
* **Dynamic Current Limiter:** `FastLED.setMaxPowerInVoltsAndMilliamps(5, 500);` dynamically calculates LED draw and limits peak consumption to $500\,\text{mA}$.

---

## 📜 License

This project is licensed under the [MIT License](LICENSE).