#include "RestAPISystem.h"
#include "RestAPIEndpoints.h"
#include "Utils.h"

static const char* MODULE_PREFIX = "RestAPISystem: ";

String RestAPISystem::_systemVersion;

RestAPISystem::RestAPISystem(WiFiManager &wifiManager, LEDStrip &ledStrip, const char *systemType, const char *systemVersion) :
    _wifiManager(wifiManager),
    _ledStrip(ledStrip)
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

    // System Reset
    endpoints.addEndpoint("reset", RestAPIEndpointDef::ENDPOINT_CALLBACK, RestAPIEndpointDef::ENDPOINT_GET,
                std::bind(&RestAPISystem::apiReset, this, std::placeholders::_1, std::placeholders::_2),
                "Reset system");

    // LED settings
    endpoints.addEndpoint("setled", RestAPIEndpointDef::ENDPOINT_CALLBACK, RestAPIEndpointDef::ENDPOINT_POST,
                std::bind(&RestAPISystem::apiSetLed, this, std::placeholders::_1, std::placeholders::_2),
                "Set LED Strip Settings", "application/json", NULL, true, NULL,
                std::bind(&RestAPISystem::apiSetLedBody, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4, std::placeholders::_5));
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

void RestAPISystem::apiReset(String &reqStr, String &respStr)
{
    Utils::setJsonBoolResult(respStr, true);

    _deviceRestartPending = true;
    _deviceRestartMs = millis();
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
