#pragma once

#include "ConfigBase.h"
#include <Preferences.h>

class ConfigNVS : public ConfigBase
{
private:
    int _configMaxDataLen;
    String _configNamespace;
    Preferences _preferences;
    
    // List of callbacks on change of config
    std::vector<ConfigChangeCallbackType> _configChangeCallbacks;

    void registerChangeCallback(ConfigChangeCallbackType configChangeCallback);

public:
    ConfigNVS(const char *configNamespace, int configMaxLen);
    ~ConfigNVS();

    void clear();
    bool setup();
    bool writeConfig();
};