#ifndef Button_h
#define Button_h_h

#include <Arduino.h>

class Button
{
private:
    uint8_t Pin = 0;

    uint8_t Input = 0;
    uint8_t Input_old = 0;
    

public:
    Button(uint8_t pin);
    void task();
    bool read();
    bool read_posflanke();
};

#endif
