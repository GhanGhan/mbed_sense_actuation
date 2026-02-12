#ifndef SHT20_H_
#define SHT20_H_

#include <mbed.h>
#include <I2C.h>

namespace SHT{
// SHT20 address
static constexpr int SHT20_ADDRESS_7B        = 0x40; //0b1000000;
static constexpr int SHT20_ADDRESS_8B        = 0x40 << 1;

// Data Processing Contants
static constexpr int RH_OFFSET = -6;
static constexpr int RH_MULTIPLIER = 125;

static constexpr float T_OFFSET = -46.85;
static constexpr float T_MULTIPLIER = 175.72;
    
static constexpr float VALUE_NORMALIZER = 65536.0f;       // For division by 2^16

// BitMask
static constexpr int PRE_CALC_CLEAR = 0xFFFC;        // Last two bits of LSB must be set to '0' before
                                                        // calculating physical values
    
// OPCODES
static constexpr int TRIG_T_MEAS_HOLD       = 0xE3; //0b11100011;
static constexpr int TRIG_RH_MEAS_HOLD      = 0xE5; //0b11100101;
static constexpr int TRIG_T_MEAS_NO_HOLD    = 0xF3; //0b11110011;
static constexpr int TRIG_RH_MEAS_NO_HOLD   = 0xF5; //0b11110101;
static constexpr int WRITE_USER_REG         = 0xE6; //0b11100110;
static constexpr int READ_USER_REG          = 0xE7; //0b11100111;
static constexpr int SOFT_RESET             = 0xFE; //0b11111110;

// USER SETTING MASKS
static constexpr int CHANGE_RESOLUTION_MASK = 0X81;
static constexpr int BATTERY_LEVEL_MASK = 0X40;
   

enum Resolution_Pairs {MODE0, MODE1, MODE2, MODE3};
    

bool writeUserRegister();

int sensorRead();
int sensorPoll();
    

    
float readTemperature_NoHold();
float reatHumidity_NoHold();
float readTemperature_Hold();
float readHumidity_Hold();
void writeResolution(mbed::I2C &i2c, int set);

void softReset(mbed::I2C &i2c);
bool disableOTP();

int write(mbed::I2C &i2c, const char* data, int num_bytes);
int read(mbed::I2C &i2c, char command, char* data, int num_bytes);
float getTemperature_Hold(mbed::I2C &i2c, char* data);
float getRelativeHumidity_Hold(mbed::I2C &i2c, char* data);

float getTemperature_NoHold(mbed::I2C &i2c, char* data);
float getRelativeHumidity_NoHold(mbed::I2C &i2c, char* data);

void readUserSettings(mbed::I2C &i2c, char * settings);

bool batterLevel(mbed::I2C &i2c);

}
    
    


#endif