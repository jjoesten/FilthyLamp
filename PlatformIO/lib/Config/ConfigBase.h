#pragma once

#include "RdJson.h"
#include <vector>
#include <functional>

typedef std::function<void()> ConfigChangeCallbackType;

class ConfigBase
{
protected:
    String _dataStrJSON;
    int _configMaxDataLen;

public:
    ConfigBase()
    {
        _configMaxDataLen = 0;
    }

    ConfigBase(int maxDataLen) :
        _configMaxDataLen(maxDataLen)
    {
    }

    ConfigBase(const char* configStr)
    {
        setConfigData(configStr);
    }

    ~ConfigBase()
    {}

    virtual const char* getConfigCStrPtr()
    {
        return _dataStrJSON.c_str();
    }

    virtual String& getConfigStr()
    {
        return _dataStrJSON;
    }

    virtual void setConfigData(const char *configJSONStr)
    {
        if (strlen(configJSONStr) == 0)
            _dataStrJSON = "{}";
        else
            _dataStrJSON = configJSONStr;
    }

    int getMaxLen()
    {
        return _configMaxDataLen;
    }

    virtual String getString(const char *dataPath, const char* defaultValue)
    {
        return RdJson::getString(dataPath, defaultValue, _dataStrJSON.c_str());
    }

    virtual long getLong(const char *dataPath, long defaultValue)
    {
        return RdJson::getLong(dataPath, defaultValue, _dataStrJSON.c_str());
    }

    virtual void clear()
    {}

    virtual bool setup()
    {
        return false;
    }

    virtual bool writeConfig()
    {
        return false;
    }

    virtual void registerChangeCallback(ConfigChangeCallbackType configChangeCallback)
    {}
};