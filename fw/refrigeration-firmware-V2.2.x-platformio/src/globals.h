#ifndef globals_h
#define globals_h

#if (ARDUINO >= 100)
#include <Arduino.h>
#else
#include <wProgram.h>
#endif

// #pragma "Use ESP32 Version 3.x.x"

#include "jsonMessenger.h"
#include "jsonStateMachine.h"
#include "libs.h" // include all libraries used in project

#include "jsonReporter.h"

// Program Attributes
#define PROGRAM_NAME "refrigeration-V2"
#define FIRMWARE_VERSION "2.2.1"
#define DEVELOPER "Imogen-Wren"

#define ETHERNET_SHIELD 'D'

#define ADAM6052A_ACTIVE true
#define ADAM6052B_ACTIVE true
#define ADAM6217C_ACTIVE true
#define ADAM6217D_ACTIVE true
#define ADAM6224E_ACTIVE true
#define I2C_ACTIVE true

#define LIGHTS_ACTIVE_TIME_MINUTES 60 // = 1 hour
#define GLOBAL_TIMEOUT_MINUTES 60     // = 1 hour
#define GLOBAL_TEMPERATURE_CUTOUT 55  // 85.0degC
#define GLOBAL_TEMPERATURE_WARNING 50 // 81.0degC

extern byte mac[];

// jsonMessenger Object to handle incoming Serial JSON commands
extern jsonMessenger jsonRX; // create a jsonMessenger object to handle commands received over Serial connection

extern jsonStateData_t nextState_data;

// stateMachine Object now handles all state machine transitions
extern stateMachine sm;

// JSON error reporting
extern jsonError error;

// JSON data reporting
extern jsonReporter report;

extern Adafruit_BME280 bme; // I2C

// BELOW HERE UNCHECKED FOR NOW 19/10/26

// Power Relay globals
extern char relay_names[][7];

extern float fanSpeeds[2]; // array to hold the speed of the two fans (cond, evap) in voltage (0 - 10v)

enum fanIDs { COND_FAN, EVAP_FAN };

// Sensor & Sampling Globals
// NOTE: these were all 32bit values, reduced to save space
extern uint32_t lastSample; // holds the time of the last sample
extern uint32_t lastReport; // holds the time of the last JSON report

extern uint32_t sampleTimestamp; // variable to hold the timestamp taken at the end of all sensor readings (use this instead of timestamps taken PRECISELY at the sample time - I think for this use
                                 // case a few mS will not matter)
// keeping the more precise timestamps in code in case of future use case.

// Temp Sensor Globals

#define NUM_TEMP_SENSORS 5
extern sensorObj temp_s[NUM_TEMP_SENSORS];

// Arrays for temp Sensor Vals
extern float ts_vals[NUM_TEMP_SENSORS]; // create array for TS data
// uint32_t ts_times[NUM_TEMP_SENSORS] = { 1000, 1000, 1000, 1000, 1000 };  // create array for TS timestamps  not enough space!

// Pressure Sensor Globals
#define NUM_PRESSURE_SENSORS 3
extern sensorObj pressure_s[NUM_PRESSURE_SENSORS];

// Arrays for Pressure Sensor Vals
extern float ps_vals[NUM_PRESSURE_SENSORS]; // create array for TS data
// uint32_t ps_times[NUM_PRESSURE_SENSORS] = { 1000, 1000, 1000 };  // create array for TS timestamps

// Define limits for pressure high side and low side switched (NOTE: This just affects when warning message is sent to UI)
#define PS1_MIN 0
#define PS1_MAX 0
#define PS3_MIN 0
#define PS3_MAX 0

// Misc Sensor Globals
extern sensorObj flow_s;
extern sensorObj power_s;
// sensorObj t_ambi(CURRENT_SENSOR, "degC", "TS_ambi"); Not required as i2c sensor data is delivered directly by object
// sensorObj p_ambi(CURRENT_SENSOR, "mBar", "PS_ambi");

// Arrays for Misc Sensor Vals
extern float misc_vals[5]; // create array for misc data
// uint32_t misc_times[4] = { 1000, 1000, 1000, 1000 };  // create array for TS timestamps
extern char misc_names[][6];
extern char misc_units[][6];

// names for status
extern char status_names[][8];

extern bool lights_active;
extern uint32_t lights_active_time_mS;

extern bool experiment_active;
extern uint32_t last_cmd_rx_mS;

// Define the ip address for the client (local modbus controller) (the device this firmware is running on)
extern IPAddress ip;

// Define the IP for the server (remote modbus device)
extern IPAddress adam6052A_ip; // update with the IP Address of your Modbus server (the remote IO controller)
extern IPAddress adam6052B_ip; // update with the IP Address of your Modbus server (the remote IO controller)
extern IPAddress adam6217C_ip; // update with the IP Address of your Modbus server (the remote IO controller)
extern IPAddress adam6217D_ip; // update with the IP Address of your Modbus server (the remote IO controller)
extern IPAddress adam6224E_ip; // update with the IP Address of your Modbus server (the remote IO controller)

// Create an Ethernet Client
extern EthernetClient ethClient;

#include "adamFunctions.h"

extern adamFunctions adams;

extern bool experiment_active;

extern uint32_t last_warn_msg_mS;
extern uint32_t last_error_msg_mS;

extern bool overtemp_warning_sent;
extern bool overtemp_error_sent;

#endif