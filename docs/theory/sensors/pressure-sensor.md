---
id: pressure-sensor
title: Pressure sensors
sidebar_label: Pressure sensors
slug: /theory/sensors/pressure-sensor
---

# Pressure sensors

PROTOFLOW uses Würth WSEN-PDUS differential pressure sensors with a range of ±1 kPa, mounted on the Würth evaluation board (EV-board) 2513254510192. The sensors are read out over I²C through a custom multiplexer PCB, so that up to 64 sensors can be connected to a single Arduino. This page documents the sensor specifications, the multiplexer PCB, the wiring and the Arduino readout.

The specifications are taken from the Würth *User manual WSEN-PDUS* rev. 2.1 (October 2024), the *User manual EV-board PDUS 25132545xxx9x* rev. 2.1, and datasheet 2513130810102.

![Würth WSEN-PDUS EV-board with two horizontal barbed nozzles (image: Würth Elektronik).](/img/pdus.jpg)

## Specifications

| Parameter | Value |
|-----------|-------|
| Board / sensor part no. | EV-board 2513254510192 with sensor 2513130810102 (marking PDU101IA3N) |
| Nozzles | Horizontal, barbed (two ports) |
| Measurement type | Differential pressure between the two nozzles |
| Pressure range | −1 to 1 kPa (−1000 to 1000 Pa, ±10 mbar) |
| Differential overpressure / burst | 10 kPa max |
| Common-mode pressure | 2.5 MPa max |
| Supply voltage $V_\text{DD}$ | 3.0 V min / 3.3 V typ / 3.6 V max |
| Current consumption | 4 mA typ, 6.5 mA max |
| Absolute maximum ratings | VDD −0.3 to 6.5 V, SDA/SCL −0.3 to 5.5 V |
| Interfaces | I²C (digital, 15-bit) and analog voltage (11-bit DAC) |
| I²C address | `0x78` (7-bit, fixed), 100–400 kHz |
| I²C pull-ups | **None on sensor or EV-board**, must be provided by the host or multiplexer |
| Accuracy (25 °C) | ±0.5 % FSS typ, ±1 % FSS max (±10 Pa typ / ±20 Pa max) |
| Total accuracy (0–70 °C) | ±0.75 % FSS typ, ±1.25 % FSS max (±15 Pa / ±25 Pa) |
| Non-linearity / repeatability | ±0.1 % FSS typ / ±0.05 % FSS |
| Long-term drift | ±0.1 % FSS per year |
| Digital resolution | 7.63 × 10⁻⁵ kPa/digit ≈ 0.076 Pa/digit |
| Response time | 2.2 ms (new data at ≈ 455 Hz) |
| Operating temperature | −25 to 85 °C, compensated 0–70 °C |
| Temperature output | 15-bit, 4.272 × 10⁻³ °C/digit, range 0–70 °C |
| ESD (HBM) | 2 kV |

### Transfer functions

**Digital pressure.** The 15-bit raw value $P_\text{raw}$ is formed by bytes 1 and 2 of the I²C response:

$$
p\,[\text{kPa}] = (P_\text{raw} - 3277)\times 7.63\cdot10^{-5} - 1 ,
$$

so that $P_\text{raw} = 3277$ corresponds to −1 kPa, 16384 to 0 kPa and 29491 to +1 kPa.

**Digital temperature.** The 15-bit raw value $T_\text{raw}$ is formed by bytes 3 and 4:

$$
T\,[^\circ\text{C}] = (T_\text{raw} - 8192)\times 4.272\cdot10^{-3} ,
$$

so that $T_\text{raw} = 8192$ corresponds to 0 °C and 24576 to 70 °C.

**Analog output.** The output voltage is ratiometric to $V_\text{DD}$. At $V_\text{DD} = 3.3$ V:

$$
p\,[\text{kPa}] = (V_\text{OUT} - 0.30\,\text{V})\times 0.757 - 1 ,
$$

so that 0.30 V corresponds to −1 kPa, 1.65 V to 0 kPa and 2.97 V to +1 kPa.

## EV-board pin header

The EV-board has a 6-pin header.

| Pin | Signal | Connect to |
|:---:|--------|------------|
| 1 | GND | GND of the multiplexer channel or Arduino |
| 2 | SCL | SC*n* of the multiplexer channel |
| 3 | SDA | SD*n* of the multiplexer channel |
| 4 | N.C. | Not connected |
| 5 | VOUT | Analog output, enabled by the 0 Ω bridge SJ1. Leave open when using I²C, or connect to an ADC input |
| 6 | VDD | 3.3 V (**not** 5 V) |

## Multiplexer PCB

All sensors share the fixed I²C address `0x78`, so they cannot be connected to the same bus directly. A custom multiplexer PCB ("Multiplexer PCB with RJ45 link", v1) solves this by switching one sensor at a time onto the bus.

![Two multiplexer boards (8 screw-terminal channels each, two RJ45 jacks), two sensor adapter boards and a Würth EV-board.](/img/mux_image.jpg)

