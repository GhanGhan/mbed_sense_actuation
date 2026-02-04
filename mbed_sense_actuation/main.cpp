#include <mbed.h>
#include "my_drivers/SHT20.hpp"
// main() runs in its own thread in the OS
int main()
{
    // Test program - to be deleted at any time

    DigitalOut led(LED1);

    while (true) {
        printf("Test program for mbed_sense_actuation.\n");

        printf("Blink rate of 10Hz.\n");
        for(uint8_t i = 0; i < 10; i++){
            led = !led;
            ThisThread::sleep_for(100ms);
        }

        printf("Blink rate of 5Hz.\n");
        for(uint8_t i = 0; i < 5; i++){
            led = !led;
            ThisThread::sleep_for(200ms);
        }

        printf("Blink rate of 2Hz.\n\n");
        for(uint8_t i = 0; i < 2; i++){
            led = !led;
            ThisThread::sleep_for(500ms);
        }
        
        ThisThread::sleep_for(100ms);

        //
        mbed::I2C i2c_handle(I2C_SDA, I2C_SCL);

        char data[2] = {0, 0};
        char cmd = SHT::TRIG_T_MEAS_HOLD;
        SHT::read(i2c_handle, SHT::TRIG_T_MEAS_HOLD, data, 2);

    }
}

