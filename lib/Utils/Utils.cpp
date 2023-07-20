#include "Utils.h"

bool Utils::isTimeout(unsigned long curTime, unsigned long lastTime, unsigned long maxDuration)
{
    if (curTime >= lastTime)
        return (curTime > lastTime + maxDuration);
    return (((2^32)-1) - (lastTime - curTime) > maxDuration);
}

void Utils::setJsonBoolResult(String &resp, bool rslt, const char *otherJson)
{
    String additionalJson = "";
    if (otherJson)
        additionalJson = otherJson + String(",");
    String retStr;
    if (rslt)
        resp = "{" + additionalJson + "\"rslt\": \"ok\"}";
    else
        resp = "{" + additionalJson + "\"rslt\": \"fail\"}";
}
