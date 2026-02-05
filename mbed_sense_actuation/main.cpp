#include <mbed.h>
#include "my_drivers/SHT20.hpp"
// main() runs in its own thread in the OS

void fpSplit(float value, int * whole, int * fraction);

int main()
{
    char data[2] = {0, 0};
    while (true) {
        
        mbed::I2C i2c_handle(I2C_SDA, I2C_SCL);

        float temp = SHT::getTemperature_NoHold(i2c_handle, data);
        int whole;
        int fraction;
        fpSplit(temp, &whole, &fraction);
        printf("The temperature is %d.%02d%cC\n", whole, fraction, 0xB0);

        float rh = SHT::getRelativeHumidity_NoHold(i2c_handle, data);
        fpSplit(rh, &whole, &fraction);
        printf("The relative humidity is %d.%02d%%\n\n", whole, fraction);
        
        ThisThread::sleep_for(2000ms);
    }
}

void fpSplit(float value, int * whole, int * fraction)
{
    *whole = (int)value;
    *fraction = (int)((value - *whole) * 100);
}

