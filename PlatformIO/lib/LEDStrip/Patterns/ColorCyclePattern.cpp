#include "ColorCyclePattern.h"
#include "RdJson.h"

ColorCyclePattern::ColorCyclePattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip) :
    PatternBase(pStrip)
{
    _patternName = "ColorCycle";
}

ColorCyclePattern::ColorCyclePattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip, String &params) :
    ColorCyclePattern::ColorCyclePattern(pStrip)
{
    paramsChanged(params);
}

void ColorCyclePattern::setup()
{
    animations.StartAnimation(0, _duration, std::bind(&ColorCyclePattern::animUpdate, this, std::placeholders::_1));
}

void ColorCyclePattern::update()
{
    animations.UpdateAnimations();
}

void ColorCyclePattern::paramsChanged(String &params)
{
    long delay = RdJson::getLong("duration", _duration, params.c_str());
    if (delay != _duration)
    {
        _duration = delay;
        animations.ChangeAnimationDuration(0, _duration);
    }
}

bool ColorCyclePattern::isPaused()
{
    return animations.IsPaused();
}

void ColorCyclePattern::pause()
{
    animations.Pause();
}

void ColorCyclePattern::animUpdate(const AnimationParam &param)
{
    HsbColor pixelColor(param.progress, 1, 1);
    for (int i = 0; i < _pixelCount; i++)
        _pStrip->SetPixelColor(i, pixelColor);

    if (param.state == AnimationState_Completed)
        animations.RestartAnimation(param.index);
}
