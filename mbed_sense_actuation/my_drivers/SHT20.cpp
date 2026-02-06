#include <cstdint>
#include <cstdio>
#include <mbed.h>
#include "SHT20.hpp"

namespace SHT{

    /**
     * @brief Writes data to the SHT20 sensor over I2C
     * 
     * @param i2c Reference to the I2C interface
     * @param data Pointer to the data to be written and/or command to be sent
     * @param num_bytes Length of the data to be written and/or command in bytes
     * 
     * @return Status of the write operation (0 for success, non-zero for error)
     */
    int write(mbed::I2C &i2c, const char* data, int num_bytes)
    {
        int status = i2c.write(SHT20_ADDRESS_8B, data, num_bytes);
        if(status)
            printf("Write Error\n");
        return status;
    }

    /**
     * @brief Reads data from SHT20 sensor over I2C after sending a command
     * 
     * @param i2c Reference to the I2C interface
     * @param command The command to be sent to the sensor
     * @param data Pointer to the buffer where data will be read into
     * @param num_bytes Number of bytes to be read from the sensor
     * 
     * @return Status of the read operation (0 for success, non-zero for error)
     */
    int read(mbed::I2C &i2c, char command, char* data, int num_bytes)
    {
        int writeStatus = write(i2c, &command, 1);
        if(writeStatus)
            return false;

        int readStatus = i2c.read(SHT20_ADDRESS_8B, data, num_bytes);

        if(readStatus)
            printf("Read Error\n");

        return readStatus;
    }

    /**
     * @brief Reads temperature data from the SHT20 sensor in No Hold Master Mode
     * 
     * @param i2c Reference to the I2C interface
     * @param data Pointer to the buffer where the raw temperature data will be read into
     * 
     * @return Status of the read operation (0 for success, non-zero for error)
     */
    int readTemperature_NoHold(mbed::I2C &i2c, char* data)
    {
        int status = SHT::read(i2c, SHT::TRIG_T_MEAS_HOLD, data, 2);

        return status;
    }

    /**
     * @brief Reads humidity data from the SHT20 sensor in No Hold Master Mode
     * 
     * @param i2c Reference to the I2C interface
     * @param data Pointer to the buffer where the raw humidity data will be read into
     * 
     * @return Status of the read operation (0 for success, non-zero for error)
     */
    float readHumidity_NoHold(mbed::I2C &i2c, char* data)
    {
        int status = SHT::read(i2c, SHT::TRIG_RH_MEAS_HOLD, data, 2);

        return status;
    }

    /**
     * @brief Converts raw temperature data read from the SHT20 sensor to degrees Celsius
     * 
     * @param i2c Reference to the I2C interface
     * @param data Pointer to the buffer where the raw temperature data is stored
     * 
     * @return Calculated temperature in degrees Celsius
     */
    float getTemperature_NoHold(mbed::I2C &i2c, char* data)
    {
        readTemperature_NoHold(i2c, data);
        uint16_t LSB = static_cast<int>(data[1]);
        uint16_t MSB = static_cast<int>(data[0]);

        uint16_t temp = (MSB << 8) | LSB;


        temp &= PRE_CALC_CLEAR;

        float T = T_OFFSET + T_MULTIPLIER*(temp/VALUE_NORMALIZER);

        return T;
    }

    /**
     * @brief Converts raw humidity data read from the SHT20 sensor to relative humidity percentage
     * 
     * @param i2c Reference to the I2C interface
     * @param data Pointer to the buffer where the raw humidity data is stored
     * 
     * @return Calculated relative humidity percentage
     */
    float getRelativeHumidity_NoHold(mbed::I2C &i2c, char* data)
    {
        readHumidity_NoHold(i2c, data);
        uint16_t LSB = static_cast<int>(data[1]);
        uint16_t MSB = static_cast<int>(data[0]);

        uint16_t rh = (MSB << 8) | LSB;


        rh &= PRE_CALC_CLEAR;

        float RHF = RH_OFFSET + RH_MULTIPLIER*(rh/VALUE_NORMALIZER);

        return RHF;
    }
}