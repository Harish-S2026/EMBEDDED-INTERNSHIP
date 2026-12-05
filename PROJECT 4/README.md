# I2C-Based Temperature Monitoring and UART Data Transmission

## Project Description

This project demonstrates temperature monitoring using a BMP180 sensor connected to an Arduino Uno through the I2C communication protocol. The measured temperature is converted into Celsius and transmitted to a computer using UART communication.

## Components Used

- Arduino Uno
- BMP180 Temperature Sensor
- Connecting wires
- Wokwi Simulator

## Communication Protocols

**I2C:**
Used for communication between Arduino Uno and BMP180.

**UART:**
Used to transmit temperature readings from Arduino to the computer through the Serial Monitor.

## Sensor Configuration

| Parameter | Value |
|---|---|
| Sensor | BMP180 |
| I2C Address | 0x77 |
| ID Register | 0xD0 |
| Expected ID | 0x55 |
| SDA | A4 |
| SCL | A5 |
| UART Baud Rate | 9600 |

## Temperature Conversion

The BMP180 provides uncompensated temperature measurements.

The raw measurement is converted into Celsius using the factory calibration coefficients stored in the sensor.

The conversion follows the BMP180 datasheet compensation algorithm.

## Working Principle

1. Initialize I2C communication.
2. Read the BMP180 identification register.
3. Verify the sensor ID.
4. Read factory calibration coefficients.
5. Initiate temperature conversion.
6. Read raw temperature data.
7. Calculate temperature in Celsius.
8. Transmit temperature through UART every second.

## Error Handling

The firmware checks whether the sensor responds to I2C communication. It also verifies the sensor identification value and handles failed temperature readings.

## Simulation

Wokwi Simulator Link:

https://wokwi.com/projects/482589647888861185

## Result

Successfully implemented an I2C-based temperature monitoring system and transmitted live temperature readings to the computer using UART.

## Technologies Used

- Embedded C/C++
- Arduino Uno
- I2C
- UART
- BMP180 Sensor
- Wokwi
- GitHub
