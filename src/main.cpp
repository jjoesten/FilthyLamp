#define SYSTEM_TYPE_NAME "FilthyLamp"
const char* systemType = "FilthyLamp";
const char* systemVersion = "0.1";
const char* buildDate = __DATE__;
const char* buildTime = __TIME__;

#include <Arduino.h>
#include <ArduinoLog.h>
#include <ESP8266WiFi.h>

// Config
#include "ConfigNVS.h"

// WiFi Manager
#include "WifiManager.h"
WiFiManager wifiManager;

// Rest API Endpoints
#include "RestAPIEndpoints.h"
RestAPIEndpoints restAPIEndpoints;

// Hardware config string
static const char *hwConfigJSON = {
    "{"
    "\"unitName\":" SYSTEM_TYPE_NAME ","
    "\"wifiEnabled\":1,"
    "\"webServerEnabled\":1,"
    "\"webServerPort\":80,"
    "\"OTAUpdate\":{\"enabled\":1,\"directOk\":1},"
    "\"serialConsole\":{\"portNum\":0},"
    "\"commandSerial\":{\"portNum\":-1,\"baudRate\":115200},"
    "\"defaultLampType\":\"FilthyStick\""
    "}"
};

// Config for hardware
ConfigBase hwConfig(hwConfigJSON);

// Config for WiFi
ConfigNVS wifiConfig("wifi", 100);

// Serial Console
#include "SerialConsole.h"
SerialConsole serialConsole;

// Rest API System
#include "RestAPISystem.h"
RestAPISystem restAPISystem(wifiManager, systemType, systemVersion);


void setup() 
{
    Serial.begin(115200);
    Log.begin(LOG_LEVEL_TRACE, &Serial);

    Log.notice("%s %s (build %s %s)\n", systemType, systemVersion, buildDate, buildTime);

    // WiFi Config
    wifiConfig.setup();

    // WiFi Manager
    wifiManager.setup(hwConfig, &wifiConfig, systemType);

    // Serial Console
    serialConsole.setup(hwConfig, restAPIEndpoints);


    // Rest API endpoints
    restAPISystem.setup(restAPIEndpoints);
}

void loop() 
{

    // WiFi Manager
    wifiManager.service();

    // Web Server

    // System API
    restAPISystem.service();

    // Serial Console
    serialConsole.service();
}
