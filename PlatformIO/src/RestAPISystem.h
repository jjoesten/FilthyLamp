#pragma once

#include <Arduino.h>
#include <BfWiFiManager.h>
#include "RestAPIEndpoints.h"
#include "LEDStrip.h"
#include "LampConfigurations.h"
#include "CommandScheduler.h"

class RestAPISystem
{
private:
    bool _deviceRestartPending;
    unsigned long _deviceRestartMs;
    static const int DEVICE_RESTART_DELAY_MS = 1000;
    
    ConfigBase& _systemConfig;
    ConfigBase& _lampConfig;
    BfWiFiManager& _wifiManager;
    CommandScheduler& _commandScheduler;
    LEDStrip& _ledStrip;
    String _systemType;
    static String _systemVersion;

public:
    RestAPISystem(ConfigBase& mainConfig, ConfigBase& lampConfig, BfWiFiManager& wifiManager, LEDStrip &ledStrip, CommandScheduler &commandScheduler, const char* systemType, const char* systemVersion);

    void setup(RestAPIEndpoints &endpoints);
    void service();

    // API Endpoint methods
    void apiWifiSet(String &reqStr, String &respStr);
    void apiWifiClear(String &reqStr, String &respStr);

    void apiReset(String &reqStr, String &respStr);

    void apiGetLampTypes(String &reqStr, String &respStr);
    void apiLampConfig(String &reqStr, String &respStr);

    void apiGetSettings(String &reqStr, String &respStr);
    void apiPostSettings(String &reqStr, String &respStr);
    void apiPostSettingsBody(String& reqStr, uint8_t *pData, size_t len, size_t index, size_t total);

    void apiSetLed(String &reqStr, String &respStr);
    void apiSetLedBody(String &reqStr, uint8_t *pData, size_t len, size_t index, size_t total);

    void apiCmdScheduleGetConfig(String &reqStr, String& respStr);
    void apiPostCmdSchedule(String &reqStr, String &respStr);
    void apiPostCmdScheduleBody(String &reqStr, uint8_t *pData, size_t len, size_t index, size_t total);

    void reconfigure();
};