# Traffic Light

## Demo

<!-- Add your demo below. Replace the placeholder line with one of these:
     Image or GIF:  ![Traffic light demo](path/to/demo.gif)
     Video link:    [Watch the demo](https://link-to-video)
-->

_Demo coming soon._

## What It Does

This Arduino UNO Q app runs a traffic light that reacts to motion. An LCD shows the current state.

| State | Light | LCD | When |
| --- | --- | --- | --- |
| Go | Green | `GO` | Default, no motion detected |
| Wait | Yellow | `WAIT` | Motion detected, lasts 2 seconds |
| Stop | Red | `STOP` and a countdown, e.g. `Green in 5 s` | Until there has been no motion for 5 seconds |

Any motion while the light is red restarts the 5-second countdown.

## Folder Structure

```
Motion-Sensor-Driven-Traffic-Light/
├── app.yaml
├── python/
│   └── main.py
└── sketch/
    ├── sketch.ino
    └── sketch.yaml
```

- **Root folder:** describes the app to Arduino App Lab.
- **`python/`:** runs on the UNO Q's Linux processor.
- **`sketch/`:** runs on the UNO Q's microcontroller, which is wired to the lights, sensor and LCD.

**How they work together:** App Lab uses `app.yaml` to identify the app, then runs the Python and sketch parts together. The sketch handles all of the traffic light logic, while the Python part keeps the app running.

## Files

### Root folder

- **`app.yaml`:** sets the app's name and icon, and lists the ports and bricks (add-on App Lab modules) it uses. This app uses neither.

### `python/`

- **`main.py`:** starts the app with `App.run()` and keeps it running.

### `sketch/`

- **`sketch.ino`:** the main program. It reads the motion sensor, switches the lights and updates the LCD.
- **`sketch.yaml`:** the build settings, including the board platform and the LCD library that `sketch.ino` needs.

## How to Use

### 1. Gather the parts

- Arduino UNO Q
- Red, yellow and green LEDs, each with a resistor (e.g. 220 Ω)
- PIR motion sensor
- 16x2 LCD with a PCF8574 I2C backpack
- Breadboard and jumper wires

### 2. Wire the circuit

| Component | UNO Q pin |
| --- | --- |
| Red LED | D2 |
| Yellow LED | D3 |
| Green LED | D4 |
| PIR sensor OUT | D5 |
| LCD SDA | SDA |
| LCD SCL | SCL |

Connect every component to GND, and connect the sensor and LCD to the supply voltage they require.

### 3. Add the app to the board

In a terminal on the UNO Q, run:

```bash
cd ~/ArduinoApps
git clone https://github.com/DarshAnup2006/Motion-Sensor-Driven-Traffic-Light.git
```

### 4. Run it

1. Open Arduino App Lab and connect to the UNO Q.
2. Open **Traffic Light** from your apps and click **Run**.
3. Wait for the green light and `GO` on the LCD.
4. Move in front of the sensor. The light turns yellow, then red.
5. Stay still or move away. The light returns to green when the countdown ends.
