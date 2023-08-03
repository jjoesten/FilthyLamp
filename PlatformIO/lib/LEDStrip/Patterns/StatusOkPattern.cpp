#include "StatusOkPattern.h"

StatusOkPattern::StatusOkPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip) :
    PatternBase(pStrip)
{
    _patternName = "StatusOk";
}

void StatusOkPattern::setup()
{
    for (int i = 0; i < _pixelCount; i++)
        _startingPixelColor[i] = _pStrip->GetPixelColor(i);
    animations.StartAnimation(0, 500, std::bind(&StatusOkPattern::fadeAnimUpdate, this, std::placeholders::_1));
}

void StatusOkPattern::update()
{
    animations.UpdateAnimations();
}

bool StatusOkPattern::isAnimating()
{
    return animations.IsAnimating();
}

bool StatusOkPattern::isPaused()
{
    return animations.IsPaused();
}

void StatusOkPattern::pause()
{
    animations.Pause();
}

void StatusOkPattern::fadeAnimUpdate(const AnimationParam &param)
{
    for (int i = 0; i < _pixelCount; i++)
    {
        _pStrip->SetPixelColor(i, _startingPixelColor[i].Dim(255 - (param.progress * 255)));
    }

    if (param.state == AnimationState_Completed)
        animations.StartAnimation(1, 1000, std::bind(&StatusOkPattern::colorAnimUpdate, this, std::placeholders::_1));

}

void StatusOkPattern::colorAnimUpdate(const AnimationParam &param)
{
    RgbwColor color = _pixelColor;
    if (param.progress < .5)
    {
        float ratio = 255 - ((param.progress * 2.0)*255);
        color.Darken(ratio);        
    }
    else
    {
        float ratio = (param.progress - 0.5)*2*255;
        color.Darken(ratio);
    }
    for (int i = 0; i < _pixelCount; i++)
        _pStrip->SetPixelColor(i, color);
}
