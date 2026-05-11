#include "Inputs_SR.h"

Inputs_SR::Inputs_SR(int dataPin, int clockPin, int loadPin) : _dataPin(dataPin), _clockPin(clockPin), _loadPin(loadPin)
{
    pinMode(_dataPin, INPUT);
    pinMode(_clockPin, OUTPUT);
    pinMode(_loadPin, OUTPUT);
    
    digitalWrite(_loadPin, HIGH); // Setze LOAD-Pin auf HIGH
    digitalWrite(_clockPin, HIGH); // Setze Clock-Pin zurück

   
}

void Inputs_SR::task()
{
    digitalWrite(_loadPin, LOW);  // Starte das Latch
    delayMicroseconds(10);        // Kurze Verzögerung, um sicherzustellen, dass die Daten stabil sind
    digitalWrite(_loadPin, HIGH); // Beende das Latch
   

    uint8_t i;
    for (i = 8; i >= 1; i--)
    {
        digitalWrite(_clockPin, LOW);      // Takte das Schieberegister
        delayMicroseconds(10);             // Kurze Verzögerung für Takt
        Inputs[i-1] = !digitalRead(_dataPin); // Lese Datenpin und setze entsprechendes Bit
        delayMicroseconds(10);
        digitalWrite(_clockPin, HIGH); // Setze Clock-Pin zurück

        
    }
    

    
}

bool Inputs_SR::read(uint8_t pin)
{
    return Inputs[pin];
}

bool Inputs_SR::read_posflanke(uint8_t pin)
{
    if (Inputs[pin] && !Inputs_old[pin])
    {
        // Positive Flanke erkannt
        Inputs_old[pin] = Inputs[pin];
        return true;
    }
    else
    {
        // Keine positive Flanke
        Inputs_old[pin] = Inputs[pin];
        return false;
    }
}
