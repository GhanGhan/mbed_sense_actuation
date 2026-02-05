#include <cstdint>
#include <cstdio>
#include <mbed.h>
#include "SHT20.hpp"

namespace SHT{

    int write(mbed::I2C &i2c, const char* data, int length)
    {
        int status = i2c.write(SHT20_ADDRESS_8B, data, length);
        if(status)
            printf("Write Error\n");
        return status;
    }

    int read(mbed::I2C &i2c, char command, char* data, int length)
    {
        int writeStatus = write(i2c, &command, 1);
        if(writeStatus)
            return false;

        int readStatus = i2c.read(SHT20_ADDRESS_8B, data, length);

        if(readStatus)
            printf("Read Error\n");

        return readStatus;
    }

    int readTemperature_NoHold(mbed::I2C &i2c, char* data)
    {
        int status = SHT::read(i2c, SHT::TRIG_T_MEAS_HOLD, data, 2);

        return status;
    }

    float readHumidity_NoHold(mbed::I2C &i2c, char* data)
    {
        int status = SHT::read(i2c, SHT::TRIG_RH_MEAS_HOLD, data, 2);

        return status;
    }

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