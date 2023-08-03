#pragma once

#include <Arduino.h>
#include "ConfigBase.h"
#include "RestAPIEndpoints.h"

class AsyncWebServer;
class AsyncWebServerRequest;


class WebServer
{
public:
    AsyncWebServer* _pServer;
    bool _begun;
    bool _webServerEnabled;
    
    WebServer();
    ~WebServer();

    void setup(ConfigBase& hwConfig);
    void addEndpoints(RestAPIEndpoints &endpoints);
    void begin(bool accessControlAllowOriginAll);

    static String recreateReqUrl(AsyncWebServerRequest *request);
};