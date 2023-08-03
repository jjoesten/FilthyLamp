#pragma once

#include <Arduino.h>
#include "ESP8266WiFi.h"
#include <WiFiManager.h>

class ConfigBase;
class LEDStrip;

class BfWiFiManager
{
private:
    WiFiManager wm;

    bool _wifiEnabled;
    String _ssid;
    String _password;
    static String _hostname;
    String _defaultHostname;

    static LEDStrip* _pLedStrip;

    unsigned long _lastWifiBeginAttemptMs;
    bool _wifiFirstBeginDone;
    static constexpr unsigned long TIME_BETWEEN_WIFI_BEGIN_ATTEMPT_MS = 60000;
    static constexpr unsigned long TIME_BEFORE_FIRST_BEGIN_MS = 2000;

    ConfigBase* _pConfigBase;

    // Reset
    bool _deviceRestartPending;
    unsigned long _deviceRestartMs;
    static const int DEVICE_RESTART_DELAY_MS = 1000;
    
public:
    BfWiFiManager()
    {
        _wifiEnabled = false;
        _pConfigBase = NULL;
        _pLedStrip = NULL;
    }

    void setup(ConfigBase& hwConfig, ConfigBase *pSysConfig, const char *defaultHostname, LEDStrip *pLedStrip);
    void service();

    void startConfigPortal();

    bool isConnected();

    static void wifiEventHandler(WiFiEvent_t event);
    static const char* getEventName(WiFiEvent_t event);

    String formConfigStr();

    void setCredentials(String &ssid, String &pw, String &hostname, bool reset);
    void clearCredentials();
};