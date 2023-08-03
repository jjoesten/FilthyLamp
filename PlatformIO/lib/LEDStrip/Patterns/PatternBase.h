#pragma once

#include <NeoPixelBusLg.h>

class PatternBase
{
public:
    PatternBase(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip);
    virtual ~PatternBase();
    virtual void setup() = 0;
    virtual void update() = 0;
    virtual void paramsChanged(String& params);

    virtual String getName();
    virtual bool isAnimating();

    virtual void pause();
    virtual bool isPaused();

protected:
    NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *_pStrip;

    uint16_t _pixelCount = 0;

    String _patternName = "";
};