#include <WebServer.h>
#include "ESPAsyncTCP.h"
#include <ESPAsyncWebServer.h>
#include "RestAPIEndpoints.h"

static const char* MODULE_PREFIX = "WebServer: ";

WebServer::WebServer()
{
    _pServer = NULL;
    _begun = false;
    _webServerEnabled = false;
}

WebServer::~WebServer()
{
    if (_pServer)
        delete _pServer;
}

void WebServer::setup(ConfigBase& hwConfig)
{
    _webServerEnabled = hwConfig.getLong("webServerEnabled", 0) != 0;

    if (_webServerEnabled)
    {
        int port = hwConfig.getLong("webServerPort", 80);
        _pServer = new AsyncWebServer(port);
    }
}

void WebServer::addEndpoints(RestAPIEndpoints &endpoints)
{
    if (!_pServer)
        return;

    int numEndpoints = endpoints.getNumEndpoints();

    for (int i = 0; i < numEndpoints; i++)
    {
        RestAPIEndpointDef *pEndpoint = endpoints.getNthEndpoint(i);
        if (!pEndpoint)
            continue;

        int webMethod = HTTP_GET;
        switch (pEndpoint->_endpointMethod)
        {
            case RestAPIEndpointDef::ENDPOINT_PUT:
                webMethod = HTTP_PUT;
                break;
            case RestAPIEndpointDef::ENDPOINT_POST:
                webMethod = HTTP_POST;
                break;
            case RestAPIEndpointDef::ENDPOINT_DELETE:
                webMethod = HTTP_DELETE;
                break;
            default:
                webMethod = HTTP_GET;
                break;
        }

        Log.trace("%sAdding API %s type %s\n", MODULE_PREFIX, pEndpoint->_endpointStr.c_str(), endpoints.getEndpointTypeStr(pEndpoint->_endpointType));

        _pServer->on(("/" + pEndpoint->_endpointStr).c_str(), webMethod,
            // Handler for main request URL
            [pEndpoint](AsyncWebServerRequest *request)
            {
                // default response
                String respStr("{ \"rslt\": \"unknown\" }");

                // take action
                if (pEndpoint->_endpointType == RestAPIEndpointDef::ENDPOINT_CALLBACK)
                {
                    String reqUrl = recreateReqUrl(request);
                    Log.verbose("%scalling %s url %s\n", MODULE_PREFIX, pEndpoint->_endpointStr.c_str(), request->url().c_str());
                    pEndpoint->callback(reqUrl, respStr);
                }
                else
                {
                    Log.trace("%sUnknown type %s url %s\n", MODULE_PREFIX, pEndpoint->_endpointStr.c_str(), request->url().c_str());
                }
                request->send(200, "application/json", respStr.c_str());
            },
            // Handler for upload
            [pEndpoint](AsyncWebServerRequest *request, String filename, size_t index, uint8_t *data, size_t len, bool finalBlock)
            {
                String reqUrl = recreateReqUrl(request);
                pEndpoint->callbackUpload(reqUrl, filename, request ? request->contentLength() : 0, index, data, len, finalBlock);
            },
            // Handler for body
            [pEndpoint](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
            {
                String reqUrl = recreateReqUrl(request);
                pEndpoint->callbackBody(reqUrl, data, len, index, total);
            }
        );
    }
}

void WebServer::begin(bool accessControlAllowOriginAll)
{
    if (_pServer && !_begun)
    {
        if (accessControlAllowOriginAll)
            DefaultHeaders::Instance().addHeader("Access-Control-Allow-Origin", "");
        _pServer->begin();
        _begun = true;
        Log.notice("%sbegun\n", MODULE_PREFIX);
    }
}

String WebServer::recreateReqUrl(AsyncWebServerRequest *request)
{
    String reqUrl = request->url();
    int numArgs = request->args();
    for (int i = 0; i < numArgs; i++)
    {
        if (i == 0)
            reqUrl += "?";
        else
            reqUrl += "&";
        reqUrl = reqUrl + request->argName(i) + "=" + request->arg(i);
    }
    return reqUrl;
}
