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
}