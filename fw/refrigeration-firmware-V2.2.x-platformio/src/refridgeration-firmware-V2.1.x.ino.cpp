# 1 "C:\\Users\\iwheard\\AppData\\Local\\Temp\\tmpzt8r232x"
#include <Arduino.h>
# 1 "C:/Users/iwheard/Documents/0000-arduino/refrigeration/fw/refrigeration-firmware-V2.2.x-platformio/src/refridgeration-firmware-V2.1.x.ino"
# 31 "C:/Users/iwheard/Documents/0000-arduino/refrigeration/fw/refrigeration-firmware-V2.2.x-platformio/src/refridgeration-firmware-V2.1.x.ino"
#include "globals.h"
#include "utility.h"

#define SAMPLING_DELAY 500
#define JSON_REPORT_DELAY_mS 1000
#define BUILD_JSON true
void setup();
void loop();
#line 38 "C:/Users/iwheard/Documents/0000-arduino/refrigeration/fw/refrigeration-firmware-V2.2.x-platformio/src/refridgeration-firmware-V2.1.x.ino"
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
        nextState_data);

    if (nextState_data.cmd_received) {

        last_cmd_rx_mS = millis();

        if (nextState_data.stateEnum != STATE_NULL) {
            sm.change_state(nextState_data.stateEnum);
        }
    }

    sm.sm_Run(nextState_data);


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
        sampleTimestamp = lastSample;
    }

    if (millis() - lastReport >= JSON_REPORT_DELAY_mS) {
        report.print_json();
        lastReport = millis();
    }

    if (lights_active) {
        if (millis() - lights_active_time_mS >= LIGHTS_ACTIVE_TIME_MINUTES * 60000UL) {

            sm.change_state(STATE_LIGHTS);
        }
    }


    if (experiment_active) {

        if (millis() - last_cmd_rx_mS >= GLOBAL_TIMEOUT_MINUTES * 60000UL) {
            experiment_active = false;
            Serial.println(F("{\"WARNING\":\"Experiment timed out, stopping experiment\"}"));
            sm.change_state(STATE_STOP);
        }


        bool temp_warn_passed = true;
        bool temp_error_passed = true;


        for (int i = 0; i < NUM_TEMP_SENSORS; i++) {
            if (ts_vals[i] >= GLOBAL_TEMPERATURE_CUTOUT) {

                sm.change_state(STATE_STOP);
                temp_error_passed = false;

            } else if (ts_vals[i] >= GLOBAL_TEMPERATURE_WARNING) {

                temp_warn_passed = false;
            }
        }


        if (!temp_error_passed) {

            if (!overtemp_error_sent) {
                Serial.println(F("{\"ERROR\":\"Temperature cut-out reached, stopping experiment\"}"));
                last_error_msg_mS = millis();
                overtemp_error_sent = true;
            }
        } else if (!temp_warn_passed) {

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




}