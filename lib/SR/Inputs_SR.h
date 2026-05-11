#ifndef Inputs_SR_h
#define Inputs_SR_h

#include <Arduino.h>

class Inputs_SR
{
private:
    uint8_t _dataPin;
    uint8_t _clockPin;
    uint8_t _loadPin;

    uint8_t Inputs[8];
    uint8_t Inputs_old[8];

public:
    
    Inputs_SR(int dataPin, int clockPin, int loadPin);
    void task();
    bool read(uint8_t pin);
    bool read_posflanke(uint8_t pin);
};

#endif
