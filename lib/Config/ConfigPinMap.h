#pragma once

#include <Arduino.h>

class ConfigPinMap
{
public:
    static const char* _pinMapOtherStr[];
    static int _pinMapOtherPin[];
    static int _pinMapOtherLen;
    static int _pinMapD[];
    static int _pinMapDLen;
    static int _pinMapA[];
    static int _pinMapALen;

    static int getPinFromName(const char *pinName);

    static int getInputType(const char *inputTypeStr);
};