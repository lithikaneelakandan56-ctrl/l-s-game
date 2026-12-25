# 🎮 L's Game – ESP32 Mini Handheld Game Console
A DIY mini handheld gaming console built using an **ESP32 microcontroller, a 0.96-inch OLED display, and a joystick module**.
L's Game brings classic arcade-style gaming to a compact DIY device. It features four interactive games, joystick-based controls, and high-score tracking.

## ✨ Features

- 🎮 Interactive start screen and game selection menu.
- 🐍 Four built-in arcade games.
- 🏆 High-score saving for Snake, Car Dodge, and Brick Breaker.
- 🕹️ Joystick-based navigation and gameplay.
- 🔙 Hold the joystick button to exit any game.
- 🖥️ Compact 128×64 OLED display.
- ⚡ Powered by an ESP32 development board.

## 🕹️ Available Games

| Game | Description |
|---|---|
| 🐍 Snake | Control the snake, eat food, and avoid hitting walls or yourself. |
| 🏓 Pong | Play a simple paddle game. The first to reach 5 points wins. |
| 🚗 Car Dodge | Move left and right to avoid incoming traffic. |
| 🧱 Brick Breaker | Break all 32 bricks using the paddle within 3 lives. |

## 🧰 Hardware Components

| Component | Quantity |
|---|---|
| ESP32 Development Board | 1 |
| 0.96-inch OLED Display (128×64, SSD1306, I2C) | 1 |
| Joystick Module | 1 |
| Breadboard | 1 |
| Jumper Wires | As required |
| USB Data Cable | 1 |

## 🔌 Circuit Connections

### OLED Display to ESP32

| OLED Pin | ESP32 Pin |
|---|---|
| GND | GND |
| VCC | 3V3 |
| SCL | GPIO 22 |
| SDA | GPIO 21 |

### Joystick Module to ESP32

| Joystick Pin | ESP32 Pin |
|---|---|
| GND | GND |
| +5V / VCC | 3V3 |
| VRx | GPIO 34 |
| VRy | GPIO 35 |
| SW | GPIO 32 |

**⚠️ Important:** Power the joystick module using 3.3V, not 5V, to protect the ESP32.

## 📸 Hardware Preview

![L's Game Hardware](preview.jpeg)
![L's Game Hardware](<menu page .jpeg>)

## 🔌 Circuit Diagram

![Circuit Diagram](Screenshot%202026-12-26%20044306.png)

*ESP32 connections with the OLED display and joystick module.*

## 💻 Software Requirements

- Arduino IDE
- ESP32 Board Package
- Adafruit SSD1306 Library
- Adafruit GFX Library

## 🚀 Installation and Setup

### 1. Install Arduino IDE

Download and install the Arduino IDE:

https://www.arduino.cc/en/software

### 2. Configure ESP32 Board Support

Open Arduino IDE and navigate to:

**File → Preferences → Additional Boards Manager URLs**

Add the following URL:

```text
https://espressif.github.io/arduino-esp32/package_esp32_index.json
```

Open Boards Manager, search for `esp32`, and install the ESP32 package.

### 3. Install Required Libraries

Navigate to **Sketch → Include Library → Manage Libraries**.

Install:
- Adafruit SSD1306
- Adafruit GFX Library

### 4. Upload the Code

1. Open `LsGame.ino` in Arduino IDE.
2. Connect the ESP32 to your computer using a USB data cable.
3. Select **ESP32 Dev Module** under Tools → Board.
4. Select the correct COM port.
5. Click Upload.

## 🕹️ Game Controls

| Location | Input | Action |
|---|---|---|
| Start Screen | Short Press | Open game menu |
| Game Menu | Joystick Up/Down | Select a game |
| Game Menu | Short Press | Start selected game |
| Game Menu | Hold for 1 second and release | Return to start screen |
| During Gameplay | Hold for 1 second and release | Return to game menu |

## 🏆 High Score System

High scores are tracked for:
- Snake
- Car Dodge
- Brick Breaker

Pong uses a first-to-5 scoring system.

## 📁 Project Structure

```text
Ls-Game/
│
├── LsGame.ino
├── README.md
│
└── images/
    ├── hardware.jpg
    └── circuit-diagram.png
```

## 🔮 Future Improvements

- 🔊 Add a buzzer for gaming sound effects.
- 🔋 Add rechargeable battery support.
- 📦 Design a 3D-printed or cardboard enclosure.
- 🎨 Improve game animations and display effects.
- 🏅 Add more arcade games.

## 👩‍💻 Built With

- ESP32
- Arduino IDE
- C/C++
- SSD1306 OLED Display
- Joystick Module

## ❤️ Project

**L's Game** is a DIY electronics and embedded systems project created to explore microcontrollers, hardware interfacing, joystick input, OLED graphics, and game development.

Built with curiosity, creativity, and a love for gaming! 🎮
