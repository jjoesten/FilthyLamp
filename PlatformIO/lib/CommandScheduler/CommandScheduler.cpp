#include "CommandScheduler.h"
#include "RestAPIEndpoints.h"

static const char* MODULE_PREFIX = "CommandScheduler: ";

CommandScheduler::CommandScheduler()
{
    _pDefaultConfig = NULL;
    _pConfig = NULL;
    _lastCheckForJobsMs = 0;
    _pEndpoints = NULL;
}

void CommandScheduler::setup(ConfigBase *pDefaultConfig, const char *configName, ConfigBase *pConfig, RestAPIEndpoints &endpoints)
{
    _pEndpoints = &endpoints;
    _pDefaultConfig = pDefaultConfig;
    _configName = configName;
    _pConfig = pConfig;
    if (_pDefaultConfig)
        _pDefaultConfig->registerChangeCallback(std::bind(&CommandScheduler::configChanged, this));
    if (_pConfig)
        _pConfig->registerChangeCallback(std::bind(&CommandScheduler::configChanged, this));

    applySetup();
}

void CommandScheduler::service()
{
    if (Utils::isTimeout(millis(), _lastCheckForJobsMs, TIME_BETWEEN_CHECKS_MS))
    {
        _lastCheckForJobsMs = millis();

        struct tm timeinfo;
        if (!getLocalTime(&timeinfo, 0))
        {
            Log.verbose("%sservice failed to get time\n", MODULE_PREFIX);
            return;
        }

        for (int i = 0; i < _jobs.size(); i++)
        {
            if (_jobs[i]._doneInLast24Hours)
                continue;

            if ((_jobs[i]._hour == timeinfo.tm_hour) && (_jobs[i]._minute == timeinfo.tm_min))
            {
                Log.trace("%sservice performing job at hour %d min %d cmd %s\n", MODULE_PREFIX, _jobs[i]._hour, _jobs[i]._minute, _jobs[i]._command.c_str());
                _jobs[i]._doneInLast24Hours = true;
                if (_pEndpoints)
                {
                    String retStr;
                    _pEndpoints->handleApiRequest(_jobs[i]._command.c_str(), retStr);
                }
            }
        }
    }
}

void CommandScheduler::getConfig(String &config)
{
    config = "{}";
    if (_pConfig)
        config = _pConfig->getConfigStr();
}

void CommandScheduler::setConfig(const char *configJson)
{
    if (_pConfig)
    {
        _pConfig->setConfigData(configJson);
        _pConfig->writeConfig();
        Log.trace("%ssetConfig %s\n", MODULE_PREFIX, _pConfig->getConfigCStrPtr());
    }
    applySetup();
}

void CommandScheduler::setConfig(uint8_t *pData, int len)
{
    if (!_pConfig)
        return;
    if (len >= _pConfig->getMaxLen())
        return;
    char* pTmp = new char[len + 1];
    if (!pTmp)
        return;
    memcpy(pTmp, pData, len);
    pTmp[len] = 0;
    setConfig(pTmp);
    delete[] pTmp;
}

void CommandScheduler::configChanged()
{
    Log.trace("%sConfig Changed\n", MODULE_PREFIX);
    applySetup();
}

void CommandScheduler::applySetup()
{
    if (!_pConfig || !_pDefaultConfig)
        return;

    ConfigBase defaultConfig(_pDefaultConfig->getString(_configName.c_str(), "").c_str());
    Log.notice("%sconfig(s) %s, %s\n", MODULE_PREFIX, defaultConfig.getConfigCStrPtr(), _pConfig->getConfigCStrPtr());

    _jobs.clear();

    for (int i = 0; i < 2; i++)
    {
        ConfigBase *pConfig = &defaultConfig;
        if (i == 1)
            pConfig = _pConfig;

        String jobsListJson = pConfig->getString("jobs", "[]");
        int numJobs = 0;
        if (RdJson::getType(numJobs, jobsListJson.c_str()) != JSMNR_ARRAY)
            return;

        for (int i = 0; i < numJobs; i++)
        {
            String jobsJson = RdJson::getString(("["+String(i)+"]").c_str(), "{}", jobsListJson.c_str());
            int hour = RdJson::getLong("hour", 0, jobsJson.c_str());
            int min = RdJson::getLong("minute", 0, jobsJson.c_str());
            String cmd = RdJson::getString("cmd", "", jobsJson.c_str());
            CommandSchedulerJob newJob(hour, min, cmd.c_str());

            _jobs.push_back(newJob);
            Log.notice("%sapplySetup hour:%d min:%d cmd:%s\n", MODULE_PREFIX, hour, min, cmd.c_str());
        }
    }
}
