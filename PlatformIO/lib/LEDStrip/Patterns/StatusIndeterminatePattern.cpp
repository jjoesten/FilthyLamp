#include "StatusIndeterminatePattern.h"
#include "RdJson.h"

StatusIndeterminatePattern::StatusIndeterminatePattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip) :
    PatternBase(pStrip)
{
    _patternName = "StatusIndeterminate";
    _startingPixelColor.resize(_pixelCount);
}

StatusIndeterminatePattern::StatusIndeterminatePattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip, RgbwColor pixelColor) :
    StatusIndeterminatePattern::StatusIndeterminatePattern(pStrip)
{
    _pixelColor = pixelColor;
}

StatusIndeterminatePattern::StatusIndeterminatePattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip, RgbwColor pixelColor, long duration) :
    StatusIndeterminatePattern::StatusIndeterminatePattern(pStrip, pixelColor)
{
    _duration = duration;
}

void StatusIndeterminatePattern::setup()
{
    for (int i = 0; i < _pixelCount; i++)
        _startingPixelColor[i] = _pStrip->GetPixelColor(i);
    animations.StartAnimation(0, (_duration / 2), std::bind(&StatusIndeterminatePattern::fadeAnimUpdate, this, std::placeholders::_1));
}

void StatusIndeterminatePattern::update()
{
    animations.UpdateAnimations();
}

bool StatusIndeterminatePattern::isAnimating()
{
    return animations.IsAnimating();
}

void StatusIndeterminatePattern::paramsChanged(String &params)
{
    long duration = RdJson::getLong("duration", _duration, params.c_str());
    if (duration != _duration)
    {
        _duration = duration;
        animations.ChangeAnimationDuration(1, _duration);
    }

    String colorStr = RdJson::getString("color", "", params.c_str());
    if (colorStr.length() > 0)
        _pixelColor = HtmlColor(strtoul(colorStr.c_str(), 0, 16));
}

bool StatusIndeterminatePattern::isPaused()
{
    return animations.IsPaused();
}

void StatusIndeterminatePattern::pause()
{
    animations.Pause();
}

void StatusIndeterminatePattern::fadeAnimUpdate(const AnimationParam &param)
{
    for (int i = 0; i < _pixelCount; i++)
        _pStrip->SetPixelColor(i, _startingPixelColor[i].Dim(255 - (param.progress * 255)));

    if (param.state == AnimationState_Completed)
        animations.StartAnimation(1, _duration, std::bind(&StatusIndeterminatePattern::colorAnimUpdate, this, std::placeholders::_1));
}

void StatusIndeterminatePattern::colorAnimUpdate(const AnimationParam &param)
{
    RgbwColor color = _pixelColor;
    if (param.progress < .5)
    {
        float ratio = 255 - ((param.progress * 2.0)*255);
        color.Darken(ratio);
    }
    else
    {
        float ratio = (param.progress - 0.5) * 2 * 255;
        color.Darken(ratio);
    }

    for (int i = 0; i < _pixelCount; i++)
        _pStrip->SetPixelColor(i, color);

    if (param.state == AnimationState_Completed)
        animations.RestartAnimation(param.index);
}
