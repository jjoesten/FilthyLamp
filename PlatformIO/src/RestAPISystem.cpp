#include "RestAPISystem.h"
#include "RestAPIEndpoints.h"
#include "Utils.h"

static const char* MODULE_PREFIX = "RestAPISystem: ";

String RestAPISystem::_systemVersion;

RestAPISystem::RestAPISystem(ConfigBase& mainConfig, ConfigBase &lampConfig, BfWiFiManager &wifiManager, LEDStrip &ledStrip, CommandScheduler &commandScheduler, const char *systemType, const char *systemVersion) :
    _systemConfig(mainConfig),
    _lampConfig(lampConfig),
    _wifiManager(wifiManager),
    _ledStrip(ledStrip),
    _commandScheduler(commandScheduler)
{
    _deviceRestartPending = false;
    _deviceRestartMs = 0;
    _systemType = systemType;
    _systemVersion = systemVersion;
}

void RestAPISystem::setup(RestAPIEndpoints &endpoints)
{
    // WiFi setup (/w/ssid/password/hostname)
    endpoints.addEndpoint("w", RestAPIEndpointDef::ENDPOINT_CALLBACK, RestAPIEndpointDef::ENDPOINT_GET,
                std::bind(&RestAPISystem::apiWifiSet, this, std::placeholders::_1, std::placeholders::_2),
                "Setup WiFi SSID/password/hostname");

    // Clear WiFi Settings
    endpoints.addEndpoint("wc", RestAPIEndpointDef::ENDPOINT_CALLBACK, RestAPIEndpointDef::ENDPOINT_GET,
                std::bind(&RestAPISystem::apiWifiClear, this, std::placeholders::_1, std::placeholders::_2),
                "Clear WiFi Settings");

    // System Reset
    endpoints.addEndpoint("reset", RestAPIEndpointDef::ENDPOINT_CALLBACK, RestAPIEndpointDef::ENDPOINT_GET,
                std::bind(&RestAPISystem::apiReset, this, std::placeholders::_1, std::placeholders::_2),
                "Reset system");

    // Set LED settings
    endpoints.addEndpoint("setled", RestAPIEndpointDef::ENDPOINT_CALLBACK, RestAPIEndpointDef::ENDPOINT_POST,
                std::bind(&RestAPISystem::apiSetLed, this, std::placeholders::_1, std::placeholders::_2),
                "Set LED Strip Settings", "application/json", NULL, true, NULL,
                std::bind(&RestAPISystem::apiSetLedBody, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4, std::placeholders::_5));

    // Get list of pre built lamp types from LampConfigurations class
    endpoints.addEndpoint("getLampTypes", RestAPIEndpointDef::ENDPOINT_CALLBACK, RestAPIEndpointDef::ENDPOINT_GET,
                std::bind(&RestAPISystem::apiGetLampTypes, this, std::placeholders::_1, std::placeholders::_2),
                "Get lamp types");

    // Get specific lamp type config JSON from LampConfiguration class
    endpoints.addEndpoint("getLampConfig", RestAPIEndpointDef::ENDPOINT_CALLBACK, RestAPIEndpointDef::ENDPOINT_GET,
                std::bind(&RestAPISystem::apiLampConfig, this, std::placeholders::_1, std::placeholders::_2),
                "Get config for a lamp type");

    // Get lamp configuration applied to the controller
    endpoints.addEndpoint("getSettings", RestAPIEndpointDef::ENDPOINT_CALLBACK, RestAPIEndpointDef::ENDPOINT_GET,
                std::bind(&RestAPISystem::apiGetSettings, this, std::placeholders::_1, std::placeholders::_2),
                "Get settings applied to lamp controller");

    // Set lamp configuration JSON to to the controller
    endpoints.addEndpoint("postSettings", RestAPIEndpointDef::ENDPOINT_CALLBACK, RestAPIEndpointDef::ENDPOINT_POST,
                std::bind(&RestAPISystem::apiPostSettings, this, std::placeholders::_1, std::placeholders::_2),
                "Apply settings to lamp controller", "application/json", NULL, true, NULL,
                std::bind(&RestAPISystem::apiPostSettingsBody, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4, std::placeholders::_5));

    // Get Command Scheduler JSON
    endpoints.addEndpoint("cmdScheduleGet", RestAPIEndpointDef::ENDPOINT_CALLBACK, RestAPIEndpointDef::ENDPOINT_GET,
                std::bind(&RestAPISystem::apiCmdScheduleGetConfig, this, std::placeholders::_1, std::placeholders::_2),
                "Get Command Scheduler config");
    endpoints.addEndpoint("cmdScheduleSet", RestAPIEndpointDef::ENDPOINT_CALLBACK, RestAPIEndpointDef::ENDPOINT_POST,
                std::bind(&RestAPISystem::apiPostCmdSchedule, this, std::placeholders::_1, std::placeholders::_2),
                "Set Command Scheduler config", "application/json", NULL, true, NULL,
                    std::bind(&RestAPISystem::apiPostCmdScheduleBody, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4, std::placeholders::_5));
    
}

void RestAPISystem::service()
{
    // Check for restart request
    if (_deviceRestartPending)
    {
        if (Utils::isTimeout(millis(), _deviceRestartMs, DEVICE_RESTART_DELAY_MS))
        {
            _deviceRestartPending = false;
            ESP.restart();
        }
    }

    // TODO: Check for pending update
}

