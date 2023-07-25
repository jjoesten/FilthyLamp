#include "PatternBase.h"

PatternBase::PatternBase(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip) :
    _pStrip(pStrip)
{
    _pixelCount = _pStrip->PixelCount();
}

void PatternBase::paramsChanged(String &params)
{
}
