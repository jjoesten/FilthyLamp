#pragma once

#include <Arduino.h>

class Utils
{
public:
    static bool isTimeout(unsigned long curTime, unsigned long lastTime, unsigned long maxDuration);

    static void setJsonBoolResult(String& resp, bool rslt, const char* otherJson = NULL);
};