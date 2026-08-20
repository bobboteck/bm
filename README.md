# bm

B Monitor

## Current version

Current version is **0.2.0**, it manages **up to 16 of DS18B20** sensors, with auto-discover of sensors functionality, the temperature reading of the sensors and their management takes place via the **Modbus** registers.

## Test board

The tests were performed by mounting the following on a prototype shield:

- the Modbus module
- two connectors for connecting a few DS18B20s

![test-board](/misc/test-board.jpg)

The connections are:

D0 - Modbus module RO
D1 - Modbus module DI
D3 - DS18B20 1-Wire data
D4 - Modbus module DE+RE

> I still don't understand why I didn't assemble D3 and D4 the other way around, surely in a final version they will be reversed

## Library used

Below are the libraries used by the project:

- [modbus-esp8266](https://github.com/emelianov/modbus-esp8266)
- [DS18B20](https://github.com/matmunk/DS18B20)

## Modbus registers

The Modbus registers have been defined as shown in the table.

| Address   | Read/Write | Description                                                 |
| ---------:|:----------:| ----------------------------------------------------------- |
| 0         | READ       | Client firmware version                                     |
| 1         | READ       | General status                                              |
| 2-4       | —          | Reserved                                                    |
| 5         | READ/WRITE | Command received from the Master                            |
| 6-9       | —          | Reserved                                                    |
| 10        | READ       | Temperature sensors number (MAX 16)                         |
| 11        | READ       | Temperature sensors status (one bit for sensor: 0-OK, 1-KO) |
| 12        | READ/WRITE | Temperature sensors time interval (milli second)            |
| 13-20     | —          | Reserved                                                    |
| 21-36     | READ       | Temperature sensors registry values                         |

The temperature in each register is reported in integer format according to the following formula, in order to be able to report an unsigned integer in the register:

```c
uint16_t temp = (uint16_t)((ds.getTempC() + 100.0) * 100.0);
```

> It is important to remember to perform the conversion by applying the inverse formula when the temperature is read by the Master.

### Command available

The available commands code are listed and described in the table.

| Code | Description |
| ---: | ----------- |
| 0 | No command executed, default value |
| 1 | Torn Off the builtin led of Arduino Uno |
| 2 | Torn On the builtin led of Arduino Uno |
| 10 | Temperature sensors configuration reset |
| 11 | Temperature sensors auto-discover and save on configuration |

## Next step

Save the configuration of auto-discover on the EEPROM of ATmega328P, so that the configuration is recovered when the device is turned on and it is not necessary to perform auto-discover every time.
