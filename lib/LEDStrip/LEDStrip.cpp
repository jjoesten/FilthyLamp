#include "LEDStrip.h"
#include "Patterns/PatternBase.h"
#include "Patterns/SingleColorPattern.h"
#include "Patterns/RainbowPattern.h"
#include "Patterns/FirePattern.h"
#include "Patterns/MeteorRain.h"
#include "Patterns/ColorCyclePattern.h"
#include "Patterns/StatusOkPattern.h"
#include "Patterns/StatusIndeterminatePattern.h"
#include "Patterns/StatusVariableDurationPattern.h"


static const char* MODULE_PREFIX = "LEDStrip: ";

LEDStrip::LEDStrip(ConfigBase &ledNvValues) :
    _ledNvValues(ledNvValues)
{
    _isSetup = false;
    _isSleeping = false;
    _ledPin = 2;
    _pixelCount = 20;
    _statusPatternPlaying = false;
}

void LEDStrip::setup(ConfigBase *pConfig, const char *ledStripName)
{
    _name = ledStripName;

    // Save config and register callback
    if (_pHwConfig == NULL)
    {
        _pHwConfig = pConfig;
        _pHwConfig->registerChangeCallback(std::bind(&LEDStrip::configChanged, this));
    }

    // Get config
    ConfigBase ledConfig(pConfig->getString(ledStripName, "").c_str());
    Log.trace("%ssetup name %s configStr %s\n", MODULE_PREFIX, _name.c_str(), ledConfig.getConfigCStrPtr());

    // Get Pin
    String pinStr = ledConfig.getString("ledPin", "");
    if (pinStr.length() != 0)
        _ledPin = ConfigPinMap::getPinFromName(pinStr.c_str());
    if (_ledPin == -1)
    {
        Log.warning("%sinvalid setup, ledPin %d\n", MODULE_PREFIX);
        return;
    }

    // Get pixel count
    // TODO: Fix hardcoded 4
    _pixelCount = ledConfig.getLong("pixelCount", 4);
    if (_pixelCount == -1)
    {
        Log.warning("%sinvalid setup, pixelCount %d\n", MODULE_PREFIX, _pixelCount);
        return;
    }

    Log.notice("%sLED pin %d, pixel count %d\n", MODULE_PREFIX, _ledPin, _pixelCount);

    // Delete NeoStrip object if it exists
    if (_pStrip)
    {
        delete _pStrip;
        Log.trace("%s_pStrip deleted\n", MODULE_PREFIX);
    }

    _pStrip = new NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>((uint16_t)_pixelCount, (uint8_t)_ledPin);
    Log.trace("%s_pStrip created\n", MODULE_PREFIX);

    // Get strip display properties
    String ledDisplayConfigStr = _ledNvValues.getConfigStr();
    if (ledDisplayConfigStr.length() == 0 || ledDisplayConfigStr.equals("{}"))
    {
        Log.trace("%sNo LED display data found in NV storage, defaulting\n", MODULE_PREFIX);
        _ledOn = true;
        _stripBrightness = 255;
        _pattern = "WarmWhite";
    }
    else
    {
        Log.trace("%sLoaded LED display data from NV storage: %s\n", MODULE_PREFIX, ledDisplayConfigStr.c_str());
        _ledOn = _ledNvValues.getLong("ledOn", 0) == 1;
        _stripBrightness = _ledNvValues.getLong("stripBrightness", 255);
        _pattern = _ledNvValues.getString("pattern", "WarmWhite");
        _patternParams = _ledNvValues.getString("patternParams", "{}");
        Log.trace("%sLED Configured On: %d, Brightness: %d, Pattern: %s, PatternParams: %s\n", MODULE_PREFIX, _ledOn, _stripBrightness, _pattern, _patternParams.c_str());
    }
    
    Log.trace("%s_pStrip.Begin()\n", MODULE_PREFIX);
    _pStrip->Begin();
    Log.trace("%s_pStrip.Show()\n", MODULE_PREFIX);
    _pStrip->Show();

    setupPattern();

    _isSetup = true;
    Log.trace("%sLED setup complete\n", MODULE_PREFIX);   
}

void LEDStrip::service()
{
    if (_statusPatternPlaying)
    {
        if (!_activePattern->isAnimating())
        {
            Log.trace("%sStatusPattern Not Animating\n", MODULE_PREFIX);
            if (_previousPattern)
            {
                Log.notice("%s_previousPattern: %s\n", MODULE_PREFIX, _previousPattern->getName());
                _activePattern = _previousPattern;
            }
            else
                _activePattern = new SingleColorPattern(_pStrip, RgbwColor(0,0,0,255));
            _pattern = _activePattern->getName();
            _statusPatternPlaying = false;
        }
    }

    if (_ledOn)
    {
        _pStrip->SetLuminance(_stripBrightness);
        _activePattern->update();
    }
    else
    {
        _pStrip->ClearTo(RgbwColor(0,0,0,0));
    }
    
    _pStrip->Show();
    
}

void LEDStrip::updateLedFromConfig(const uint8_t *pData, int len)
{
    char pLedJson[len + 1];
    memcpy(pLedJson, pData, len);
    pLedJson[len] = 0;

    updateLedFromConfig(pLedJson);
}

