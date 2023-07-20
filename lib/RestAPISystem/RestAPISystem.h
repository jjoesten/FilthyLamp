#pragma once

#include <Arduino.h>
#include <WiFiManager.h>
#include "RestAPIEndpoints.h"

class RestAPISystem
{
private:
    bool _deviceRestartPending;
    unsigned long _deviceRestartMs;
    static const int DEVICE_RESTART_DELAY_MS = 1000;
    
    WiFiManager& _wifiManager;
    String _systemType;
    static String _systemVersion;

public:
    RestAPISystem(WiFiManager& wifiManager, const char* systemType, const char* systemVersion);

    void setup(RestAPIEndpoints &endpoints);
    void service();

    // API Endpoint methods
    void apiWifiSet(String &reqStr, String &respStr);

    void apiReset(String &reqStr, String &respStr);
};