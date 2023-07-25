#pragma once

#include "PatternBase.h"
#include <vector>

class SingleColorPattern : public PatternBase
{
public:
    SingleColorPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip);
    SingleColorPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip, RgbwColor initialColor);

    void setup();
    void update();

    void paramsChanged(String& params);

    void setPixelColor();

private:
    RgbwColor _pixelColor = RgbwColor(0,0,0,255);
};