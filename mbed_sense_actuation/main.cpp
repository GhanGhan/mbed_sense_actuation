#include <mbed.h>
#include "my_drivers/SHT20.hpp"
// main() runs in its own thread in the OS

void fpSplit(float value, int * whole, int * fraction);
void dumpI2CState(I2C_TypeDef* i2c_reg);

int main()
{
    char data[2] = {0, 0};
    float temp, temp2, rh, rh2;
    int whole, fraction;
    printf("Start\n");
    ThisThread::sleep_for(1000ms);
    mbed::I2C i2c_handle(I2C_SDA, I2C_SCL);

    
    while (true) {
        printf("----------HOLD MASTER MODE----------\n");
        temp = SHT::getTemperature_Hold(i2c_handle, data);
        fpSplit(temp, &whole, &fraction);
        printf("The temperature is %d.%02d%cC\n", whole, fraction, 0xB0);

        rh = SHT::getRelativeHumidity_Hold(i2c_handle, data);
        fpSplit(rh, &whole, &fraction);
        printf("The relative humidity is %d.%02d%%\n", whole, fraction);
        
        
        printf("----------NO HOLD MASTER MODE----------\n");
        temp2 = SHT::getTemperature_NoHold(i2c_handle, data);
        fpSplit(temp2, &whole, &fraction);
        printf("The temperature is %d.%02d%cC\n", whole, fraction, 0xB0);

        
        rh2 = SHT::getRelativeHumidity_NoHold(i2c_handle, data);
        fpSplit(rh, &whole, &fraction);
        printf("The relative humidity is %d.%02d%%\n", whole, fraction);
        
        

        //Change Resolution
        char settings;
        SHT::readUserSettings(i2c_handle, &settings);
        printf("The current user settings: %X \n", static_cast<uint8_t>(settings));
        SHT::writeResolution(i2c_handle, 3);
        SHT::readUserSettings(i2c_handle, &settings);
        printf("The current user settings: %X \n", static_cast<uint8_t>(settings));
        //SHT::softReset(i2c_handle);

        //Battery at end of life
        bool life = SHT::batterLevel(i2c_handle);
        if(life)
            printf("Battery is below 2.5V\n");
        else
            printf("Battery is above 2.5V\n");

        SHT::enableOnChipHeater(i2c_handle);

        SHT::readUserSettings(i2c_handle, &settings);
        printf("The current user settings: %X \n", static_cast<uint8_t>(settings));
        
         
        
        ThisThread::sleep_for(2000ms);
    }
}

void fpSplit(float value, int * whole, int * fraction)
{
    *whole = (int)value;
    *fraction = (int)((value - *whole) * 100);
}

void dumpI2CState(I2C_TypeDef* i2c_reg) {
    printf("\n=== I2C STATE DUMP ===\n");
    printf("Address: 0x%08X\n", (uint32_t)i2c_reg);
    printf("CR1: 0x%04X | CR2: 0x%04X\n", i2c_reg->CR1, i2c_reg->CR2);
    printf("SR1: 0x%04X | SR2: 0x%04X\n", i2c_reg->SR1, i2c_reg->SR2);
    
    // Check for common "Locked" indicators
    if (i2c_reg->SR2 & (1 << 1)) printf(">> BUSY: Bus is currently occupied.\n");
    if (i2c_reg->SR1 & (1 << 10)) printf(">> AF: Acknowledge Failure (NACK detected)!\n");
    if (i2c_reg->SR1 & (1 << 0))  printf(">> SB: Start bit generated.\n");
    if (i2c_reg->SR1 & (1 << 1))  printf(">> ADDR: Address sent/matched.\n");
    if (i2c_reg->SR1 & (1 << 9))  printf(">> OVR: Overrun/Underrun error.\n");
    if (i2c_reg->SR1 & (1 << 8))  printf(">> BERR: Bus error (misplaced Start/Stop).\n");
    printf("======================\n\n");
}