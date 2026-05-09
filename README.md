# CodeCell Dashboard - Device Firmware

This repository contains the Arduino `.ino` firmware that runs on the **CodeCell C3** module. This code accompanies the **[CodeCell Dashboard](https://apps.apple.com/gb/app/codecell-dashboard/id6766112488)** iOS and iPadOS application.

## Overview

The `device.ino` sketch turns your CodeCell C3 module into a high-frequency Bluetooth Low Energy (BLE) sensor telemetry node. It polls the onboard BNO085 9-axis IMU at 100 Hz and continuously streams the sensor data (accelerometer, gyroscope, magnetometer, and Euler angles/orientation) to the connected iOS device.

## Features

- **100 Hz Sensor Polling:** Reads data from the accelerometer (m/s²), gyroscope (°/s), magnetometer (µT), and orientation (roll, pitch, yaw) reliably.
- **BLE Notification Streaming:** Automatically streams the 9-axis IMU payload in a packed binary struct format to optimize bandwidth and minimize latency.
- **Seamless Compatibility:** Exposes the necessary BLE Service and Characteristic UUIDs for effortless discovery and pairing with the companion iOS app.
- **Optimised BLE Intervals:** Requests fast 7.5 ms to 22.5 ms connection intervals to maintain low-latency telemetry.

## Hardware Requirements

- **CodeCell C3 Sensor Board:** Available from [Microbots.io](https://microbots.io/products/codecell?variant=49714638782797) or authorised distributors.
- Note: This code relies on the official `CodeCell` Arduino library to initialize and manage the onboard sensors.

## Setup & Flashing

1. Install the official **CodeCell** library and ensure the ESP32 board manager is configured in your Arduino IDE.
2. Select the appropriate ESP32-C3 board configuration in the IDE.
3. Compile and flash the `device.ino` sketch onto your CodeCell C3 hardware.
4. Launch the [CodeCell Dashboard app](https://apps.apple.com/gb/app/codecell-dashboard/id6766112488) on your iPhone or iPad. It will automatically scan, discover, and connect to the module.

## Data Payload Structure

The firmware packs the sensor data into a 52-byte C-struct and streams it via BLE notification to the app.

```cpp
#pragma pack(push, 1)
struct SensorPayload {
  uint32_t timestamp; // Elapsed time in milliseconds
  float acc[3];       // Accelerometer: X, Y, Z
  float gyro[3];      // Gyroscope: X, Y, Z
  float mag[3];       // Magnetometer: X, Y, Z
  float rpy[3];       // Orientation: Roll, Pitch, Yaw
};
#pragma pack(pop)
```

## Disclaimer

**NO WARRANTY WHATSOEVER - USE AT YOUR OWN RISK**

This software is provided "as is", without warranty of any kind, express or implied, including but not limited to the warranties of merchantability, fitness for a particular purpose, and non-infringement. In no event shall the authors or copyright holders be liable for any claim, damages, or other liability, whether in an action of contract, tort, or otherwise, arising from, out of, or in connection with the software or the use or other dealings in the software.

*Note: CodeCell Dashboard and this firmware are independent projects and are not sponsored by, affiliated with, or endorsed by Microbots or the CodeCell brand. The CodeCell C3 hardware is a product of Microbots.*
