#pragma once

#include "PatternBase.h"
#include <NeoPixelAnimator.h>

class MeteorRainPattern : public PatternBase
{
public:
    MeteorRainPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip);
    MeteorRainPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip, String &params);

    void setup();
    void update();

    void paramsChanged(String &params);

    bool isPaused();
    void pause();

private:
    NeoPixelAnimator animations{2};
    void meteorAnimUpdate(const AnimationParam& param);
    void fadeAnimUpdate(const AnimationParam& param);

    AnimEaseFunction meteorEase = NeoEase::CubicIn;

    int _fade = 50;
    long _meteorSpeed = 5000;
    int _meteorSize = 3;
    bool _randomDecay = true;
    int _trailDecay = 20;
    String _colorStr = "FF00FF";
    RgbwColor _pixelColor = RgbwColor(255, 0, 255, 0);
};