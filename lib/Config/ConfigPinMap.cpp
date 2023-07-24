#include <Arduino.h>
#include "ConfigPinMap.h"

#if defined(ESP8266)

const char *ConfigPinMap::_pinMapOtherStr[] = {};
int ConfigPinMap::_pinMapOtherPin[] = {};
int ConfigPinMap::_pinMapOtherLen = sizeof(ConfigPinMap::_pinMapOtherPin) / sizeof(int);
int ConfigPinMap::_pinMapD[] = {16,5,4,0,2,14,12,13,15,3,1};
int ConfigPinMap::_pinMapDLen = sizeof(ConfigPinMap::_pinMapD) / sizeof(int);
int ConfigPinMap::_pinMapA[] = {};
int ConfigPinMap::_pinMapALen = sizeof(ConfigPinMap::_pinMapA) / sizeof(int);

#endif

int ConfigPinMap::getPinFromName(const char *pinName)
{
    for (int i = 0; i < _pinMapOtherLen; i++)
        if (strcmp(_pinMapOtherStr[i], pinName) == 0)
            return _pinMapOtherPin[i];

    switch (*pinName)
    {
        case 'D':
        {
            int pinIdx = (int)strtol(pinName + 1, NULL, 10);
            if (pinIdx >= 0 && pinIdx < _pinMapDLen)
                return _pinMapD[pinIdx];
            return -1;
        }
        case 'A':
        {
            int pinIdx = (int)strtol(pinName + 1, NULL, 10);
            if (pinIdx >= 0 && pinIdx < _pinMapALen)
                return _pinMapA[pinIdx];
            return -1;
        }
    }
    if (strlen(pinName) == 0)
        return -1;

    return (int)strtol(pinName, NULL, 10);
}

int ConfigPinMap::getInputType(const char *inputTypeStr)
{
    if (strcasecmp(inputTypeStr, "INPUT_PULLUP") == 0)
        return INPUT_PULLUP;
#if !defined(ESP8266)
    if (strcasecmp(inputTypeStr, "INPUT_PULLDOWN") == 0)
        return INPUT_PULLDOWN_16;
#endif
    return INPUT;
}
