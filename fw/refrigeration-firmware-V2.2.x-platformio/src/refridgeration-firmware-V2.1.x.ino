
/*   refrigeration firmware Version 2.1.x


-> Old version was running low on memory, porting to new practable-core framework

*/

/*  Changelog

V2.1.0
Sketch uses 33924 bytes (13%) of program storage space. Maximum is 253952 bytes.
Global variables use 6119 bytes (74%) of dynamic memory, leaving 2073 bytes for local variables. Maximum is 8192 bytes.
- No memory Warning
- jsonMessenger devolved parsing function proof of concept (expand out to each datatype + add new entry for DUAL_INT)
- States need implementing copying previous implementation

V2.1.1
Sketch uses 45292 bytes (17%) of program storage space. Maximum is 253952 bytes.
Global variables use 6155 bytes (75%) of dynamic memory, leaving 2037 bytes for local variables. Maximum is 8192 bytes.
- Memory Warning
- Crashing

V2.2.0
Advanced Memory Usage is available via "PlatformIO Home > Project Inspect"
RAM:   [=======   ]  69.3% (used 5673 bytes from 8192 bytes)
Flash: [==        ]  21.6% (used 54738 bytes from 253952 bytes)

*/

#include "globals.h"
#include "utility.h"

#define SAMPLING_DELAY 500
#define JSON_REPORT_DELAY_mS 1000
#define BUILD_JSON true

void setup() {
    Serial.begin(115200);
    delay(1000);
    print_program_info();

    ethernet_begin();
    adams.adams_begin();
    sensors_begin();
    Serial.println(F(" "));
}

void loop() {
    jsonStateData_t nextState_data;
    jsonRX.jsonReadSerialLoop(
        nextState_data); // function needs to be called periodically to accept incoming serial messages, parse & return jsonStateData_t with new state /and data required for new state

    if (nextState_data.cmd_received) { // If command is receive
                                       // LEDS[0].callBlink(4, 20, 60);
        last_cmd_rx_mS = millis();     // update the last command received time
        // This is the bit that parses the command recieved by user, and sets the state machine to go to the correct state
        if (nextState_data.stateEnum != STATE_NULL) {
            sm.change_state(nextState_data.stateEnum);
        }
    }

    sm.sm_Run(nextState_data);

    // Sample all Data inputs
    if (millis() - lastSample >= SAMPLING_DELAY) {
#if ADAM6052A_ACTIVE == true
        adams.check_modbus_connection(ADAM6052_A);
        adams.sample_adam6052A();
#endif
#if ADAM6052B_ACTIVE == true
        adams.check_modbus_connection(ADAM6052_B);
        adams.sample_adam6052B();
#endif

#if ADAM6217C_ACTIVE == true
        adams.check_modbus_connection(ADAM6217_C);
        adams.sample_adam6217C(ps_vals, ts_vals);
        //    Serial.println(ps_vals[0]);
        //    Serial.println(ts_vals[0]);
#endif
#if ADAM6217D_ACTIVE == true
        adams.check_modbus_connection(ADAM6217_D);
        adams.sample_adam6217D();
#endif
#if ADAM6224E_ACTIVE == true
        adams.check_modbus_connection(ADAM6224_E);
        adams.sample_adam6224E();
#endif
#if I2C_ACTIVE == true
        sample_bme280();
#endif
        lastSample = millis();
        sampleTimestamp = lastSample; // This takes a "generic" timestamp that should be accurate enough for most purposes
    }

    if (millis() - lastReport >= JSON_REPORT_DELAY_mS) {
        report.print_json();
        lastReport = millis();
    }

    if (lights_active) {
        if (millis() - lights_active_time_mS >= LIGHTS_ACTIVE_TIME_MINUTES * 60000UL) { // If lights timer runs out
            // smState = STATE_LIGHTS_OFF;
            sm.change_state(STATE_LIGHTS);
        }
    }

    // Active Experiment Safety Checks
    if (experiment_active) {
        // Safety Timeout
        if (millis() - last_cmd_rx_mS >= GLOBAL_TIMEOUT_MINUTES * 60000UL) { // If no command received for GLOBAL_TIMEOUT_MINUTES
            experiment_active = false;
            Serial.println(F("{\"WARNING\":\"Experiment timed out, stopping experiment\"}"));
            sm.change_state(STATE_STOP);
        }

        // Overtime Limits
        bool temp_warn_passed = true;
        bool temp_error_passed = true;

        // Measure the temps and compare.
        for (int i = 0; i < NUM_TEMP_SENSORS; i++) {
            if (ts_vals[i] >= GLOBAL_TEMPERATURE_CUTOUT) {
                //  Serial.println("Overtemp Error: ");
                sm.change_state(STATE_STOP);
                temp_error_passed = false;

            } else if (ts_vals[i] >= GLOBAL_TEMPERATURE_WARNING) {
                //   Serial.println("Overtemp Warning: ");
                temp_warn_passed = false;
            }
        }

        // send warnings.
        if (!temp_error_passed) {
            //   Serial.println("Overtemp error detected");
            if (!overtemp_error_sent) {
                Serial.println(F("{\"ERROR\":\"Temperature cut-out reached, stopping experiment\"}"));
                last_error_msg_mS = millis();
                overtemp_error_sent = true;
            }
        } else if (!temp_warn_passed) {
            //  Serial.println("Overtemp warning detected");
            if (!overtemp_warning_sent) {
                Serial.println(F("{\"WARNING\":\"Temperature approaching cut-out\"}"));
                last_warn_msg_mS = millis();
                overtemp_warning_sent = true;
            }
        }
        if (overtemp_warning_sent || overtemp_error_sent) {
            if (millis() - last_warn_msg_mS >= 5000) {
                overtemp_warning_sent = false;
            }
            if (millis() - last_error_msg_mS >= 5000) {
                overtemp_error_sent = false;
            }
        }
    }

    // cooldown state -> probably not going to be used
    if (sm.get_state() == STATE_COOLDOWN) {
        bool passed = true;
        for (int i = 0; i < NUM_TEMP_SENSORS; i++) {
            if (ts_vals[i] >= GLOBAL_TEMPERATURE_WARNING) {
                passed = false;
                break;
            }
        }
        if (passed) {
            sm.change_state(STATE_STOP);
        }
    }
    //  Serial.println(lights_active ? "lights_active: true" : "lights_active: false");
    //  Serial.println((experiment_active) ? "experiment_active: true" : "experiment_active: false");
    //  Serial.print("time_since_last_cmd: ");
    //  Serial.println(millis() - last_cmd_rx_mS);
}
