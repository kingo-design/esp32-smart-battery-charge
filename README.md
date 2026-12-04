# ESP32 Smart Battery Charger

A simple, beginner-friendly project: charge one **18650 Li-ion battery** with a **TP4056** module, and use an **ESP32** to measure the battery voltage and show it (with a percentage) on a **16x2 LCD**.

> First project. Built to learn how power flows through a small electronics circuit.

## Features

- Safe charging of one 18650 Li-ion cell (TP4056 module with protection)
- Battery voltage measured with a voltage divider (2 x 100 kOhm)
- Voltage and battery percentage shown on a 16x2 I2C LCD
- Short Arduino code with simple comments

## Components

| Part | Quantity |
|---|---|
| ESP32 DevKit (38 pins, USB-C) | 1 |
| TP4056 charger module with protection (IN+, IN-, B+, B-) | 1 |
| 18650 Li-ion battery + holder | 1 |
| LCD 16x2 with I2C module | 1 |
| Resistor 100 kOhm | 2 |
| Breadboard + jumper wires | 1 |
| USB cable + 5 V phone charger | 1 |

## Wiring

All the ESP32 pins are on the **same side** of the board. Join all `GND` together on the breadboard.

| From | Pin | To |
|---|---|---|
| ESP32 | V5 | 5 V rail |
| ESP32 | GND | GND rail |
| ESP32 | G34 | Middle point of the 2 resistors |
| ESP32 | G26 | LCD SDA |
| ESP32 | G27 | LCD SCL |
| LCD | VCC | 5 V rail |
| LCD | GND | GND rail |
| TP4056 | IN+ | 5 V rail |
| TP4056 | IN- | GND rail |
| TP4056 | B+ | Battery + |
| TP4056 | B- | Battery - |
| Resistor 1 | one end | TP4056 B+ |
| Resistor 1 / 2 | joined | ESP32 G34 |
| Resistor 2 | other end | GND rail |

Do not use the `OUT+` and `OUT-` pads of the TP4056.

## How it works

1. The phone charger powers the ESP32 by USB. The `V5` pin gives 5 V to the 5 V rail.
2. The TP4056 takes 5 V on `IN+` and charges the battery by itself (red LED = charging, blue or green LED = full).
3. The two equal resistors divide the battery voltage by 2, so a full battery (4.2 V) gives 2.1 V on pin `G34`. This is safe for the ESP32 (3.3 V maximum).
4. The code multiplies the reading by 2 and calculates the percentage (3.0 V = 0 %, 4.2 V = 100 %). The value is approximate.
5. The LCD shows the result every second.

## Software setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In Boards Manager, install **esp32 by Espressif Systems**.
3. In Library Manager, install **LiquidCrystal I2C** by Frank de Brabander.
4. Open `esp32-battery-monitor/esp32-battery-monitor.ino`.
5. Select the board **ESP32 Dev Module** and your port, then click Upload. If you see "Connecting......", hold the BOOT button.

### Troubleshooting

- **Blank LCD with light on:** turn the small screw behind the LCD, or change `0x27` to `0x3F` in the code.
- **Voltage not exact:** measure the battery with a multimeter and change `correction` in the code (for example 4.00 / 3.90 = 1.026).
- **`analogReadMilliVolts` not declared:** update the esp32 package in Boards Manager.
- The compile warning about the "avr" architecture for LiquidCrystal I2C is normal and can be ignored.

## Safety

- Never charge a Li-ion battery above 4.2 V.
- Check the battery polarity before connecting it, and connect it last.
- ESP32 pins accept 3.3 V at most, never 5 V.

## Project structure

```
esp32-smart-battery-charger/
├── esp32-battery-monitor/
│   └── esp32-battery-monitor.ino   # Arduino code
├── LICENSE
└── README.md
```

## Ideas to improve

- Add a temperature sensor to stop charging when the battery is too hot
- Add a relay or MOSFET to cut the charge automatically
- Measure the charging current
- Send the data over Wi-Fi

## License

MIT License. See [LICENSE](LICENSE).
