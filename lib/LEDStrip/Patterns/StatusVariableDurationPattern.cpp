#include "StatusVariableDurationPattern.h"
#include "RdJson.h"

StatusVariableDurationPattern::StatusVariableDurationPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip) :
    PatternBase(pStrip)
{
    _initialPixelColor.resize(_pixelCount);
    _patternName = "StatusVariable";
}

StatusVariableDurationPattern::StatusVariableDurationPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip, String &patternParams) :
    StatusVariableDurationPattern::StatusVariableDurationPattern(pStrip)
{
    paramsChanged(patternParams);
}

StatusVariableDurationPattern::StatusVariableDurationPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip, RgbwColor pixelColor) :
    StatusVariableDurationPattern::StatusVariableDurationPattern(pStrip)
{
    _pixelColor = pixelColor;
}

StatusVariableDurationPattern::StatusVariableDurationPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip, RgbwColor pixelColor, long fadeDownDuration, long constantDuration, long fadeUpDuration) :
    StatusVariableDurationPattern::StatusVariableDurationPattern(pStrip, pixelColor)
{
    _fadeDownDuration = fadeDownDuration;
    _constantDuration = constantDuration;
    _fadeUpDuration = fadeUpDuration;
}

void StatusVariableDurationPattern::setup()
{
    for (int i = 0; i < _pixelCount; i++)
        _initialPixelColor[i] = _pStrip->GetPixelColor(i);
    animations.StartAnimation(0, _fadeDownDuration, std::bind(&StatusVariableDurationPattern::fadeDownAnimUpdate, this, std::placeholders::_1));
}

void StatusVariableDurationPattern::update()
{
    animations.UpdateAnimations();
}

void StatusVariableDurationPattern::paramsChanged(String &params)
{
    long fadeUpDuration = RdJson::getLong("fadeUpDuration", _fadeUpDuration, params.c_str());
    if (fadeUpDuration != _fadeUpDuration)
    {
        _fadeUpDuration = fadeUpDuration;
        animations.ChangeAnimationDuration(1, _fadeUpDuration);
    }

    long fadeDownDuration = RdJson::getLong("fadeDownDuration", _fadeDownDuration, params.c_str());
    if (fadeDownDuration != _fadeDownDuration)
    {
        _fadeDownDuration = fadeDownDuration;
        animations.ChangeAnimationDuration(0, _fadeDownDuration);
    }

    long constantDuration = RdJson::getLong("constantDuration", _constantDuration, params.c_str());
    if (constantDuration != _constantDuration)
    {
        _constantDuration = constantDuration;
        animations.ChangeAnimationDuration(2, _constantDuration);
    }

    String colorStr = RdJson::getString("color", "", params.c_str());
    if (colorStr.length() > 0)
        _pixelColor = HtmlColor(strtoul(colorStr.c_str(), 0, 16));

    uint8_t white = RdJson::getLong("white", 0, params.c_str());
    _pixelColor.W = white;
    
}

bool StatusVariableDurationPattern::isAnimating()
{
    return animations.IsAnimating();
}

bool StatusVariableDurationPattern::isPaused()
{
    return animations.IsPaused();
}

void StatusVariableDurationPattern::pause()
{
    animations.Pause();
}

void StatusVariableDurationPattern::fadeDownAnimUpdate(const AnimationParam &param)
{
    if (_firstRun)
    {
        for (int i = 0; i < _pixelCount; i++)
            _pStrip->SetPixelColor(i, _initialPixelColor[i].Dim(255 - (param.progress * 255)));
    }
    else
    {
        for (int i = 0; i < _pixelCount; i++)
            _pStrip->SetPixelColor(i, _pixelColor.Dim(255 - (param.progress * 255)));
    }

    if (param.state == AnimationState_Completed)
    {
        _firstRun = false;
        animations.StartAnimation(1, _fadeUpDuration, std::bind(&StatusVariableDurationPattern::fadeUpAnimUpdate, this, std::placeholders::_1));
    }
}

void StatusVariableDurationPattern::constantAnimUpdate(const AnimationParam &param)
{
    for (int i = 0; i < _pixelCount; i++)
        _pStrip->SetPixelColor(i, _pixelColor);

    if (param.state == AnimationState_Completed)
        animations.StartAnimation(0, _fadeDownDuration, std::bind(&StatusVariableDurationPattern::fadeDownAnimUpdate, this, std::placeholders::_1));
}

void StatusVariableDurationPattern::fadeUpAnimUpdate(const AnimationParam &param)
{
    for (int i = 0; i < _pixelCount; i++)
        _pStrip->SetPixelColor(i, _pixelColor.Dim(param.progress * 255));

    if (param.state == AnimationState_Completed)
        animations.StartAnimation(2, _constantDuration, std::bind(&StatusVariableDurationPattern::constantAnimUpdate, this, std::placeholders::_1));
}
