#define SYSTEM_TYPE_NAME "FilthyLamp"
const char* systemType = "FilthyLamp";
const char* systemVersion = "0.1";
const char* buildDate = __DATE__;
const char* buildTime = __TIME__;

#include <Arduino.h>
#include <ArduinoLog.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DNSServer.h>

// Config
#include "ConfigNVS.h"

// WiFi Manager
#include "BfWifiManager.h"
BfWiFiManager wifiManager;

// Rest API Endpoints
#include "RestAPIEndpoints.h"
RestAPIEndpoints restAPIEndpoints;

// Web Server
#include "WebServer.h"
WebServer webServer;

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
    "\"defaultLampType\":\"DIYHue Singe Floor Lamp\""
    "}"
};

// Config for hardware
ConfigBase hwConfig(hwConfigJSON);

// Config for lamp
ConfigNVS lampConfig("lamp", 2000);

// Config for WiFi
ConfigNVS wifiConfig("wifi", 100);

// CommandScheduler
ConfigNVS cmdSchedConfig("cmdSched", 500);
#include "CommandScheduler.h"
CommandScheduler commandScheduler;

// Serial Console
#include "SerialConsole.h"
SerialConsole serialConsole;

// Led Strip
ConfigNVS ledStripConfig("ledStrip", 500);
#include "LEDStrip.h"
LEDStrip ledStrip(ledStripConfig);

// Button Manager
#include "ButtonManger.h"
ButtonManager buttonManager(wifiManager, ledStrip);

// Rest API System
#include "RestAPISystem.h"
RestAPISystem restAPISystem(hwConfig, lampConfig, wifiManager, ledStrip, commandScheduler, systemType, systemVersion);

void setup() 
{
    Serial.begin(115200);
    Log.begin(LOG_LEVEL_TRACE, &Serial);

    Log.notice("%s %s (build %s %s)\n", systemType, systemVersion, buildDate, buildTime);

    // Lamp Config
    lampConfig.setup();

    // LED strip
    ledStripConfig.setup();
    ledStrip.setup(&lampConfig, "lampConfig/ledStrip");

    // Command Scheduler
    commandScheduler.setup(&lampConfig, "cmdSched", &cmdSchedConfig, restAPIEndpoints);

    // WiFi Config
    wifiConfig.setup();

    // WiFi Manager
    wifiManager.setup(hwConfig, &wifiConfig, systemType, &ledStrip);

    // Button Manager
    buttonManager.setup(&lampConfig, "lampConfig/button");

    // Serial Console
    serialConsole.setup(hwConfig, restAPIEndpoints);

    // Rest API endpoints
    restAPISystem.setup(restAPIEndpoints);

    // Web Server
    webServer.setup(hwConfig);
    webServer.addEndpoints(restAPIEndpoints);    

    // Reconfigure system
    restAPISystem.reconfigure();
}

void loop() 
{

    // WiFi Manager
    wifiManager.service();

    // Web Server
    if (wifiManager.isConnected())
        webServer.begin(true);

    // Button Mangager
    buttonManager.service();

    // System API
    restAPISystem.service();

    // Serial Console
    serialConsole.service();

    // Command Scheduler
    commandScheduler.service();

    // LED Strip
    ledStrip.service();
}
