#ifndef Outputs_SR_h
#define Outputs_SR_h
#include "Arduino.h"

class Outputs_SR
{
private:
	uint8_t clkpin = 0;	  // 74HC595 clock pin
	uint8_t datapin = 0;  // 74HC595 data pin
	uint8_t latchpin = 0; // 74HC595 latch pin
	uint8_t oepin = 0;

	uint8_t Relay = 0;
	bool Relay_state[8];
	uint8_t Segment_b = 0xff;
	uint8_t Segment_LED[4];
	uint8_t Segment_cnt = 0;

	const uint8_t segment_mapping[35] = {
		// 7-Segment-Anzeige für die Zeichen 0-F
		// Jedes Byte repräsentiert die Segmente a-g und dp (vom LSB zum MSB)
		
		0b00111111, // 0
		0b00000110, // 1
		0b01011011, // 2
		0b01001111, // 3
		0b01100110, // 4
		0b01101101, // 5
		0b01111101, // 6
		0b00000111, // 7
		0b01111111, // 8
		0b01101111, // 9
		0b01110111, // A
		0b01111100, // B
		0b00111001, // C
		0b01011110, // D
		0b01111001, // E
		0b01110001, // F
		0b10111111, // 0.
		0b10000110, // 1.
		0b11011011, // 2.
		0b11001111, // 3.
		0b11100110, // 4.
		0b11101101, // 5.
		0b11111101, // 6.
		0b10000111, // 7.
		0b11111111, // 8.
		0b11101111, // 9.
		0b11110111, // A.
		0b11111100, // B.
		0b10111001, // C.
		0b11011110, // D.
		0b11111001, // E.
		0b11110001, // F.
		0b10000000, // .
		0b00000000, // nix
		0b00111000  // L
	};

	void initializePins();
	void Send_Bytes(uint8_t dat);

public:
	Outputs_SR(uint8_t _Data, uint8_t _Clk, uint8_t _Latch, uint8_t _OE);

	void set_Relay(uint8_t Num, bool status);

	bool read_Relay_state(uint8_t Num);

	void set_7segment(uint8_t Zeichen, uint8_t pos);

	void Print_7seg_Zahl(float zahl, uint8_t digits);

	void task();


};

#endif
