#include "TemperatureSensorManager.h"
#include <string.h>


/**
 * @brief TemperatureSensorManager class costructor
 * @details ...
 * @param[in] Start Modbus registry address for temperature sensor value
 */
TemperatureSensorManager::TemperatureSensorManager(uint8_t baseModbusReg)
{
    _sensorCount = 0;
    // Initialize the entire array to zero
    memset(_sensors, 0, sizeof(_sensors));

    _baseModbusSensorReg = baseModbusReg;
}


/**
 * @brief Add sensor data to the manager
 * 
 * @param[in] The address of the sensor to be added
 * @return 
 */
bool TemperatureSensorManager::addSensor(const uint8_t address[8])
{
    bool opResult = false;

    // Check if the maximum number of sensors has been reached
    if (_sensorCount < MAX_SENSORS)
    {
        // Check that the sensor is not already configured
        if (!hasSensor(address))
        {
            // Copy the 1-Wire address
            memcpy(_sensors[_sensorCount].address, address, 8);

            // Set the Modbus register
            _sensors[_sensorCount].modbusReg = _baseModbusSensorReg + _sensorCount;

            // Set default value of temperature
            _sensors[_sensorCount].temperature = 0;

            // Increase the sensor counter
            _sensorCount++;

            opResult = true;
        }
    }

    return opResult;
}

/**
 * @brief Removes a sensor via 1-Wire address
 * 
 * @param address The address of sensor
 * @return true Sensor removed
 * @return false Sensor not found
 */
bool TemperatureSensorManager::removeSensor(const uint8_t address[8])
{
    bool opResult = false;

    // Find the sensor address in the configuration
    int index = findSensorByAddress(address);

    //  If sensor exist, remove it
    if (index >= 0)
    {
        // Move all subsequent sensors one position to the left
        for (uint8_t i = index; i < _sensorCount - 1; i++)
        {
            _sensors[i] = _sensors[i + 1];
        }

        // Decreases the number of sensors
        _sensorCount--;

        // Clears the last position of the array
        memset(&_sensors[_sensorCount], 0, sizeof(Sensor));

        // Rebuilds Modbus registers
        for (uint8_t i = 0; i < _sensorCount; i++)
        {
            _sensors[i].modbusReg = _baseModbusSensorReg + i;
        }

        opResult = true;
    }

    return opResult;
}


/**
 * @brief Check sensor presence
 * 
 * @param address The address of sensor
 * @return true Sensor found
 * @return false Sensor not found
 */
bool TemperatureSensorManager::hasSensor(const uint8_t address[8]) const
{
    return findSensorByAddress(address) >= 0;
}


/**
 * @brief Remove all sensors from the configuration
 */
void TemperatureSensorManager::clear()
{
    // Clears the entire array
    memset(_sensors, 0, sizeof(_sensors));

    // Reset the counter
    _sensorCount = 0;
}


/**
 * @brief Get the number of sensors configured
 * 
 * @return uint8_t The number of sensors
 */
uint8_t TemperatureSensorManager::getSensorCount() const
{
    return _sensorCount;
}


/**
 * @brief Set the temperature of a sensor
 * 
 * @param address The address of sensor
 * @param temperature Temperature value of sensor
 * @return true Sensor found and temperature set
 * @return false Sensor not found
 */
bool TemperatureSensorManager::setTemperature(const uint8_t address[8], int16_t temperature)
{
    bool opResult = false;
    // Find the sensor address in the configuration
    int index = findSensorByAddress(address);

    //  If sensor exist, set temperature
    if (index >= 0)
    {
        _sensors[index].temperature = temperature;

        opResult = true;
    }

    return opResult;
}


/**
 * @brief Returns the temperature of the sensor,if the sensor is not found it returns 0
 * 
 * @param address The address of sensor
 * @return uint16_t The sensor temperature value, if the sensor is not found it returns 0
 */
uint16_t TemperatureSensorManager::getTemperature(const uint8_t address[8]) const
{
    uint16_t sensorTemp = 0;

    // Find the sensor address in the configuration
    int index = findSensorByAddress(address);

    // If sensor exist, get temperature
    if (index >= 0)
    {
        sensorTemp = _sensors[index].temperature;
    }

    return sensorTemp;
}


/**
 * @brief Returns the Modbus register associated with the sensor
 * 
 * @param address The address of sensor
 * @return uint16_t The Modbus registry address of sensor, if the sensor is not found it return 0
 */
uint16_t TemperatureSensorManager::getModbusRegister(const uint8_t address[8]) const
{
    uint16_t modBusSensorReg = 0;

    // Find the sensor address in the configuration
    int index = findSensorByAddress(address);

    // If sensor exist, get the Modbus registry address
    if (index >= 0)
    {
        modBusSensorReg = _sensors[index].modbusReg;
    }

    return modBusSensorReg;
}


/**
 * @brief Get the address of sensor by the index
 * 
 * @param index The index whose address you want
 * @param address [out] The address found
 * @return true If the index is valid
 * @return false If the index in out of range o not configured
 */
bool TemperatureSensorManager::getAddress(uint8_t index, uint8_t address[8]) const
{
    bool opResult = false;

    // Check if the index is valid
    if (isValidIndex(index))
    {
        // Copy the address
        memcpy(address, _sensors[index].address, 8);

        opResult = true;
    }

    return opResult;
}


/**
 * @brief Find a sensor into the array by address and return the index value
 * @details This function is private: from pubblic you can use hasSensor() or the set/get functions directly
 * 
 * @param address The 8 byte address of sensor
 * @return int Index value of sensors array if the address is present otherwise -1
 */
int TemperatureSensorManager::findSensorByAddress(const uint8_t address[8]) const
{
    for (uint8_t i = 0; i < _sensorCount; i++)
    {
        if (memcmp(_sensors[i].address, address, 8) == 0)
        {
            return i;
        }
    }

    return -1;
}

/**
 * @brief Verify that the index is valid
 * 
 * @param index Value of index to check
 * @return true If the index is valid
 * @return false If the index in out of range o not configured
 */
bool TemperatureSensorManager::isValidIndex(uint8_t index) const
{
    return index < _sensorCount;
}