Each board carries one TI TCA9548A 8-channel I²C switch. Every channel (CN1 to CN8) is a 4-pin 3.5 mm screw terminal with its own 2.2 kΩ SDA/SCL pull-ups (R1 to R16). The two RJ45 jacks carry the same bus, so several boards can be chained with standard network cables.

### RJ45 pinout

| Pin | Signal | Description |
|:---:|--------|-------------|
| 1 | GND | Common ground |
| 2 | VCC | Logic supply of the TCA9548A (from the Arduino) |
| 3 | SDA | I²C data (upstream bus) |
| 4 | SCL | I²C clock (upstream bus) |
| 5 | V<sub>EXT</sub> | Extra supply line with a different voltage than VCC, selectable as sensor supply |
| 6 | RESET | TCA9548A reset (active low, 10 kΩ pull-up R17) |
| 7, 8 | – | Not used |

### Jumper settings

| Jumper | Function |
|--------|----------|
| Sensor supply (H1) | Selects what is fed to the sensor channels: **VCC** (RJ45 pin 2) or **V<sub>EXT</sub>** (RJ45 pin 5). Make sure the selected voltage is 3.3 V for the WSEN-PDUS. |
| 4.7 kΩ SDA / SCL (R18, R19) | Pull-ups of the upstream I²C bus. **Close these on one board only**, namely the master board connected to the Arduino. The pull-ups of all chained boards are in parallel, so closing them on every board lowers the total resistance too much. |
| A0, A1, A2 (H2 to H4) | Address select, each set to high or low. The 2³ = 8 combinations give addresses `0x70` to `0x77`, so up to 8 boards (8 × 8 = 64 sensors) can share one bus. Every board must have a unique setting. |

| A2 | A1 | A0 | Address | Used in sketch |
|:--:|:--:|:--:|:-------:|----------------|
| 0 | 0 | 0 | `0x70` | Mux 1 |
| 0 | 0 | 1 | `0x71` | Mux 2 |
| 0 | 1 | 0 | `0x72` | – |
| … | … | … | … | |
| 1 | 1 | 1 | `0x77` | – |

To add a board, give it a free address and add that address to `muxAddresses[]` in the sketch.

## Wiring

![Wiring diagram from the Arduino through the multiplexer PCB to a WSEN-PDUS EV-board.](/img/pdus-wiring.svg)

:::warning Differential pressure
The sensor measures the differential pressure between its two nozzles, not absolute pressure. Leave one nozzle open to the room to read gauge pressure, or connect both to a Pitot-static tube to read dynamic pressure.
:::

:::danger 3.3 V part
Power VDD from 3.3 V only. Pull the SDA/SCL lines on the sensor side up to 3.3 V, not 5 V.
:::

- All sensors share the fixed address `0x78`. That is why the multiplexer is needed: only one channel may be open at a time. The sketch closes all channels on *both* multiplexers before opening the next one.
- The sensor and the EV-board have **no I²C pull-ups**. Each multiplexer channel has its own 2.2 kΩ pull-ups to V<sub>S</sub>. The 4.7 kΩ upstream pull-ups are closed on the master board only. The TCA9548A also translates levels, so a 5 V Arduino can sit on the upstream side with 5 V pull-ups.
- The Arduino connects to the master board through the RJ45 jack (pin numbers in brackets in the diagram). V<sub>S</sub> is the sensor supply selected with jumper H1 (VCC or RJ45 pin 5). Multiplexer addresses are `0x70` with A2 to A0 = 000 and `0x71` with A0 = 1. The RESET line (Arduino D12) is pulsed low at start-up.
- Airspeed from a Pitot tube follows from $v = \sqrt{2\,\Delta p/\rho}$. With $\rho \approx 1.2$ kg/m³, the 1 kPa range covers airspeeds up to about 40 m/s, and the ±10 Pa accuracy limits low-speed readings (10 Pa corresponds to about 4 m/s).
- As an analog alternative, VOUT is ratiometric to $V_\text{DD}$, from 0.30 to 2.97 V. The manual gives 0.5 V instead of 0.30 V for $p_\text{min}$ in one table. The value of 0.30 V matches the specified span. Recommended decoupling is 220 nF on VDD and 15 nF between VOUT and GND.

## Arduino readout

The sketch scans both multiplexers at start-up, reports which channels have a sensor, and then reads all channels once per second. Each sensor is read by requesting 4 bytes from address `0x78`: pressure MSB, pressure LSB, temperature MSB and temperature LSB, which form two 15-bit values.

[Download the sketch (mux_diff_pres_en.ino)](/code/mux_diff_pres_en.ino)

