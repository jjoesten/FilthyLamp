#include "WiFiManager.h"
#include "ConfigBase.h"
#include <ESP8266mDNS.h>
#include "Utils.h"
#include "LEDStrip.h"

static const char* MODULE_PREFIX = "WiFiManager: ";

LEDStrip *WiFiManager::_pLedStrip = NULL;

String WiFiManager::_hostname;

void WiFiManager::setup(ConfigBase &hwConfig, ConfigBase *pSysConfig, const char *defaultHostname, LEDStrip *pLedStrip)
{
    _wifiEnabled = hwConfig.getLong("wifiEnabled", 0) != 0;
    _pConfigBase = pSysConfig;
    _defaultHostname = defaultHostname;

    _pLedStrip = pLedStrip;
    
    _ssid = pSysConfig->getString("WiFiSSID", "");
    _password = pSysConfig->getString("WiFiPW", "");
    _hostname = pSysConfig->getString("WiFiHostname", _defaultHostname.c_str());

    // TODO: AP SSID needs a unique name
    _apssid = "FilthyLamp";

    if (_wifiEnabled)
    {
        WiFi.onEvent(wifiEventHandler);
        WiFi.mode(WIFI_STA);
    }
}

void WiFiManager::service()
{
    if (!_wifiEnabled)
        return;

    if (_deviceRestartPending)
    {
        if (Utils::isTimeout(millis(), _deviceRestartMs, DEVICE_RESTART_DELAY_MS))
        {
            _deviceRestartPending = false;
            ESP.restart();
        }
    }

    if (WiFi.status() != WL_CONNECTED)
    {
        if (Utils::isTimeout(millis(), _lastWifiBeginAttemptMs, _wifiFirstBeginDone ? TIME_BETWEEN_WIFI_BEGIN_ATTEMPT_MS : TIME_BEFORE_FIRST_BEGIN_MS))
        {
            if (_pLedStrip)
                _pLedStrip->setCode(1);

            Log.notice("%snotConn WiFi.begin SSID %s\n", MODULE_PREFIX, _ssid.c_str());
            WiFi.begin(_ssid.c_str(), _password.c_str());
            WiFi.setHostname(_hostname.c_str());
            _lastWifiBeginAttemptMs = millis();
            _wifiFirstBeginDone = true;            
        }
    }
}

void WiFiManager::toggleSoftAPMode()
{
    WiFiMode_t mode = WiFi.getMode();
    Log.notice("%stoggleSoftAPMode currentMode:%d\n", MODULE_PREFIX, mode);

    if (mode == WIFI_STA)
    {
        if (_pLedStrip)
            _pLedStrip->setCode(2);

        // Switch to AP mode
        // WiFi.mode(WIFI_AP);
        WiFi.softAP(_apssid);
    }
    else
    {
        // Back to STA mode
        WiFi.mode(WIFI_STA);
        WiFi.reconnect();
    }

    Log.notice("%sWiFi set to %d\n", MODULE_PREFIX, WiFi.getMode());
}

void WiFiManager::wifiEventHandler(WiFiEvent_t event)
{
    Log.trace("%sEvent %s\n", MODULE_PREFIX, getEventName(event));

    switch (event)
    {
        case WIFI_EVENT_STAMODE_GOT_IP:
            Log.notice("%sGotIP %s\n", MODULE_PREFIX, WiFi.localIP().toString().c_str());

            if (MDNS.begin(_hostname.c_str()))
                Log.notice("%smDNS responder started with hostname %s\n", MODULE_PREFIX, _hostname.c_str());
            else
            {
                Log.notice("%smDNS responder failed to start (hostname %s)\n", MODULE_PREFIX, _hostname.c_str());
                break;
            }

            MDNS.addService("http", "tcp", 80);

            if (_pLedStrip)
                _pLedStrip->setCode(0);
            break;
        case WIFI_EVENT_STAMODE_DISCONNECTED:
            Log.notice("%sDisconnected\n", MODULE_PREFIX);

            if (_pLedStrip)
                _pLedStrip->setCode(1);
            
            WiFi.reconnect();            
            break;
        default:
            break;
    }
}

const char* WiFiManager::getEventName(WiFiEvent_t event)
{
    static const char* sysEventNames [] {
    "WIFI_EVENT_STAMODE_CONNECTED",
    "WIFI_EVENT_STAMODE_DISCONNECTED",
    "WIFI_EVENT_STAMODE_AUTHMODE_CHANGE",
    "WIFI_EVENT_STAMODE_GOT_IP",
    "WIFI_EVENT_STAMODE_DHCP_TIMEOUT",
    "WIFI_EVENT_SOFTAPMODE_STACONNECTED",
    "WIFI_EVENT_SOFTAPMODE_STADISCONNECTED",
    "WIFI_EVENT_SOFTAPMODE_PROBEREQRECVED",
    "WIFI_EVENT_MODE_CHANGE",
    "WIFI_EVENT_SOFTAPMODE_DISTRIBUTE_STA_IP",
    "WIFI_EVENT_MAX",
    "WIFI_EVENT_ANY"
    };

    if (event < 0 || event > 12)
    {
        return "UNKNOWN";
    }
    return sysEventNames[event];
}

bool WiFiManager::isConnected()
{
    return (WiFi.status() == WL_CONNECTED);
}

void WiFiManager::setCredentials(String &ssid, String &pw, String &hostname, bool reset)
{
    _ssid = ssid;
    _password = pw;
    if (hostname.length() == 0)
        Log.trace("%shostname not set, staying with %s\n", MODULE_PREFIX, _hostname.c_str());
    else
        _hostname = hostname;

    if (_pConfigBase)
    {
        _pConfigBase->setConfigData(formConfigStr().c_str());
        _pConfigBase->writeConfig();
    }

    if (reset)
    {
        Log.trace("%ssetCredentials ... reset pending\n", MODULE_PREFIX);
        _deviceRestartPending = true;
        _deviceRestartMs = millis();
    }
}

void WiFiManager::clearCredentials()
{
    _ssid = "";
    _password = "";
    _hostname = _defaultHostname;

    if (_pConfigBase)
    {
        _pConfigBase->setConfigData(formConfigStr().c_str());
        _pConfigBase->writeConfig();
    }
}

String WiFiManager::formConfigStr()
{
    return "{\"WiFiSSID\":\"" + _ssid + "\",\"WiFiPW\":\"" + _password + "\",\"WiFiHostname\":\"" + _hostname + "\"}";
}
