#include "ButtonManger.h"

static const char* MODULE_PREFIX = "ButtonManager: ";

int ButtonManager::checkButton()
{
    int event = 0;
    _buttonVal = digitalRead(_buttonPin);

    // Log.trace("%s_buttonVal %d\n", MODULE_PREFIX, _buttonVal);

    // Down press
    if (_buttonVal == LOW && _buttonLast == HIGH && (millis() - _upTime) > _debounce)
    {
        _downTime = millis();
        _ignoreUp = false;
        _waitForUp = false;
        _singleOk = true;
        _holdEventPast = false;
        _longHoldEventPast = false;
        if ((millis()-_upTime) < _DCGap && _DConUp == false && _DCwaiting ==true)
            _DConUp = true;
        else
            _DConUp = false;
        _DCwaiting = false;
    }

    // Button released
    else if (_buttonVal == HIGH && _buttonLast == LOW && (millis() - _downTime) > _debounce)
    {
        if (!_ignoreUp)
        {
            _upTime = millis();
            if (_DConUp == false)
                _DCwaiting = true;
            else
            {
                event = 2;  // DOUBLE CLICK
                _DConUp = false;
                _DCwaiting = false;
                _singleOk = false;
            }
        }
    }

    // Test for normal event: DCgap expired
    if (_buttonVal == HIGH && (millis() - _upTime) >= _DCGap && _DCwaiting && !_DConUp && _singleOk && event != 2)
    {
        event = 1;  // SINGLE CLICK
        _DCwaiting = false;
    }

    // Test for hold
    if (_buttonVal == HIGH && _buttonLast == LOW && (millis() - _downTime) >= _holdTime)
    {
        // Trigger normal hold
        if (!_holdEventPast)
        {
            event = 3;  // HOLD PRESS
            _waitForUp = true;
            _ignoreUp = true;
            _DConUp = false;
            _DCwaiting = false;
            _holdEventPast = true;
        }

        // Trigger long hold
        if ((millis() - _downTime) >= _longHoldTime)
        {
            if (!_longHoldEventPast)
            {
                event = 4;  // LONG HOLD PRESS
                _longHoldEventPast = true;
            }
        }
    }
    _buttonLast = _buttonVal;
    return event;
}

void ButtonManager::clickEvent()
{
    // Cycle LED pattern
    Log.notice("%sclickEvent()\n", MODULE_PREFIX);
}

void ButtonManager::doubleClickEvent()
{
    // Toggle LED On/Off
    Log.notice("%sdoubleClickEvent()\n", MODULE_PREFIX);
    bool ledOn = _ledStrip.getLedOnOff();
    _ledStrip.setLedOnOff(!ledOn);
    digitalWrite(_ledPin, ledOn);
}

void ButtonManager::holdEvent()
{
    // Turn LEDs off
    Log.notice("%sholdEvent()\n", MODULE_PREFIX);
}

void ButtonManager::longHoldEvent()
{
    // Turn SoftAP Mode On?
    Log.notice("%slongHoldEvent()\n", MODULE_PREFIX);
    _wifiManager.startConfigPortal();
}

void ButtonManager::configChanged()
{
    Log.trace("%sconfigChanged\n", MODULE_PREFIX);
    setup(_pConfig, _name.c_str());
}

ButtonManager::ButtonManager(BfWiFiManager &wifiManager,LEDStrip &ledStrip) :
    _wifiManager(wifiManager),
    _ledStrip(ledStrip)
{
}

void ButtonManager::setup(ConfigBase *pConfig, const char* buttonName)
{
    _name = buttonName;

    if (_pConfig == NULL)
    {
        _pConfig = pConfig;
        _pConfig->registerChangeCallback(std::bind(&ButtonManager::configChanged, this));
    }

    // Get button pin
    ConfigBase buttonConfig(pConfig->getString(buttonName, "").c_str());
    Log.trace("%ssetup name %s configStr: %s\n", MODULE_PREFIX, _name.c_str(), buttonConfig.getConfigCStrPtr());
    String buttonPinStr = buttonConfig.getString("buttonPin", "");
    int buttonPin = -1;
    if (buttonPinStr.length() != 0)
        buttonPin = ConfigPinMap::getPinFromName(buttonPinStr.c_str());

    // Get led pin
    String ledPinStr = buttonConfig.getString("ledPin", "");
    int ledPin = -1;
    if (ledPinStr.length() != 0)
        ledPin = ConfigPinMap::getPinFromName(ledPinStr.c_str());

    // Check for change of pins, set to input if pin has changed
    if (_isSetup)
    {
        if (buttonPin != _buttonPin)
            pinMode(_buttonPin, INPUT);
        if (ledPin != _ledPin)
            pinMode(_ledPin, INPUT);
    }

    // Setup Pins
    _buttonPin = buttonPin;
    _ledPin = ledPin;
    pinMode(_buttonPin, INPUT_PULLUP);
    pinMode(_ledPin, OUTPUT);
    _isSetup = true;

    Log.trace("%s buttonPin:%d, ledPin:%d\n", MODULE_PREFIX, _buttonPin, ledPin);
}

void ButtonManager::service()
{
    int b = checkButton();
    if (b == 1) clickEvent();
    if (b == 2) doubleClickEvent();
    if (b == 3) holdEvent();
    if (b == 4) longHoldEvent();

    bool ledOn = _ledStrip.getLedOnOff();
    digitalWrite(_ledPin, !ledOn);
}
