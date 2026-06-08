# Veloce EV Telemetry & Vehicle Control

Embedded firmware and Raspberry Pi tooling for the **Veloce** Formula Student electric vehicle team. Covers vehicle control (VCU), CAN bus telemetry, multi-sensor DAQ, and live race-day dashboards.

## What It Does

- **Vehicle Control Unit (VCU)**: Accelerator/brake plausibility checks, precharge sequence, and Ready-to-Drive logic.
- **CAN telemetry**: Reads BMS and motor controller CAN frames; streams pack voltage, cell stats, RPM, and temperatures over serial.
- **DAQ logging**: Multi-IMU and wheel-speed data acquisition with SD card and serial output.
- **Pi dashboard**: Live PySimpleGUI gauges for motor RPM, pack stats, and CSV race logging.

## Tech Stack

| Layer | Technologies |
|-------|-------------|
| Firmware | Arduino C/C++, ESP32, MCP_CAN (500 kbps) |
| Sensors | BNO055, ADXL345, MPU6500, AS5600, potentiometers |
| Host (Pi) | Python 3, PySerial, PySimpleGUI |
| Domain | Formula Student EV — VCU, BMS, motor telemetry |

## Project Structure

```
veloce-ev-telemetry/
├── vcu/                  # Vehicle Control Unit (safety logic)
├── vcu_2/                # VCU variant
├── esp_can/              # CAN hub → serial CSV telemetry
├── bms_can_clean/        # BMS CAN frame parser
├── bamocar_can_clean/    # Motor controller CAN parser
├── daq_with_sd_card/     # Full DAQ with IMU + SD logging
├── can_and_i2c/          # Combined CAN and I2C acquisition
├── elcon_charging_module/ # Charging module interface
├── pi_code_runs/         # Raspberry Pi dashboards and serial tools
│   ├── daq.py            # Live dashboard + CSV logging
│   ├── dash.py           # Alternate dashboard
│   └── serial_data_reciever.py
└── <sensor_name>/        # Individual sensor bring-up sketches
```

## Prerequisites

- Arduino IDE with ESP32 board support
- Libraries: `MCP_CAN`, `Adafruit BNO055`, sensor-specific I2C drivers
- Raspberry Pi with Python 3 (for dashboards)
- CAN transceiver wired to ESP32

## How to Run

### Firmware (per sketch)

1. Open the target `.ino` file in Arduino IDE (e.g. `vcu/vcu.ino`).
2. Select the correct ESP32 board and COM port.
3. Install required libraries (`MCP_CAN`, Adafruit sensor libs).
4. Upload to the target MCU.

| Sketch | Purpose |
|--------|---------|
| `vcu/vcu.ino` | Main vehicle safety and RTD logic |
| `esp_can/esp_can.ino` | CAN → serial telemetry hub |
| `daq_with_sd_card/daq_with_sd_card.ino` | IMU + wheel speed + SD logging |
| `bms_can_clean/bms_can_clean.ino` | BMS data over CAN |

### Raspberry Pi — serial monitor

```bash
pip install -r requirements.txt
python pi_code_runs/serial_data_reciever.py
```

Edit the serial port and baud rate (`115200`) in the script for your setup.

### Raspberry Pi — live dashboard

```bash
python pi_code_runs/daq.py
# or
python pi_code_runs/dash.py
```

Logs are written to `/home/veloce/logs` by default — change `log_directory` in the script if needed.

## CAN Telemetry Format

`esp_can.ino` streams CSV lines over serial at 115200 baud with fields such as motor RPM, pack HV, pack temperature, cell min/max, and fault flags. Connect the Pi USB serial port to the ESP32 running this sketch.

## License

Team / portfolio use.
