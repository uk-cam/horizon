# Artificial Horizon for RP2040

Displays aircraft attitude (pitch and roll) using an IMU sensor.

## Hardware Requirements

- RP2040 board (Raspberry Pi Pico, etc.)
- IMU sensor (MPU6050, LSM6DS3, or similar)
- Display (SSD1306 OLED, ST7789 TFT, or similar)

## Build

```bash
export PICO_SDK_PATH=/path/to/pico-sdk
mkdir build && cd build
cmake ..
make
```

Flash `horizon.uf2` to your RP2040.

## TODO

1. Implement IMU driver for your specific sensor
2. Implement display driver for your screen
3. Calibrate sensor and tune filter parameters
4. Add horizon graphics rendering
