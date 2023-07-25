#include "SingleColorPattern.h"
#include "RdJson.h"

SingleColorPattern::SingleColorPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip) :
    PatternBase(pStrip)
{
}

SingleColorPattern::SingleColorPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip, RgbwColor initialColor) :
    PatternBase(pStrip), _pixelColor(initialColor) 
{
}

void SingleColorPattern::setup()
{
}

void SingleColorPattern::update()
{
    for (int i = 0; i < _pixelCount; i++)
        _pStrip->SetPixelColor(i, _pixelColor);
}

void SingleColorPattern::paramsChanged(String &params)
{
    Log.notice("SingleColorPattern.paramsChanged(%s)\n", params.c_str());
    // get the color param if it exits
    String colorStr = RdJson::getString("color", "", params.c_str());
    uint32_t colorHex = std::strtoul(colorStr.c_str(), 0, 16);
    HtmlColor htmlColor(colorHex);
    _pixelColor = RgbwColor(htmlColor);
}

void SingleColorPattern::setPixelColor()
{
}
