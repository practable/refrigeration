# INTERFACES
_This document describes the communication interface between the UI and the Remote Labs Fridge(version 2)

## List of Commands, with Datatype and triggered state

    {{"na", dataTypes_t::EMPTY, STATE_NULL},
    {"stop", dataTypes_t::EMPTY, STATE_STOP},
    {"valve", dataTypes_t::DUAL_INT, STATE_SET_VALVE},
    {"comp", dataTypes_t::INTEGER, STATE_COMP},
    {"lamp", dataTypes_t::INTEGER, STATE_LIGHTS},
    {"fans", dataTypes_t::INTEGER, STATE_FANS},
    {"evap", dataTypes_t::INTEGER, STATE_EVAP_FAN},
    {"cond", dataTypes_t::INTEGER, STATE_COND_FAN},
    {"fanspeed", dataTypes_t::FLOAT, STATE_FANS_SPEED},
    {"evapspeed", dataTypes_t::FLOAT, STATE_EVAP_SPEED},
    {"condspeed", dataTypes_t::FLOAT, STATE_COND_SPEED},
    {"regas", dataTypes_t::EMPTY, STATE_REGAS},
    {"cooldown", dataTypes_t::EMPTY, STATE_COOLDOWN},
    {"quickst", dataTypes_t::CSTRING, STATE_QUICKSTART},
       // Common States
    {"sample", dataTypes_t::UINT, STATE_SAMPLERATE},
    {"print", dataTypes_t::UINT, STATE_PRINTRATE},
    {"stream", dataTypes_t::EMPTY, STATE_STARTSTREAM},
    {"endst", dataTypes_t::EMPTY, STATE_STOPSTREAM},
    {"secret", dataTypes_t::CSTRING, STATE_SETSECRET},
    {"reset", dataTypes_t::AUTH_MSG, STATE_RESET},
    {"info", dataTypes_t::EMPTY, STATE_INFO},
    {"help", dataTypes_t::EMPTY, STATE_HELP}};


  ## List of Command Descriptions
  
