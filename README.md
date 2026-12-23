# Self-balancing robot — sensor prototype

This is the sensor-acquisition stage of a self-balancing robot project. The ESP32-S3 reads an MPU6050 and displays acceleration and temperature on an SSD1306 OLED. Serial output can also be plotted with Python.

![Prototype](photo_2025-10-30_13-09-41.jpg)

## Hardware and firmware

- ESP32-S3-DevKitC-1, Arduino framework (PlatformIO)
- MPU6050 and 128 × 64 SSD1306 display over I²C
- SDA: GPIO 8; SCL: GPIO 9; OLED address: `0x3C`
- Serial: 115200 baud

```sh
pio run
pio device monitor
```

For the plotting script, install `pyserial` and `matplotlib`, then run `python src/plot.py` with the serial monitor closed.

The current firmware demonstrates sensor readings, not a complete closed-loop balancing controller. Motor actuation and balance-control integration are not implemented in the published firmware.
