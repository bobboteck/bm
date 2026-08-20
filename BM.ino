#include <ModbusRTU.h>
#include <DS18B20.h>
#include "TemperatureSensorManager.h"

#define VERSION16(a, b, c, d) (uint16_t)((((a) & 0x0F) << 12) | (((b) & 0x0F) <<  8) | (((c) & 0x0F) <<  4) | (((d) & 0x0F) <<  0))
#define ONE_WIRE_PIN 2
#define MAX485_DE_RE 3

static const uint16_t FW_VERSION = VERSION16(0, 2, 0, 0);

unsigned long TEMPERATURE_POLLING_TIME = 30000UL;  //300000UL; -- 5'
unsigned long temperatureLastPolled = 0;

ModbusRTU mb;
DS18B20 ds(ONE_WIRE_PIN);
TemperatureSensorManager temperatureSM(21);

void setup()
{
    pinMode(LED_BUILTIN, OUTPUT);
    // Init serial communication
    Serial.begin(9600);
    // Use fisical serial as Modbus over RS-485
    mb.begin(&Serial, MAX485_DE_RE);
    mb.slave(10);
    // Init the modbus device registry
    initModbusRegisters(FW_VERSION, temperatureSM.getSensorCount(), TEMPERATURE_POLLING_TIME);

    digitalWrite(LED_BUILTIN, LOW);
}

void loop() 
{
    if (millis() - temperatureLastPolled >= TEMPERATURE_POLLING_TIME)
    {
        uint16_t tempSensorStatus = 0;

        // Loop between temperature sensors to read and update registers
        for (uint8_t i=0; i < temperatureSM.getSensorCount(); i++)
        {
            // Address of the sensor to be read
            uint8_t addressToRead[8];
            // Check if the index value corresponds to a sensor present in the configuration
            if (temperatureSM.getAddress(i, addressToRead))
            {
                if (ds.select(addressToRead))
                {
                    // Reads the temperature from the sensor, and translate to unsigned int
                    uint16_t temp = (uint16_t)((ds.getTempC() + 100.0) * 100.0);
                    temperatureSM.setTemperature(addressToRead, temp);
                    // Update the Modbus temperature register
                    mb.Ireg(temperatureSM.getModbusRegister(addressToRead), temp);
                }
                else
                {
                    // Set the Error temperature value
                    temperatureSM.setTemperature(addressToRead, 0xFFFF);
                    // Update the state variable
                    tempSensorStatus |= (1<<i);
                }
            }
            else
            {
                // Update the state variable
                tempSensorStatus |= (1<<i);
            }
        }

        mb.Ireg(11, tempSensorStatus);

        temperatureLastPolled = millis();
    }

    mb.task();

    // Reads from the registry to see if a command to execute has been received
    uint16_t command = mb.Hreg(5);
    // Reset of command registry
    mb.Hreg(5, 0);
    // Check if it is a valid command
    if(command > 0)
    {
        switch (command)
        {
            case 1:
                digitalWrite(LED_BUILTIN, LOW);
                break;
            case 2:
                digitalWrite(LED_BUILTIN, HIGH);
                break;
            case 10:
                temperatureSensorsResetConfig();
                break;
            case 11:
                temperatureSensorsAutoDiscover();
                break;
        }

        command = 0;    //TODO: It's definitely not necessary
    }
}


void initModbusRegisters(uint16_t fwVersion, uint8_t temperatureSensorCount, uint16_t temperaturePollingTime)
{
    // [ADD - 0 - READ] Client firmware version
    mb.addIreg(0, fwVersion);
    // [ADD - 1 - READ] General status
    mb.addIreg(1, 0);
    // [ADD - 2-4 - Reserved]
    // [ADD - 5 - READ/WRITE] Client command received
    mb.addHreg(5, 0);
    // [ADD - 6-9 - Reserved]
    // [ADD - 10 - READ] Temperature sensors number (MAX 16)
    mb.addIreg(10, temperatureSensorCount);
    // [ADD - 11 - READ] Temperature sensors status (0-OK 1-KO)
    mb.addIreg(11, 0);
    // [ADD - 12 - READ/WRITE] Temperature sensors time interval
    mb.addHreg(12, temperaturePollingTime);
    // [ADD - 13-20 - Reserved]
    // [ADD - 21 - READ] Temperature sensors registry values, max 16 elements
    for (uint8_t i = 21; i < 21+15; i++)    //TODO: Replacing numbers with constants
    {
        mb.addIreg(i, 0);
    }
}

void temperatureSensorsResetConfig()
{
    temperatureSM.clear();
}

void temperatureSensorsAutoDiscover()
{
    // Cycle for each identified temperature sensor
    while (ds.selectNext())
    {
        // Read the sensor address
        uint8_t address[8];
        ds.getAddress(address);
        
        // Check if the address identified in the structure already exists
        bool hasSensorFound = temperatureSM.hasSensor(address);
        // If the sensor is not configured it must be added
        if (!hasSensorFound)
        {
            // Add the sensor to the configuration
            temperatureSM.addSensor(address);
            // Update the Modbus registry for the count of temperature sensors
            mb.Ireg(10, temperatureSM.getSensorCount());
        }
    }
}