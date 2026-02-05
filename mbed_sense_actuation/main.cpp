#include <mbed.h>
#include "my_drivers/SHT20.hpp"
// main() runs in its own thread in the OS
int main()
{

    while (true) {
        ThisThread::sleep_for(2000ms);

        //
        mbed::I2C i2c_handle(I2C_SDA, I2C_SCL);

        char data[2] = {0, 0};
        SHT::read(i2c_handle, SHT::TRIG_T_MEAS_HOLD, data, 2);
        int LSB = static_cast<int>(data[1]);
        int MSB = static_cast<int>(data[0]);
        printf("Temperature: The MSB is %X, the LSB is %X.", MSB, LSB);

        SHT::read(i2c_handle, SHT::TRIG_RH_MEAS_HOLD, data, 2);
        LSB = static_cast<int>(data[1]);
        MSB = static_cast<int>(data[0]);
        printf("Relative Humidity: The MSB is %X, the LSB is %X \n", MSB, LSB);

    }
}

