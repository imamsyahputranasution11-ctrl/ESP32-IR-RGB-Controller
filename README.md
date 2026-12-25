# ESP32 IR RGB Controller

Control an RGB LED using an **ESP32** and an **Infrared (IR) remote**. Each remote button switches the LED color or enables an automatic RGB color cycle.

![ESP32 IR RGB Controller Wiring](images/wiring.png)

---

## Features

- Turn all RGB LED channels off (button `0`)
- Switch to **Red**, **Green**, or **Blue** (buttons `1`–`3`)
- Run an automatic color cycle: Red -> Green -> Blue every 1 second (button `4`)
- Ignores unrecognized buttons and IR repeat codes so automatic mode stays active
- Logs received IR hex codes to the Serial Monitor (`115200` baud) for easy remapping

---

## Hardware Requirements

- ESP32 DevKit
- IR receiver module (VS1838B)
- IR remote control
- Common-cathode RGB LED
- 3 x 220 ohm resistors
- Breadboard and jumper wires
- USB cable

---

## Library Dependencies

- **[IRremote](https://github.com/Arduino-IRremote/Arduino-IRremote)** (`v3.x` or `v4.x`, using the `IrReceiver.decodedIRData.decodedRawData` API)

Install via Arduino IDE: **Sketch -> Include Library -> Manage Libraries -> search `IRremote`**.

---

## Wiring

| Component | ESP32 GPIO |
| --- | --- |
| IR Receiver `OUT` | GPIO 2 *(see note below)* |
| LED Red | GPIO 25 |
| LED Green | GPIO 26 |
| LED Blue | GPIO 27 |
| VCC | 3.3V |
| GND | GND |

> **Hardware note:** On many ESP32 DevKit boards, `GPIO 2` is connected to the onboard LED and acts as a boot strapping pin. If you encounter upload or boot issues while the IR receiver is attached, move `IR_PIN` to another input-capable GPIO (for example `GPIO 15` or `GPIO 4`).

---

## Remote Button Mapping

| Button | HEX Code | Function |
| --- | --- | --- |
| `0` | `0xF20DFF00` | All LEDs Off |
| `1` | `0xF30CFF00` | Red |
| `2` | `0xE718FF00` | Green |
| `3` | `0xA15EFF00` | Blue |
| `4` | `0xF708FF00` | Auto Cycle (Red -> Green -> Blue) |

If your remote sends different codes, open the Serial Monitor at `115200` baud, press each button, and update the `case` values in `code/RGB_IR_Controller.ino`.

---

## How to Run

1. Install the Arduino IDE and ESP32 board support package.
2. Install the **IRremote** library (`v3.x` or `v4.x`).
3. Wire the components as shown in the table and diagram above.
4. Open `code/RGB_IR_Controller.ino`, select your ESP32 board and port, and upload.
5. Point the IR remote at the receiver and press buttons `0`–`4`.

> **Note on brightness:** Currently, `setColor()` drives the RGB pins digitally (on/off). Full 0–255 PWM brightness mixing can be added using `analogWrite()` or ESP32 `ledcWrite()`.

---

## Repository Structure

```text
ESP32-IR-RGB-Controller/
├── code/
│   └── RGB_IR_Controller.ino
├── images/
│   └── wiring.png
├── .gitignore
├── LICENSE
└── README.md
```

---

## Future Improvements

- PWM brightness and custom color mixing
- Bluetooth / Wi-Fi control
- MQTT or Blynk integration

---

## Author

**Imam Syahputra Nasution**  
Electrical Engineering, Universitas Malikussaleh

## License

This project is licensed under the [MIT License](LICENSE).