void LEDStrip::updateLedFromConfig(const char* pLedJson)
{    
    Log.trace("%s::updateLedFromConfig %s\n", MODULE_PREFIX, pLedJson);

    bool changed = false;

    bool ledOn = RdJson::getLong("ledOn", 0, pLedJson) == 1;
    if (!ledOn == _ledOn)
    {
        _ledOn = ledOn;
        changed = true;
    }

    uint8_t stripBrightness = RdJson::getLong("stripBrightness", 0, pLedJson);
    if (stripBrightness != _stripBrightness)
    {
        _stripBrightness = stripBrightness;
        changed = true;
    }

    String pattern = RdJson::getString("pattern", "WarmWhite", pLedJson);
    if (pattern != _pattern)
    {
        _pattern = pattern;
        changed = true;
        setupPattern();
    }

    String patternParams = RdJson::getString("patternParams", "", pLedJson);
    Log.notice("%spatternParams %s\n", MODULE_PREFIX, patternParams.c_str());
    if (patternParams != _patternParams)
    {
        _patternParams = patternParams;        
        _activePattern->paramsChanged(_patternParams);
        changed = true;
    }

    if (changed)
        updateNv();
}

void LEDStrip::setCode(int code)
{
    Log.trace("%ssetCode: %d\n", MODULE_PREFIX, code);
    if ((!_isSetup) || ((_code == code) && (code > 0)))
        return;

    // Code 2 is WiFi SoftAP Mode, slow teal pulse
    if (code == 2)
    {
        if (!_statusPatternPlaying)
            _previousPattern = _activePattern;
        _activePattern = new StatusVariableDurationPattern(_pStrip, RgbwColor(0,64,255,0), 500, 2000, 500);
        _activePattern->setup();
        _statusPatternPlaying = true;
    }

    // Code 1 is WiFi Connecting, rapid blue pulse
    if (code == 1)
    {
        if (!_statusPatternPlaying)
            _previousPattern = _activePattern;
        _activePattern = new StatusVariableDurationPattern(_pStrip, RgbwColor(0,0,255,30), 250, 500, 250);
        _activePattern->setup();
        _statusPatternPlaying = true;
    }

    // Code 0 is StatusOk
    if (code == 0)
    {
        _pattern = "StatusOk";
        setupPattern();
    }

    _code = code;
}

void LEDStrip::setLedOnOff(bool ledOn)
{
    _ledOn = ledOn;
}

bool LEDStrip::getLedOnOff()
{
    return _ledOn;
}

void LEDStrip::configChanged()
{
    Log.trace("%sconfigChanged\n", MODULE_PREFIX);
    setup(_pHwConfig, _name.c_str());
}

void LEDStrip::updateNv()
{
    String jsonStr;
    jsonStr += "{";
    jsonStr += "\"ledOn\":";
    jsonStr += _ledOn ? "1" : "0";
    jsonStr += ",";
    jsonStr += "\"stripBrightness\":";
    jsonStr += _stripBrightness;
    jsonStr += ",";
    jsonStr += "\"pattern\":\"" + _pattern + "\"";
    jsonStr += ",";
    jsonStr += "\"patternParams\":" + _patternParams;
    jsonStr += "}";

    _ledNvValues.setConfigData(jsonStr.c_str());
    _ledNvValues.writeConfig();

    Log.trace("%supdateNv() : wrote %s\n", MODULE_PREFIX, _ledNvValues.getConfigCStrPtr());
}

void LEDStrip::setupPattern()
{
    // if (_activePattern)
    //         delete _activePattern;

    if (_pattern == "WarmWhite")
        _activePattern = new SingleColorPattern(_pStrip, RgbwColor(0,0,0,255));
    else if (_pattern == "Rainbow")
        _activePattern = new RainbowPattern(_pStrip);
    else if (_pattern == "Fire")
        _activePattern = new FirePattern(_pStrip, _patternParams);
    else if (_pattern == "MeteorRain")
        _activePattern = new MeteorRainPattern(_pStrip, _patternParams);
    else if (_pattern == "ColorCycle")
        _activePattern = new ColorCyclePattern(_pStrip, _patternParams);
    else if (_pattern == "SingleColor")
    {
        // Get color stored in settings, default to blue
        String color = RdJson::getString("color", "0000FF", _patternParams.c_str());
        Log.notice("%scolor %s\n", MODULE_PREFIX, color);
        _activePattern = new SingleColorPattern(_pStrip, HtmlColor(strtoul(color.c_str(), 0, 16)));
    }
    else if (_pattern == "StatusOk")
    {
        Log.notice("%ssetupPattern():StatusOk _previousPattern:%s\n", MODULE_PREFIX, _activePattern->getName().c_str());
        if (!_statusPatternPlaying) 
            _previousPattern = _activePattern;
        _activePattern = new StatusOkPattern(_pStrip);
        _statusPatternPlaying = true;
    }
    else if (_pattern == "StatusIndeterminate")
    {
        if (!_statusPatternPlaying)
            _previousPattern = _activePattern;
        _activePattern = new StatusIndeterminatePattern(_pStrip, RgbwColor(0, 0, 255, 30));
        _statusPatternPlaying = true;
    }
    else if (_pattern = "StatusVariable")
    {
        if (!_statusPatternPlaying)
            _previousPattern = _activePattern;
        _activePattern = new StatusVariableDurationPattern(_pStrip);
        _statusPatternPlaying = true;
    }
    else
        _activePattern = new SingleColorPattern(_pStrip, RgbwColor(255,0,0,0));

    _activePattern->setup();
}
