#pragma once

#include "RdJson.h"

class LampConfigurations
{
public:
    static const char *_lampConfigs[];
    static const int _numLampConfigs;

    static const char *getConfig(const char *lampTypeName)
    {
        Log.notice("LampConfigurations: Requesting %s, there are %d default types\n", lampTypeName, _numLampConfigs);

        for (int configIdx = 0; configIdx < _numLampConfigs; configIdx++)
        {
            String lampType = RdJson::getString("lampType", "", _lampConfigs[configIdx]);
            Log.verbose("LampConfigurations: Testing %s against %s\n", lampType.c_str(), lampTypeName);
            if (lampType.equals(lampTypeName))
            {
                Log.trace("LampConfigurations: Config for %s found\n", lampTypeName);
                Log.trace("LampConfigurations: config str %s\n", _lampConfigs[configIdx]);
                return _lampConfigs[configIdx];
            }
        }
        Log.trace("LampConfigurations: Config for %s not found\n", lampTypeName);
        return "{}";
    }

    static const void getLampTypes(String &retStr)
    {
        retStr = "[";
        for (int configIdx = 0; configIdx < _numLampConfigs; configIdx++)
        {
            String lampType = RdJson::getString("lampType", "", _lampConfigs[configIdx]);
            if (configIdx != 0)
                retStr += ",";
            retStr += "\"" + lampType + "\"";
        }
        retStr += "]";
    }

    static void getNthLampTypeName(int n, String& lampTypeName)
    {
        if ((n < 0) || (n > _numLampConfigs))
            lampTypeName = "";
        lampTypeName = RdJson::getString("lampType", "", _lampConfigs[n]);
    }
};