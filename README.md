# Autonomous Smart Garden System

An Arduino UNO-based smart gardening project that monitors soil moisture and ambient light, displays live readings on a 16×2 I2C LCD, and controls a water pump through a relay module.

> **Project context:** Introduction to Engineering Project, Semester 1.

## Overview

The system is designed to reduce the need for manual plant watering. It reads the soil moisture sensor and LDR periodically, displays the readings, and uses a relay-controlled pump for irrigation. The project was built around an Arduino UNO.

## Features

- Soil-moisture sensing through an analog input.
- Light-intensity sensing using an LDR.
- 16×2 I2C LCD output for sensor readings and pump status.
- Relay-based water-pump control.
- Serial Monitor output for debugging and observation.
- Repeated sensor sampling at approximately two-second intervals.

## Hardware Components

- Arduino UNO
- Soil moisture sensor
- LDR (light-dependent resistor) module or LDR circuit
- Relay module
- DC water pump and suitable power supply
- 16×2 LCD with I2C interface
- Jumper wires and breadboard / suitable connections

Use a power supply appropriate for the pump and relay module. Do not power a pump directly from an Arduino I/O pin.

## Pin Connections

The following pins are defined in the uploaded Arduino sketch:

| Module / Signal | Arduino UNO pin |
|---|---|
| Soil moisture sensor analog output | A1 |
| LDR analog output | A2 |
| Relay module input | D3 |
| I2C LCD SDA | A4 |
| I2C LCD SCL | A5 |

Connect module power and ground according to the module specifications. The LCD is initialized in the sketch with I2C address `0x27` and a 16×2 display configuration.

## Software and Libraries

- Arduino IDE
- `Wire` library
- `LiquidCrystal_I2C` library

## How It Works

1. The Arduino initializes serial communication, the relay output, and the LCD.
2. It reads the soil-moisture sensor on A1 and the LDR on A2.
3. The sketch maps the raw analog readings to percentage-style display values.
4. It updates the LCD with soil moisture, light intensity, and a pump indicator.
5. It prints the sensor readings and pump status to the Serial Monitor.
6. The loop repeats after a two-second delay.

The project was tested with the pump activating when the soil was dry, as reported for the physical setup.

## Running the Project

1. Open `Code/complete1.ino` in the Arduino IDE.
2. Install the `LiquidCrystal_I2C` library if it is not already available.
3. Connect the Arduino UNO and select the correct board and serial port.
4. Check the sensor, LCD, and relay wiring against the pin table above.
5. Upload the sketch.
6. Open the Serial Monitor at **9600 baud** to observe readings.

## Calibration and Implementation Notes

- The soil-moisture percentage is a mapped sensor value, not a laboratory-calibrated measurement. Calibrate the dry and wet readings for the particular sensor and soil.
- The sketch uses a threshold of `30` in its pump-control condition. Confirm the threshold and relay polarity with the actual hardware before unattended use.
- Relay modules are often active-low. The uploaded sketch drives D3 LOW when its `pumpStatus` condition is true. The LCD and Serial Monitor labels are generated separately, so verify that the displayed status agrees with the physical pump state on the assembled circuit.
- The LCD I2C address may differ on another module; this sketch uses `0x27`.

## Repository Structure

```text
Autonomous-Smart-Garden-System/
├── Code/
│   └── complete1.ino
├── Images/
│   └── (add project and hardware photographs here)
├── README.md
├── .gitignore
└── LICENSE
```

## Project Images

Add clear photographs of the assembled hardware, sensor connections, LCD output, and pump setup to the `Images/` folder. They can then be embedded here in the README.

## Scope and Future Improvements

Possible extensions include:
- Sensor calibration and adjustable moisture thresholds.
- Water-level sensing to detect an empty reservoir.
- Temperature and humidity monitoring.
- Scheduled watering using a real-time clock.
- Data logging and remote monitoring.

These are potential improvements, not features claimed as implemented in the current uploaded sketch.

## License

This project is shared under the MIT License. See [`LICENSE`](LICENSE).
