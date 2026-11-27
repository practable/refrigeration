/*   adamFunctions

  All functions relating to ADAM industrial controllers



*/

// #include "globals.h"

#include "adamFunctions.h"

adamFunctions::adamFunctions() {}

void adamFunctions::adams_begin() {
#if ADAM6052A_ACTIVE == true
    //  adam6052_A.begin();
    // adam6052_A.set_coils(0b00000000);
    adamsCtrl[ADAM6052_A].begin();
    adamsCtrl[ADAM6052_A].set_coils(0b00000000);
#endif
#if ADAM6052B_ACTIVE == true
    // adam6052_B.begin();
    // adam6052_B.set_coils(0b00000000);
    adamsCtrl[ADAM6052_B].begin();
    adamsCtrl[ADAM6052_B].set_coils(0b00000000);
#endif
#if ADAM6217C_ACTIVE == true
    //  adam6217_C.begin();
    adamsCtrl[ADAM6217_C].begin();
#endif
#if ADAM6217D_ACTIVE == true
    //   adam6217_D.begin();
    adamsCtrl[ADAM6217_D].begin();
#endif
#if ADAM6224E_ACTIVE == true
    adamsCtrl[ADAM6224_E].begin();
    adamsCtrl[ADAM6224_E].sendCMD(HOLDING_REGISTERS, COND_FAN, 0x04, 0);
    adamsCtrl[ADAM6224_E].sendCMD(HOLDING_REGISTERS, EVAP_FAN, 0x04, 0);
#endif
    delay(1000);
}

bool adamFunctions::check_modbus_connection(adamName_t unit) {
    bool connected = adamsCtrl[unit].check_modbus_connect();
    return connected;
}

void adamFunctions::set_DO(adamName_t unit, int coilNum, bool coilState) { adamsCtrl[unit].set_coil(coilNum, coilState); }

void adamFunctions::set_AO(adamName_t unit, int registerNum, uint16_t value) { adamsCtrl[unit].sendCMD(HOLDING_REGISTERS, registerNum, 0x01, value); }

void adamFunctions::set_AO_voltage(adamName_t unit, int registerNum, float voltage) {
    uint16_t adcVal = adamFunctions::adamsCtrl[unit].voltage_to_adc(voltage);
    if (adcVal > 4095) {
        adcVal = 4095; // limit to max value for 12 bit DAC
    }
    adamsCtrl[unit].sendCMD(HOLDING_REGISTERS, registerNum, 0x01, adcVal);
}

void adamFunctions::setAll_DO(adamName_t unit, int coilState) { adamsCtrl[unit].set_coils(coilState); }

void adamFunctions::sample_adam6052A() {
    // adam6052_A.read_coils();
    adamsCtrl[ADAM6052_A].read_coils();
// adam6052A.read_digital_inputs();  // not needed in this iteration
#if ADAM6052A_ACTIVE == true
#if DEBUG_SAMPLING == true
    // adam6052A.printBin(adam6052A.g_coilState);
    adamsCtrl[ADAM6052_A].printBin(adam6052A.g_coilState);
#endif
#endif
}

void adamFunctions::sample_adam6052B() {
    adamsCtrl[ADAM6052_B].read_coils();
// adam6052A.read_digital_inputs();  // not needed in this iteration
#if ADAM6052B_ACTIVE == true
#if DEBUG_SAMPLING == true
    adamsCtrl[ADAM6052_B].printBin(adam6052B.g_coilState);
#endif
#endif
}

#define DEBUG_SAMPLING false

void adamFunctions::sample_adam6217C(float (&ps_vals)[3], float (&ts_vals)[5]) {
    adamsCtrl[ADAM6217_C].read_analog_inputs(); // read all temperature sensor inputs
    sampleTimestamp = millis();                 // This takes a "generic" timestamp that should be accurate enough for most purposes
    for (int i = 0; i < NUM_PRESSURE_SENSORS; i++) {
        ps_vals[i] = pressure_s[i].calcProcessVar(adamsCtrl[ADAM6217_C].d_array.f_data[i]);

        // Check pressure vals here?
        // TODO status message for low/high pressure
#if DEBUG_SAMPLING == true
        Serial.print(F("f_Data: "));
        Serial.print(adamsCtrl[ADAM6217_C].d_array.f_data[i]);
        Serial.print(" ,");
        Serial.print(ps_vals[i]);
        Serial.print(F(",  Bar, "));
#endif
    }
    for (int i = 0; i < NUM_TEMP_SENSORS; i++) {
        ts_vals[i] = temp_s[i].calcProcessVar(
            adamsCtrl[ADAM6217_C].d_array.f_data[i + 3]); // index for temp sensors starts at 3
                                                          //   ts_times[i] = adam6217A.d_array.timeStamp_mS[i];                     // save the timestamp to the 2D array - depreciated no space left
                                                          // temp_s[i].updateHistory(temp);                                    // this is only needed if doing maths in firmware(future use case?)
#if DEBUG_SAMPLING == true
        //    Serial.print(ts_vals[i]);
        //    Serial.print(F(" degC, "));
#endif
    }
}

void adamFunctions::sample_adam6217D() {
    adamsCtrl[ADAM6217_D].read_analog_inputs(); // This samples { "flow", "power", "PSA", "TSA" };
    //  sampleTimestamp = millis();  // This takes a "generic" timestamp that should be accurate enough for most purposes (not needed here unless running without the temp & pressure sensors)
    misc_vals[0] = flow_s.calcProcessVar(adamsCtrl[ADAM6217_D].d_array.f_data[0]);
    misc_vals[1] = power_s.calcProcessVar(adamsCtrl[ADAM6217_D].d_array.f_data[1]);
    // misc_vals[2] = t_ambi.calcProcessVar(adam6217_D.d_array.f_data[2]);  // These are now i2c sensors
    //  misc_vals[3] = p_ambi.calcProcessVar(adam6217_D.d_array.f_data[3]); // NOTE: This will cause errors in setion below unless loop is changed

#if DEBUG_SAMPLING == true
    for (int i = 0; i < 2; i++) { // changed loop from i < 4 to i < 2
        Serial.print(misc_names[i]);
        Serial.print(F(" : "));
        Serial.print(misc_vals[i]);
        Serial.print(F(" "));
        Serial.println(misc_units[i]);
    }
#endif
}

void adamFunctions::sample_adam6224E() {
    adamsCtrl[ADAM6224_E].read_holding_registers();
    //  fanSpeeds[COND_FAN] = adamsCtrl[ADAM6224_E].adc_to_voltage(adamsCtrl[ADAM6224_E].d_array.f_data[0]);
    //  fanSpeeds[EVAP_FAN] = adamsCtrl[ADAM6224_E].adc_to_voltage(adamsCtrl[ADAM6224_E].d_array.f_data[1]);
    fanSpeeds[COND_FAN] = adamsCtrl[ADAM6224_E].d_array.f_data[0]; //  fanSpeeds[COND_FAN]
    fanSpeeds[EVAP_FAN] = adamsCtrl[ADAM6224_E].d_array.f_data[1]; //  fanSpeeds[EVAP_FAN]

    // Serial.print("Condensor: ");
    //  Serial.print(fanSpeeds[COND_FAN]);
    //  Serial.print(" EVAP: ");
    //  Serial.println(fanSpeeds[EVAP_FAN]);
}