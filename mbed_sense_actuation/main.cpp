#include "mbed.h"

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


    }
}

