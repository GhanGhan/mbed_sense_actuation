#include <cstdint>
#include <cstdio>
#include <mbed.h>
#include "SHT20.hpp"

namespace SHT{

    //---------- BASIC I2C FUNCTIONS - WRITE AND READ----------

    /**
     * @brief Writes data to the SHT20 sensor over I2C
     * 
     * @param i2c Reference to the I2C interface
     * @param data Pointer to the data to be written and/or command to be sent
     * @param num_bytes Length of the data to be written and/or command in bytes
     * 
     * @return Status of the write operation (0 for success, non-zero for error)
     */
    int write(mbed::I2C &i2c, const char* data, int num_bytes)
    {
        int status = i2c.write(SHT20_ADDRESS_8B, data, num_bytes);
        if(status)
            printf("Write Error\n");
        return status;
    }

    /**
     * @brief Reads data from SHT20 sensor over I2C after sending a command
     * 
     * @param i2c Reference to the I2C interface
     * @param command The command to be sent to the sensor
     * @param data Pointer to the buffer where data will be read into
     * @param num_bytes Number of bytes to be read from the sensor
     * 
     * @return Status of the read operation (0 for success, non-zero for error)
     */
    int read(mbed::I2C &i2c, char command, char* data, int num_bytes)
    {
        int writeStatus = write(i2c, &command, 1);
        if(writeStatus)
            return false;

        int readStatus = i2c.read(SHT20_ADDRESS_8B, data, num_bytes);

        if(readStatus)
            printf("Read Error\n");

        return readStatus;
    }

    //---------- TEMPERATURE READ & CALCULATION FUNCTIONS ----------
    //---------- Hold Master Mode (functions are blocking until measurement is ready)----------

    /**
     * @brief Reads temperature data from the SHT20 sensor in Hold Master Mode
     * 
     * @param i2c Reference to the I2C interface
     * @param data Pointer to the buffer where the raw temperature data will be read into
     * 
     * @return Status of the read operation (0 for success, non-zero for error)
     */
    int readTemperature_Hold(mbed::I2C &i2c, char* data)
    {
        int status = SHT::read(i2c, SHT::TRIG_T_MEAS_HOLD, data, 2);

        return status;
    }

    /**
     * @brief Converts raw temperature data read from the SHT20 sensor to degrees Celsius in Hold Master Mode
     * 
     * @param i2c Reference to the I2C interface
     * @param data Pointer to the buffer where the raw temperature data is stored
     * 
     * @return Calculated temperature in degrees Celsius
     */
    float getTemperature_Hold(mbed::I2C &i2c, char* data)
    {
        readTemperature_Hold(i2c, data);
        uint16_t LSB = static_cast<int>(data[1]);
        uint16_t MSB = static_cast<int>(data[0]);

        uint16_t temp = (MSB << 8) | LSB;


        temp &= PRE_CALC_CLEAR;

        float T = T_OFFSET + T_MULTIPLIER*(temp/VALUE_NORMALIZER);

        return T;
    }

    //---------- No Hold Master Mode (functions are non-blocking, user must poll until measurement is ready)----------
    /**
     * @brief Reads temperature data from the SHT20 sensor in No Hold Master Mode
     * 
     * @param i2c Reference to the I2C interface
     * @param data Pointer to the buffer where the raw temperature data will be read into
     * 
     * @return Status of the read operation (0 for success, non-zero for error)
     */
    int readTemperature_NoHold(mbed::I2C &i2c, char* data)
    {
        // 1. Trigger measurement

        char cmd = TRIG_T_MEAS_NO_HOLD;
        i2c.write(SHT20_ADDRESS_8B, &cmd, 1, true);
        wait_us(20);
        i2c.stop();

        // Poll phase
        int status;
        do {
            ThisThread::sleep_for(5ms);
            status = i2c.read(SHT20_ADDRESS_8B, data, 2);
        } while (status != 0);

    return 0;
        /*
        i2c.stop();
        
        // 2. Poll until sensor ACKs read
        int ack;
        do {
            i2c.start();
            ack = i2c.write(SHT20_ADDRESS_8B | 1); // send a "read" command
            if(ack == 0){ //if NACK was recieved, send a stop bit
                i2c.stop();
            }
            else if (ack == 2) //if Timeout, send a stop bit
            {
                i2c.stop();
            }
        } while(ack != 1); // while ack is not 'ACK'

        // 3. Read data
        data[0] = static_cast<char>(i2c.read(1));
        data[1] = static_cast<char>(i2c.read(0));
        i2c.stop();

    */
        return 0;

    }