```cpp title="mux_diff_pres_en.ino"
#include <Wire.h>

// --- Hardware definitions ---
const uint8_t RESET_PIN = 12;                    // Mux reset line (active low)
const uint8_t muxAddresses[] = {0x70, 0x71};     // I2C addresses of the multiplexers
const uint8_t numMuxes = sizeof(muxAddresses) / sizeof(muxAddresses[0]);
const uint8_t SENSOR_ADDR = 0x78;                // Fixed I2C address of every WSEN-PDUS sensor

// --- Sensor conversion: WSEN-PDUS 2513130810102 (+/-1 kPa, 3.3 V) ---
// Source: Wurth WSEN-PDUS user manual rev. 2.1, sections 6.1-6.4
const float    P_MIN    = -1.0;      // kPa, pressure at OUTP_MIN
const float    SENP     = 7.63e-5;   // kPa per digit (2 kPa / 26214 digits)
const uint16_t OUTP_MIN = 3277;      // raw digits at P_MIN
const float    SENT     = 4.272e-3;  // degC per digit
const uint16_t OUTT_MIN = 8192;      // raw digits at 0 degC

// Isolates the bus completely before opening a channel
void tcaSelect(uint8_t muxAddr, uint8_t channel) {
  // 1. First close all channels on ALL multiplexers on the bus
  for (uint8_t i = 0; i < numMuxes; i++) {
    Wire.beginTransmission(muxAddresses[i]);
    Wire.write(0);  // Writing 0 opens all internal switches (all channels off)
    Wire.endTransmission();
  }

  // 2. Only then open the requested channel on the target multiplexer
  //    (a channel > 7 leaves everything closed)
  if (channel <= 7) {
    Wire.beginTransmission(muxAddr);
    Wire.write(1 << channel);
    Wire.endTransmission();
  }
}

void setup() {
  Serial.begin(115200);
  while (!Serial);

  // Hardware reset of the multiplexers
  pinMode(RESET_PIN, OUTPUT);
  digitalWrite(RESET_PIN, LOW);
  delay(10);
  digitalWrite(RESET_PIN, HIGH);
  delay(50);

  Wire.begin();

  // Start-up scan
  Serial.println("=========================================");
  Serial.println("             System start-up             ");
  Serial.println("=========================================");

  for (uint8_t m = 0; m < numMuxes; m++) {
    uint8_t currentMux = muxAddresses[m];

    Wire.beginTransmission(currentMux);
    if (Wire.endTransmission() == 0) {
      Serial.print("SUCCESS: Hub PCB found at address 0x");
      Serial.println(currentMux, HEX);

      bool sensorFoundOnMux = false;
      for (uint8_t ch = 0; ch < 8; ch++) {
        tcaSelect(currentMux, ch);

        Wire.beginTransmission(SENSOR_ADDR);
        if (Wire.endTransmission() == 0) {
          Serial.print("  -> Sensor active on channel ");
          Serial.println(ch);
          sensorFoundOnMux = true;
        }
      }

      if (!sensorFoundOnMux) {
        Serial.println("  -> No sensors connected to this hub.");
      }

    } else {
      Serial.print("ERROR: Hub PCB NOT found at address 0x");
      Serial.println(currentMux, HEX);
    }
    Serial.println("-----------------------------------------");
  }

  // Close all channels again after the scan
  tcaSelect(0x00, 255);

  Serial.println("Start-up scan complete. Starting readout...\n");
  delay(2000);
}

void loop() {
  for (uint8_t m = 0; m < numMuxes; m++) {
    uint8_t currentMux = muxAddresses[m];

    // Check whether this mux is online
    Wire.beginTransmission(currentMux);
    bool muxOnline = (Wire.endTransmission() == 0);

    for (uint8_t ch = 0; ch < 8; ch++) {
      float pressure_kPa = NAN;
      float temp_C = NAN;

      if (muxOnline) {
        tcaSelect(currentMux, ch);

        // Check whether a sensor answers on this channel
        Wire.beginTransmission(SENSOR_ADDR);
        if (Wire.endTransmission() == 0) {

          // Read 4 bytes: pressure MSB, pressure LSB, temperature MSB, temperature LSB
          Wire.requestFrom(SENSOR_ADDR, (uint8_t)4);
          if (Wire.available() == 4) {
            uint8_t p_msb = Wire.read();
            uint8_t p_lsb = Wire.read();
            uint8_t t_msb = Wire.read();
            uint8_t t_lsb = Wire.read();

            // Both values are 15-bit
            uint16_t rawPressure = ((p_msb & 0x7F) << 8) | p_lsb;
            uint16_t rawTemp     = ((t_msb & 0x7F) << 8) | t_lsb;

            // Convert raw digits to physical units
            pressure_kPa = ((float)rawPressure - OUTP_MIN) * SENP + P_MIN;
            temp_C       = ((float)rawTemp     - OUTT_MIN) * SENT;
          }
        }
      }

      Serial.print("Mux 0x");
      Serial.print(currentMux, HEX);
      Serial.print(" - Channel ");
      Serial.print(ch);
      Serial.print(" | Pressure: ");

      if (isnan(pressure_kPa)) {
        Serial.print("NAN\t Pa");
      } else {
        Serial.print(pressure_kPa * 1000.0, 1);  // print in Pa
        Serial.print("\t Pa");
      }

      Serial.print(" | Temp: ");

      if (isnan(temp_C)) {
        Serial.println("NAN\t C");
      } else {
        Serial.print(temp_C, 1);
        Serial.println("\t C");
      }
    }
  }

  // Optional: close the last open channel after the loop
  tcaSelect(0x00, 255);

  Serial.println("=========================================");
  delay(1000);
}
```
