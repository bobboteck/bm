#ifndef TEMPERATURE_SENSOR_MANAGER_H
#define TEMPERATURE_SENSOR_MANAGER_H

#include <Arduino.h>

class TemperatureSensorManager
{

public:
    /**
     * @brief Max number of sensors managed
     * 
     */
    static const uint8_t MAX_SENSORS = 16;


    TemperatureSensorManager(uint8_t baseModbusReg);


    bool addSensor(const uint8_t address[8]);

    bool removeSensor(const uint8_t address[8]);

    bool hasSensor(const uint8_t address[8]) const;

    void clear();

    uint8_t getSensorCount() const;

    bool setTemperature(const uint8_t address[8], int16_t temperature);

    uint16_t getTemperature(const uint8_t address[8]) const;

    uint16_t getModbusRegister(const uint8_t address[8]) const;

    bool getAddress(uint8_t index, uint8_t address[8]) const;



private:

    // Internal structor of sensor
    struct Sensor
    {
        uint8_t address[8];     // 1-Wire address
        uint16_t modbusReg;     // Modbus register to read the sensor value
        uint16_t temperature;    // Last temperature value read
    };


    // Internal (private) array of sensors
    Sensor _sensors[MAX_SENSORS];
    // Nuber of sensors configured
    uint8_t _sensorCount;
    // Base Modbus temperature register, defult value 21
    uint8_t _baseModbusSensorReg = 21;


    int findSensorByAddress(const uint8_t address[8]) const;

    bool isValidIndex(uint8_t index) const;
};

#endif