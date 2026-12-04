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
| TP4056 charger module with protection (with USB port, pads OUT+, OUT-, B+, B-) | 1 |
| 18650 Li-ion battery + holder | 1 |
| LCD 16x2 with I2C module | 1 |
| Resistor 100 kOhm | 2 |
| Breadboard + jumper wires | 1 |
| USB charger 5 V + USB cables | 1 |

## Wiring

- The **5 V USB charger** is plugged into the **USB port of the TP4056**.
- The **ESP32** is powered by its own USB-C cable.
- All the ESP32 pins used are on the **same side** of the board.

| From | Pin | To |
|---|---|---|
| TP4056 | USB port | 5 V USB charger |
| TP4056 | B+ | Battery + |
| TP4056 | B- | Battery - |
| TP4056 | OUT+ | Resistor 1 (top end) |
| TP4056 | OUT- | Resistor 2 (bottom end) and GND rail |
| Resistors 1 and 2 | joined middle point | ESP32 G34 |
| ESP32 | GND | GND rail |
| ESP32 | V5 | LCD VCC |
| ESP32 | GND | LCD GND |
| ESP32 | G26 | LCD SDA |
| ESP32 | G27 | LCD SCL |

**Important:** join all the grounds together (ESP32 GND, TP4056 OUT-, LCD GND). Without a common GND, the voltage reading is wrong.

## How it works

1. The 5 V USB charger plugs into the TP4056, which charges the battery by itself (red LED = charging, blue or green LED = full).
2. The TP4056 pads `OUT+` and `OUT-` give the battery voltage. The two equal resistors divide it by 2, so a full battery (4.2 V) gives 2.1 V on pin `G34`. This is safe for the ESP32 (3.3 V maximum).
3. The code multiplies the reading by 2 and calculates the percentage (3.0 V = 0 %, 4.2 V = 100 %). The value is approximate.
4. The ESP32 shows the result on the LCD every second.

## Software setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In Boards Manager, install **esp32 by Espressif Systems**.
3. In Library Manager, install **LiquidCrystal I2C** by Frank de Brabander.
4. Open `esp32-battery-monitor.ino` (the Arduino IDE will ask to put it in a folder: click OK).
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
├── esp32-battery-monitor.ino   # Arduino code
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
