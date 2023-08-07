#pragma once

#include <Arduino.h>
#include "Utils.h"
#include "ConfigBase.h"

class RestAPIEndpoints;

class CommandSchedulerJob
{
public:
    int _hour;
    int _minute;
    bool _doneInLast24Hours;
    String _command;

public:
    CommandSchedulerJob()
    {
        _hour = 0;
        _minute = 0;
        _doneInLast24Hours = false;
    }
    CommandSchedulerJob(const CommandSchedulerJob& other)
    {
        _hour = other._hour;
        _minute = other._minute;
        _doneInLast24Hours = other._doneInLast24Hours;
        _command = other._command;
    }
    CommandSchedulerJob(int hour, int minute, const char* command)
    {
        _hour = hour;
        _minute = minute;
        _command = command;
        _doneInLast24Hours = false;
    }
};

class CommandScheduler
{
private:
    std::vector<CommandSchedulerJob> _jobs;

    uint32_t _lastCheckForJobsMs;
    static const int TIME_BETWEEN_CHECKS_MS = 1000;

    ConfigBase* _pDefaultConfig;
    ConfigBase* _pConfig;
    String _configName;

    RestAPIEndpoints* _pEndpoints;

public:
    CommandScheduler();
    void setup(ConfigBase* pDefaultConfig, const char* configName, ConfigBase* pConfig, RestAPIEndpoints &endpoints);
    void service();

    void getConfig(String& config);
    void setConfig(const char* configJson);
    void setConfig(uint8_t* pData, int len);

private:
    void configChanged();
    void applySetup();
};