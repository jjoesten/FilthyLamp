#include "SingleColorPattern.h"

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
