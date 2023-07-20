#include "ConfigNVS.h"

static const char* MODULE_PREFIX = "ConfigNVS: ";

ConfigNVS::ConfigNVS(const char *configNamespace, int configMaxLen) : ConfigBase(configMaxLen)
{
    _configNamespace = configNamespace;
}

ConfigNVS::~ConfigNVS()
{}

void ConfigNVS::clear()
{
    _preferences.begin(_configNamespace.c_str(), false);

    _preferences.clear();

    _preferences.end();

    ConfigBase::clear();

    setConfigData("");
}

bool ConfigNVS::setup()
{
    ConfigBase::setup();

    Log.trace("%sConfig %s ...\n", MODULE_PREFIX, _configNamespace.c_str());

    // Open prefs read only
    _preferences.begin(_configNamespace.c_str(), true);

    // Get config string
    String configData = _preferences.getString("JSON", "{}");
    setConfigData(configData.c_str());
    Log.trace("%sConfig %s read: len(%d) %s maxlen %d\n", MODULE_PREFIX, _configNamespace.c_str(), configData.length(), configData.c_str(), ConfigBase::getMaxLen());

    _preferences.end();

    return true;
}

bool ConfigNVS::writeConfig()
{
    if (_dataStrJSON.length() >= _configMaxDataLen)
        _dataStrJSON = _dataStrJSON.substring(0, _configMaxDataLen-1);
    Log.trace("%sWriting %s configLen: %d\n", MODULE_PREFIX, _configNamespace.c_str(), _dataStrJSON.length());

    // Open prefs writable
    _preferences.begin(_configNamespace.c_str(), false);

    // Set config string
    int numPut = _preferences.putString("JSON", _dataStrJSON.c_str());
    if (numPut != _dataStrJSON.length())
        Log.trace("%sFailed %s write - written = %d\n", MODULE_PREFIX, _configNamespace.c_str(), numPut);
    else
        Log.trace("%sWrite OK %s written = %d\n", MODULE_PREFIX, _configNamespace.c_str(), numPut);

    _preferences.end();

    // Call change callbacks
    for (int i = 0; i < _configChangeCallbacks.size(); i++)
        if (_configChangeCallbacks[i])
            (_configChangeCallbacks[i])();

    return true;
}

void ConfigNVS::registerChangeCallback(ConfigChangeCallbackType configChangeCallback)
{
    if (configChangeCallback)
        _configChangeCallbacks.push_back(configChangeCallback);
}