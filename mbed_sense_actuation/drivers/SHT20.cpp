#include "SHT20.hpp"
#include <mbed.h>


sht20::sht20(PinName sda, PinName scl, int speed) : i2c_handle(sda, scl)
{
        i2c_handle.frequency(speed);
}
