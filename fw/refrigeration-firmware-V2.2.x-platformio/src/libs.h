
#ifndef libs_h
#define libs_h

// Imported Libraries
// #include <ADS1115_WE.h>  // i2c ADC
#include <Adafruit_BME280.h>
#include <Adafruit_Sensor.h>
#include <ArduinoJson.h> // installed version 6.21.5 [Arduino Library Manager]
#include <Ethernet.h>
#include <SPI.h>
#include <Wire.h>
#include <autoDelay.h>

// Included Headers (Called from within any JSON-state-machine header or class)

// Other Headers
// self contained
#include "adamController.h"
#include "jsonError.h"
#include "sensorObj.h"
#include "utility.h"

// None for now

// Other Headers (Dependent on other headers

#endif