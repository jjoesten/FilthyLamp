#pragma once

#include <NeoPixelBusLg.h>

class PatternBase
{
public:
    PatternBase(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip);
    ~PatternBase();
    virtual void setup() = 0;
    virtual void update() = 0;
    virtual void paramsChanged(String& params);

protected:
    NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *_pStrip;

    uint16_t _pixelCount = 0;
};