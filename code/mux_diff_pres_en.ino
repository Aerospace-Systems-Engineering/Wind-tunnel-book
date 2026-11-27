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