    /**
     * @brief Converts raw temperature data read from the SHT20 sensor to degrees Celsius in No Hold Master Mode
     * 
     * @param i2c Reference to the I2C interface
     * @param data Pointer to the buffer where the raw temperature data is stored
     * 
     * @return Calculated temperature in degrees Celsius
     */

    float getTemperature_NoHold(mbed::I2C &i2c, char* data)
    {
        readTemperature_NoHold(i2c, data);
        uint16_t LSB = static_cast<int>(data[1]);
        uint16_t MSB = static_cast<int>(data[0]);

        uint16_t temp = (MSB << 8) | LSB;


        temp &= PRE_CALC_CLEAR;

        float T = T_OFFSET + T_MULTIPLIER*(temp/VALUE_NORMALIZER);

        return T;
    }

    //---------- HUMIDITY READ & CALCULATION FUNCTIONS ----------
    //---------- Hold Master Mode (functions are blocking until measurement is ready)----------

    /**
     * @brief Reads humidity data from the SHT20 sensor in  Hold Master Mode
     * 
     * @param i2c Reference to the I2C interface
     * @param data Pointer to the buffer where the raw humidity data will be read into
     * 
     * @return Status of the read operation (0 for success, non-zero for error)
     */
    float readHumidity_Hold(mbed::I2C &i2c, char* data)
    {
        int status = SHT::read(i2c, SHT::TRIG_RH_MEAS_HOLD, data, 2);

        return status;
    }

    /**
     * @brief Converts raw humidity data read from the SHT20 sensor to relative humidity percentage in Hold Master Mode
     * 
     * @param i2c Reference to the I2C interface
     * @param data Pointer to the buffer where the raw humidity data is stored
     * 
     * @return Calculated relative humidity percentage
     */
    float getRelativeHumidity_Hold(mbed::I2C &i2c, char* data)
    {
        readHumidity_Hold(i2c, data);
        uint16_t LSB = static_cast<int>(data[1]);
        uint16_t MSB = static_cast<int>(data[0]);

        uint16_t rh = (MSB << 8) | LSB;


        rh &= PRE_CALC_CLEAR;

        float RHF = RH_OFFSET + RH_MULTIPLIER*(rh/VALUE_NORMALIZER);

        return RHF;
    }

    //---------- No Hold Master Mode (functions are non-blocking, user must poll until measurement is ready)----------
    /**
     * @brief Reads humidity data from the SHT20 sensor in No Hold Master Mode
     * 
     * @param i2c Reference to the I2C interface
     * @param data Pointer to the buffer where the raw humidity data will be read into
     * 
     * @return Status of the read operation (0 for success, non-zero for error)
     */
    float readHumidity_NoHold(mbed::I2C &i2c, char* data)
    {
        // 1. Trigger measurement

        char cmd = TRIG_RH_MEAS_NO_HOLD;
        int work = i2c.write(SHT20_ADDRESS_8B, &cmd, 1, true);
        wait_us(20);
        i2c.stop();
        // Poll phase
        int status;
        do {
            ThisThread::sleep_for(5ms);
            status = i2c.read(SHT20_ADDRESS_8B, data, 2);
        } while (status != 0);

        return 0;

        /*
        i2c.stop();

        // 2. Poll until sensor ACKs read
        int ack;
        do {
            i2c.start();
            ack = i2c.write(SHT20_ADDRESS_8B | 1); // send a "read" command
            if(ack == 0){ //if NACK was recieved, send a stop bit
                i2c.stop();
            }
            else if (ack == 2) //if Timeout, send a stop bit
            {
                i2c.stop();
            }
        } while(ack != 1); // while ack is not 'ACK'

        // 3. Read data
        data[0] = static_cast<char>(i2c.read(1));
        data[1] = static_cast<char>(i2c.read(0));
        i2c.stop();

        return 0;
        */

    }

    /**
     * @brief Converts raw humidity data read from the SHT20 sensor to relative humidity percentage in No Hold Master Mode
     * 
     * @param i2c Reference to the I2C interface
     * @param data Pointer to the buffer where the raw humidity data is stored
     * 
     * @return Calculated relative humidity percentage
     */
    float getRelativeHumidity_NoHold(mbed::I2C &i2c, char* data)
    {

        readHumidity_NoHold(i2c, data);
        uint16_t LSB = static_cast<int>(data[1]);
        uint16_t MSB = static_cast<int>(data[0]);

        uint16_t rh = (MSB << 8) | LSB;
        rh &= PRE_CALC_CLEAR;

        float RHF = RH_OFFSET + RH_MULTIPLIER*(rh/VALUE_NORMALIZER);

        return RHF;
    }
}