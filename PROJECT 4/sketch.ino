#include <Wire.h>

// BMP180 Configuration
#define BMP180_ADDRESS 0x77
#define ID_REGISTER 0xD0
#define CONTROL_REGISTER 0xF4
#define DATA_REGISTER 0xF6

// Calibration coefficients
int16_t AC1, AC2, AC3;
int16_t BMP_B1, BMP_B2;
int16_t MB, MC, MD;

uint16_t AC4, AC5, AC6;

long B5;

// Read one byte from sensor register
bool readRegister(uint8_t reg, uint8_t &value)
{
  Wire.beginTransmission(BMP180_ADDRESS);
  Wire.write(reg);

  if (Wire.endTransmission() != 0)
    return false;

  if (Wire.requestFrom(BMP180_ADDRESS, (uint8_t)1) != 1)
    return false;

  value = Wire.read();

  return true;
}

// Read two bytes from sensor register
bool read16(uint8_t reg, uint16_t &value)
{
  Wire.beginTransmission(BMP180_ADDRESS);
  Wire.write(reg);

  if (Wire.endTransmission() != 0)
    return false;

  if (Wire.requestFrom(BMP180_ADDRESS, (uint8_t)2) != 2)
    return false;

  value = ((uint16_t)Wire.read() << 8);
  value |= Wire.read();

  return true;
}

// Read signed 16-bit value
bool readSigned16(uint8_t reg, int16_t &value)
{
  uint16_t raw;

  if (!read16(reg, raw))
    return false;

  value = (int16_t)raw;

  return true;
}

// Read factory calibration data
bool readCalibration()
{
  return
    readSigned16(0xAA, AC1) &&
    readSigned16(0xAC, AC2) &&
    readSigned16(0xAE, AC3) &&

    read16(0xB0, AC4) &&
    read16(0xB2, AC5) &&
    read16(0xB4, AC6) &&

    readSigned16(0xB6, BMP_B1) &&
    readSigned16(0xB8, BMP_B2) &&
    readSigned16(0xBA, MB) &&
    readSigned16(0xBC, MC) &&
    readSigned16(0xBE, MD);
}

// Read uncompensated temperature
bool readRawTemperature(uint16_t &UT)
{
  Wire.beginTransmission(BMP180_ADDRESS);

  Wire.write(CONTROL_REGISTER);
  Wire.write(0x2E);

  if (Wire.endTransmission() != 0)
    return false;

  // BMP180 temperature conversion time
  delay(5);

  return read16(DATA_REGISTER, UT);
}

// Convert raw temperature into Celsius
bool calculateTemperature(uint16_t UT, float &temperature)
{
  if (AC5 == 0 || MD == 0)
    return false;

  // Datasheet temperature compensation formula
  long X1 = (((long)UT - AC6) * AC5) >> 15;

  long denominator = X1 + MD;

  if (denominator == 0)
    return false;

  long X2 = ((long)MC * 2048L) / denominator;

  B5 = X1 + X2;

  long temperatureValue = (B5 + 8) >> 4;

  // Convert temperature from 0.1 degree units
  temperature = temperatureValue / 10.0;

  return true;
}

void setup()
{
  Serial.begin(9600);

  Wire.begin();

  Serial.println();
  Serial.println("================================");
  Serial.println(" BMP180 TEMPERATURE MONITORING");
  Serial.println("================================");

  Serial.println("Initializing I2C...");

  // Verify sensor ID
  uint8_t sensorID;

  if (!readRegister(ID_REGISTER, sensorID))
  {
    Serial.println("ERROR: Sensor not responding!");
    return;
  }

  Serial.print("I2C Address: 0x");
  Serial.println(BMP180_ADDRESS, HEX);

  Serial.print("Sensor ID: 0x");
  Serial.println(sensorID, HEX);

  // Expected BMP180 ID = 0x55
  if (sensorID != 0x55)
  {
    Serial.println("ERROR: Incorrect sensor ID!");
    return;
  }

  Serial.println("Sensor Verification: SUCCESS");

  // Read factory calibration coefficients
  if (!readCalibration())
  {
    Serial.println("ERROR: Calibration read failed!");
    return;
  }

  Serial.println("Calibration: SUCCESS");

  Serial.println("--------------------------------");
  Serial.println("Starting temperature monitoring");
  Serial.println("--------------------------------");
}

void loop()
{
  // Check whether sensor is responding
  uint8_t sensorID;

  if (!readRegister(ID_REGISTER, sensorID))
  {
    Serial.println("ERROR: Sensor disconnected!");
    delay(1000);
    return;
  }

  if (sensorID != 0x55)
  {
    Serial.println("ERROR: Invalid sensor ID!");
    delay(1000);
    return;
  }

  uint16_t rawTemperature;
  float temperature;

  // Read raw sensor measurement
  if (!readRawTemperature(rawTemperature))
  {
    Serial.println("ERROR: Temperature reading failed!");
    delay(1000);
    return;
  }

  // Convert raw data into Celsius
  if (!calculateTemperature(rawTemperature, temperature))
  {
    Serial.println("ERROR: Temperature conversion failed!");
    delay(1000);
    return;
  }

  // UART transmission
  Serial.print("Temperature: ");
  Serial.print(temperature, 1);
  Serial.println(" °C");

  delay(1000);
}