#include <mbed.h>
#include "my_drivers/SHT20.hpp"
// main() runs in its own thread in the OS
int main()
{
    char data[2] = {0, 0};
    while (true) {
        ThisThread::sleep_for(2000ms);

        
        mbed::I2C i2c_handle(I2C_SDA, I2C_SCL);

        
        float temp = SHT::getTemperature_NoHold(i2c_handle, data);
        int whole = (int)temp;
        int fraction = (int)((temp - whole) * 100); // 4 decimal places
        printf("The temperature is %d.%02d%cC\n", whole, fraction, 0xB0);

        float rh = SHT::getRelativeHumidity_NoHold(i2c_handle, data);
        whole = (int)rh;
        fraction = (int)((rh - whole) * 100); // 4 decimal places
        printf("The relative humidity is %d.%02d%%\n\n", whole, fraction);
        

    }
}

