# Data Acquisition System

A C-based data acquisition system designed for ARM microcontrollers. It interfaces with multiple communication protocols to collect and display sensor data in real time.

## Features
- SPI communication for sensor/peripheral interfacing
- I2C communication for connected devices
- UART communication for serial data transfer
- LCD display output for real-time data visualization

## Files
| File | Description |
|------|-------------|
| `main.c` | Main program logic and system initialization |
| `spi1_driver.c` | SPI communication driver |
| `i2c_driver.c` | I2C communication driver |
| `uart.c` | UART communication driver |
| `lcd_driver.c` | LCD display driver |

## How It Works
The system initializes each peripheral driver, acquires data through the configured communication interfaces (SPI/I2C/UART), and displays the results on an LCD screen.

## Requirements
- ARM-based microcontroller
- Appropriate toolchain/compiler for ARM (e.g., Keil, GCC ARM)

## Author
devisritetakayala
