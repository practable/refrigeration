# INTERFACES
_This document describes the communication interface between the UI and the Remote Labs Fridge(version 2)

## List of Commands, with Datatype and triggered state & description

    {"na",        dataTypes_t::EMPTY,    STATE_NULL},         // "n/a"
    {"stop",      dataTypes_t::EMPTY,    STATE_STOP},         // "Stop Compressor, Stop Fans, Close Valves"
    {"valve",     dataTypes_t::DUAL_INT, STATE_SET_VALVE},    // "Set {valve}(int) to State: 0/1"
    {"comp",      dataTypes_t::INTEGER,  STATE_COMP},         // "Set Compressor State 0/1"
    {"lamp",      dataTypes_t::INTEGER,  STATE_LIGHTS},       // "Set Lights State 0/1"
    {"fans",      dataTypes_t::INTEGER,  STATE_FANS},         // "Set Fans State 0/1"
    {"evap",      dataTypes_t::INTEGER,  STATE_EVAP_FAN},     // "Set Evaporation Fan State 0/1"
    {"cond",      dataTypes_t::INTEGER,  STATE_COND_FAN},     // "Set Condensor Fan State 0/1"
    {"fanspeed",  dataTypes_t::FLOAT,    STATE_FANS_SPEED},   // "Set Fan Speed: 0 - 10v, Control Fan Relays"
    {"evapspeed", dataTypes_t::FLOAT,    STATE_EVAP_SPEED},   // "Set Evaporation Fan Speed: 0 - 10v"
    {"condspeed", dataTypes_t::FLOAT,   STATE_COND_SPEED},    // "Set Condensor Fan Speed: 0 - 10v"
    {"regas",     dataTypes_t::EMPTY,    STATE_REGAS},        // "Regas State -> Not Implemented"
    {"cooldown",  dataTypes_t::EMPTY,    STATE_COOLDOWN},     // "Cooldown State -> Implemented but not useful"
    {"quickst",   dataTypes_t::CSTRING,  STATE_QUICKSTART},   // "Quickstart -> Not Implemented"

    // Common States
    {"sample",    dataTypes_t::UINT,     STATE_SAMPLERATE},  // "Set Samplerate in Hz (dflt: 1) DNU"
    {"print",     dataTypes_t::UINT,     STATE_PRINTRATE},   // "Set Print Rate in Hz (dflt: 1) DNU"
    {"stream",    dataTypes_t::EMPTY,    STATE_STARTSTREAM}, // "Start Data Streaming"
    {"endst",     dataTypes_t::EMPTY,    STATE_STOPSTREAM},  // "End Data Streaming"
    {"secret",    dataTypes_t::CSTRING,  STATE_SETSECRET},   // "Set the secret word"
    {"reset",     dataTypes_t::AUTH_MSG, STATE_RESET},       // "Reset to Default Condition NIY"
    {"info",      dataTypes_t::EMPTY,    STATE_INFO},        // "Print sensor data & status NIY"
    {"help",      dataTypes_t::EMPTY,    STATE_HELP}         // "Print commands list"



### Example JSON Output
_This is an example of a JSON message sent from the experiment, containing all of the experimental data and system status information available_

```
{"timestamp":114887,"payload":{"state":"WAIT","valves":{"V1":0,"V2":0,"V3":0,"V4":0,"V5":0,"V6":0,"V7":0},"relays":{"cond":0,"evap":0,"comp":0,"lights":0},"ctrls":{"cond_speed":0,"evap_speed":0},"sensors":{"PS1":"   4.45","PS2":"   7.77","PS3":"   7.92","TS1":"  22.96","TS2":"  28.81","TS3":"  27.63","TS4":"  14.83","TS5":"  20.40","flow":"   0.32","power":"   0.00","ambient":{"temp":"  24.12","press":"1027.14","humid":"  32.35"}},"meta":{"time":[114409]}}}
```


  ### Example Commands Verbose
  
 ```
  {"set": "na"}
  {"set": "stop"}
  {"set": "valve", "to": 1,  "state": 1},    // Do not reccomend this format for this command
  {"set": "comp", "to": 1},
  {"set": "lamp", "to": 1},
  {"set": "fans", "to": 1},
  {"set": "evap", "to": 1},
  {"set": "cond", "to": 1},
  {"set": "fanspeed", "to": 5.2},
  {"set": "evapspeed", "to": 9.1},
  {"set": "condspeed", "to": "7.6"},
  {"set": "regas"},
  {"set": "cooldown"},
  {"set": "quickst"},
  {"set": "sample", "to": 1},
  {"set": "print", "to": 1},
  {"set": "stream"},
  {"set": "endst"},
  {"set": "secret", "to": "xxxxxxxx"},
  {"set": "reset"},
  {"set": "info"},
  {"set": "help"}
```
  
  
  ### Example Commands Concise 
  ```
  {"na": 0}
{"stop": 0}
{"valve":6, "state": 1}}
{"comp": 1}
{"lamp": 1}
{"fans": 1}
{"evap": 1}
{"cond": 1}
{"fanspeed": 3.4}
{"evapspeed": 5.7}
{"condspeed": 7.3}
{"regas": 0}
{"cooldown": 0}
{"quickst": 0}
{"sample": 0}
{"print": 0}
{"stream": 0}
{"endst": 0}
{"secret": "xxxxxxxx"}
{"reset": 0}
{"info": 0}
{"help": 0}
  ```