void RestAPISystem::apiWifiSet(String &reqStr, String &respStr)
{
    bool rslt = false;

    String ssid = RestAPIEndpoints::getNthArgStr(reqStr.c_str(), 1);
    Log.trace("%sWiFi SSID %s\n", MODULE_PREFIX, ssid.c_str());

    String pw = RestAPIEndpoints::getNthArgStr(reqStr.c_str(), 2);
    Log.trace("%sWiFi PW %s\n", MODULE_PREFIX, pw.c_str());

    String hostname = RestAPIEndpoints::getNthArgStr(reqStr.c_str(), 3);
    Log.trace("%sWiFi hostname %s\n", MODULE_PREFIX, hostname.c_str());

    if (ssid.length() != 0 && pw.length() != 0)
    {
        Log.notice("%sWiFi credentials set SSID %s hostname %s\n", MODULE_PREFIX, ssid.c_str(), hostname.c_str());
        _wifiManager.setCredentials(ssid, pw, hostname, true);
        rslt = true;
    }
    Utils::setJsonBoolResult(respStr, rslt);
}

void RestAPISystem::apiWifiClear(String &reqStr, String &respStr)
{
    _wifiManager.clearCredentials();
    Log.notice("%sCleared WiFi Credentials\n", MODULE_PREFIX);
    Utils::setJsonBoolResult(respStr, true);
}

void RestAPISystem::apiReset(String &reqStr, String &respStr)
{
    Utils::setJsonBoolResult(respStr, true);

    _deviceRestartPending = true;
    _deviceRestartMs = millis();
}

void RestAPISystem::apiGetLampTypes(String &reqStr, String &respStr)
{
    Log.notice("%sGetLampTypes\n", MODULE_PREFIX);
    LampConfigurations::getLampTypes(respStr);
}

void RestAPISystem::apiLampConfig(String &reqStr, String &respStr)
{
    Log.notice("%sLampConfig\n", MODULE_PREFIX);
    String lampName = RestAPIEndpoints::getNthArgStr(reqStr.c_str(), 1);
    respStr = LampConfigurations::getConfig(lampName.c_str());
}

void RestAPISystem::apiGetSettings(String &reqStr, String &respStr)
{
    Log.verbose("%sGetSettings %s\n", MODULE_PREFIX, respStr.c_str());
    respStr = _lampConfig.getConfigStr();
}

void RestAPISystem::apiPostSettings(String &reqStr, String &respStr)
{
    Log.notice("%sPostSettings %s\n", MODULE_PREFIX, reqStr.c_str());
    Utils::setJsonBoolResult(respStr, true);
}

void RestAPISystem::apiPostSettingsBody(String &reqStr, uint8_t *pData, size_t len, size_t index, size_t total)
{
    Log.notice("%sPostSettingsBody len %d\n", MODULE_PREFIX, len);
    
    // Check sensible length
    if ((int)len + 10 > _lampConfig.getMaxLen())
        return;

    char* pTmp = new char[len + 1];
    if (!pTmp)
        return;

    memcpy(pTmp, pData, len);
    pTmp[len] = 0;
    _lampConfig.setConfigData(pTmp);
    delete[] pTmp;

    reconfigure();

    _lampConfig.writeConfig();
}

void RestAPISystem::reconfigure()
{
    String configData = _lampConfig.getConfigStr();

    // See if lampConfig is present in the config data
    String lampConfigStr = RdJson::getString("/lampConfig", "",  configData.c_str());
    if (lampConfigStr.length() <= 0)
    {
        Log.notice("%sNo lampConfig found - defaulting\n", MODULE_PREFIX);
        // Check if a lampType is specified in the config
        String lampType = RdJson::getString("/lampType", "", configData.c_str());
        if (lampType.length() <= 0)
            // If not see if there is a default lamp type
            lampType = RdJson::getString("/defaultLampType", "", _systemConfig.getConfigCStrPtr());
        if (lampType.length() <= 0)
            // Just use first type
            LampConfigurations::getNthLampTypeName(0, lampType);
        // Set the default lamp
        lampConfigStr = LampConfigurations::getConfig(lampType.c_str());
    }
}

void RestAPISystem::apiSetLed(String &reqStr, String &respStr)
{
    Log.notice("%sSetLed %s\n", MODULE_PREFIX, reqStr.c_str());
    Utils::setJsonBoolResult(respStr, true);
}

void RestAPISystem::apiSetLedBody(String &reqStr, uint8_t *pData, size_t len, size_t index, size_t total)
{
    Log.notice("%sSetLedBody len %d, %s\n", MODULE_PREFIX, len, reqStr.c_str());
    _ledStrip.updateLedFromConfig(pData, len);
}

void RestAPISystem::apiCmdScheduleGetConfig(String &reqStr, String &respStr)
{
    String configStr;
    _commandScheduler.getConfig(configStr);
    Utils::setJsonBoolResult(respStr, true, configStr.c_str());
}

void RestAPISystem::apiPostCmdSchedule(String &reqStr, String &respStr)
{
    Log.notice("%sPostCmdSchedule %s\n", MODULE_PREFIX, reqStr.c_str());
    Utils::setJsonBoolResult(respStr, true);
}

void RestAPISystem::apiPostCmdScheduleBody(String &reqStr, uint8_t *pData, size_t len, size_t index, size_t total)
{
    Log.notice("%sPostCmdScheduleBody %s\n", MODULE_PREFIX, reqStr.c_str());
    _commandScheduler.setConfig(pData, len);
}
