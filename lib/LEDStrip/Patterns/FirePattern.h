#pragma once

#include "PatternBase.h"
#include <NeoPixelAnimator.h>

class FirePattern : public PatternBase
{
public:
    FirePattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip);
    FirePattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip, String& params);

    void setup();
    void update();

    void paramsChanged(String& params);

    bool isPaused();
    void pause();

private:
    NeoPixelAnimator animations{1};
    void fireAnimUpdate(const AnimationParam& param);
    void setPixelHeatColor(int pixel, byte temp);

    uint8_t _sparking = 25;
    uint8_t _cooling = 55;
    uint8_t _delay = 20;
    std::vector<uint8_t> _heat;
};