#pragma once

#include <Arduino.h>
#include <WiFiManager.h>
#include "RestAPIEndpoints.h"
#include "LEDStrip.h"

class RestAPISystem
{
private:
    bool _deviceRestartPending;
    unsigned long _deviceRestartMs;
    static const int DEVICE_RESTART_DELAY_MS = 1000;
    
    WiFiManager& _wifiManager;
    LEDStrip& _ledStrip;
    String _systemType;
    static String _systemVersion;

public:
    RestAPISystem(WiFiManager& wifiManager, LEDStrip &ledStrip, const char* systemType, const char* systemVersion);

    void setup(RestAPIEndpoints &endpoints);
    void service();

    // API Endpoint methods
    void apiWifiSet(String &reqStr, String &respStr);

    void apiReset(String &reqStr, String &respStr);

    void apiSetLed(String &reqStr, String &respStr);
    void apiSetLedBody(String &reqStr, uint8_t *pData, size_t len, size_t index, size_t total);
};