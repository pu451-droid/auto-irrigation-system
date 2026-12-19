# Auto Irrigation System 🌱

An Arduino-based automatic plant watering system. A soil moisture sensor
checks how dry the soil is, and a relay switches a small water pump on only
when the plant actually needs water.

## How it works

1. The **soil moisture sensor** gives an analog reading — high when the soil
   is dry, low when it is wet (for typical resistive sensors).
2. The sketch averages several readings to reduce noise.
3. **Hysteresis control:** the pump turns **on** above the dry threshold and
   **off** below a separate, lower wet threshold. Using two thresholds stops
   the pump from chattering on/off around a single value.
4. A **safety cut-off** stops the pump after 30 seconds of continuous
   running, in case the sensor fails or the water tank runs empty.
5. The on-board LED mirrors the pump state, and readings are printed to the
   Serial Monitor once per second.

## Components

| Component | Quantity | Notes |
|---|---|---|
| Arduino Uno (or compatible) | 1 | |
| Soil moisture sensor | 1 | Resistive or capacitive, analog output |
| Relay module (5V, 1-channel) | 1 | Isolates the pump from the Arduino |
| Mini DC water pump | 1 | Powered through the relay, not from the Arduino |
| Water container + tubing | 1 set | |
| Breadboard + jumper wires | 1 set | |

## Wiring

| From | To |
|---|---|
| Soil sensor VCC / GND | 5V / GND |
| Soil sensor analog out | A0 |
| Relay module IN | Digital pin 7 |
| Relay module VCC / GND | 5V / GND |
| Pump | Through relay COM/NO contacts, on its own supply |

> ⚠️ Never power the pump directly from an Arduino pin — always switch it
> through the relay and use a separate supply for the pump.

## Running it

1. Open `auto_irrigation.ino` in the Arduino IDE and upload it.
2. Open the Serial Monitor at **9600 baud**.
3. Note the reading in dry soil and in freshly watered soil, then set
   `DRY_THRESHOLD` and `WET_THRESHOLD` in the sketch to match your sensor.
4. Dry the soil out (or lift the sensor into air) — the pump should start;
   wet the soil and it should stop.

## Possible improvements

- Capacitive sensor for longer life (resistive probes corrode over time).
- Water only at certain times of day using an RTC module.
- LCD/OLED display showing moisture level and pump status.
- Multiple zones with one sensor and valve per plant.

## Author

**Puneet Singh** — ECE undergraduate, Shiv Nadar University.
