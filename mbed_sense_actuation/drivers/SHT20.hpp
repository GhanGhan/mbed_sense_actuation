#ifndef SHT20_H_
#define SHT20_H_

#include <mbed.h>
#include <I2C.h>

class sht20 {

protected:
    static constexpr int SHT20_ADDRESS          = 0b1000000;
    static constexpr int TRIG_T_MEAS_HOLD       = 0b11100011;
    static constexpr int TRIG_RH_MEAS_HOLD      = 0b11100101;
    static constexpr int TRIG_T_MEAS_NO_HOLD    = 0b11110011;
    static constexpr int TRIG_RH_MEAS_NO_HOLD   = 0b11110101;
    static constexpr int WRITE_USER_REG         = 0b11100110;
    static constexpr int READ_USER_REG          = 0b11111110;
    static constexpr int SOFT_RESET             = 0b11111110;
   

    enum Resolution_Pairs {MODE0, MODE1, MODE2, MODE3};

    I2C i2c_handle;
    

    bool writeUserRegister();

    int sensorRead();
    
    


public:

    sht20(PinName sda, PinName scl, int speed);

    
    float readTemperature_Hold();
    float reatHumidity_Hold();
    float readTemperature_NoHold();
    float readHumidity_NoHold();
    float writeResolution(int set);

    bool softReset();
    bool disableOTP();
    
    

};






#endif