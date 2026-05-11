#include "Button.h"

Button::Button(uint8_t pin)
{
    Pin = pin;
    pinMode(Pin, INPUT_PULLUP);
}

void Button::task()
{

    Input = !digitalRead(this->Pin);
}

bool Button::read()
{
    return Input;
}

bool Button::read_posflanke()
{
    if (Input && !Input_old)
    {
        // Positive Flanke erkannt
        Input_old = Input;
        return true;
    }
    else
    {
        // Keine positive Flanke
        Input_old = Input;
        return false;
    }
}
