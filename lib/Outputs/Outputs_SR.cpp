#include "Outputs_SR.h"

/////////////////////////////////////////////////INSTANT/INIT DEFINITION/////////////////////////////////////////////////

Outputs_SR::Outputs_SR(uint8_t _Data, uint8_t _Clk, uint8_t _Latch, uint8_t _OE)
{
	datapin = _Data;
	clkpin = _Clk;
	latchpin = _Latch;
	oepin = _OE;

	initializePins();
}

////////////////////////////////////////////////////PRIVATE DEFINITION////////////////////////////////////////////////////
void Outputs_SR::initializePins()
{
	pinMode(datapin, OUTPUT);
	pinMode(clkpin, OUTPUT);
	pinMode(latchpin, OUTPUT);
	pinMode(oepin, OUTPUT);

	

	digitalWrite(datapin, LOW);
	digitalWrite(clkpin, LOW);
	digitalWrite(latchpin, HIGH);
	digitalWrite(oepin, LOW);
}

void Outputs_SR::Send_Bytes(uint8_t dat) // Send 1 byte
{
	uint8_t i;
	for (i = 8; i >= 1; i--)
	{
		if (dat & 0x80)
		{

			digitalWrite(datapin, HIGH);
		}
		else
		{
			digitalWrite(datapin, LOW);
		} // Sends data bit by bit from high to low.
		dat <<= 1;
		digitalWrite(clkpin, LOW);
		digitalWrite(clkpin, HIGH);
	}
}
////////////////////////////////////////////////////PUBLIC DEFINITION////////////////////////////////////////////////////
void Outputs_SR::task()
{
	

	if (Segment_cnt == 0)
		Segment_b = 0b11111110;
	if (Segment_cnt == 1)
		Segment_b = 0b11111101;
	if (Segment_cnt == 2)
		Segment_b = 0b11111011;
	if (Segment_cnt == 3)
		Segment_b = 0b11110111;

	// digitalWrite(oepin, HIGH);

	Send_Bytes(Relay);
	Send_Bytes(Segment_b);

	Send_Bytes(Segment_LED[Segment_cnt]);

	digitalWrite(latchpin, HIGH);
	digitalWrite(latchpin, LOW);

	Segment_cnt++;

	if (Segment_cnt==4) Segment_cnt = 0;
}

void Outputs_SR::set_Relay(uint8_t Num, bool status)
{
	Relay_state[Num] = status;

	if (Num >= 0 && Num <= 7)
	{
		// Maske erstellen, um das entsprechende Bit zu setzen oder zu löschen
		uint8_t mask = 1 << Num;

		if (status)
		{
			// Bit setzen
			Relay |= mask;
		}
		else
		{
			// Bit löschen
			Relay &= ~mask;
		}
	}
	else
	{
		// Num liegt außerhalb des gültigen Bereichs
		// Hier kannst du eine Fehlerbehandlung implementieren oder einfach nichts tun
	}
}

bool Outputs_SR::read_Relay_state(uint8_t Num) // zeichen 0-15 //pos 0-3
{
	return Relay_state[Num];
}

void Outputs_SR::set_7segment(uint8_t Zeichen, uint8_t pos) // zeichen 0-15 //pos 0-3
{
	Segment_LED[pos] = segment_mapping[Zeichen];
}

void Outputs_SR::Print_7seg_Zahl(float zahl,uint8_t digits) 
{
	uint8_t a = 0;
	uint8_t b = 0;
	uint8_t c = 0;
	uint8_t d = 0;
	uint16_t i = 1;

	if(digits ==0)
	{

	


		if ((static_cast<int>(zahl / 1000) == 0))
		{
			a = 33;

			if (static_cast<int>((zahl / 100)) % 10 == 0)
			{
				b = 33;

				if (static_cast<int>((zahl / 10)) % 10 == 0)
				{
					c = 33;

					if (static_cast<int>(zahl) % 10 == 0)
					{
						d = 33;
					}
					else
					{
						d = static_cast<int>(zahl) % 10;
					}
				}
				else
				{
					c = static_cast<int>((zahl / 10)) % 10;
					d = static_cast<int>(zahl) % 10;
				}
			}
			else
			{

				b = static_cast<int>((zahl / 100)) % 10;
				c = static_cast<int>((zahl / 10)) % 10;
				d = static_cast<int>(zahl) % 10;
			}
		}
		else
		{
			a = static_cast<int>(zahl / 1000);
			b = static_cast<int>((zahl / 100)) % 10;
			c = static_cast<int>((zahl / 10)) % 10;
			d = static_cast<int>(zahl) % 10;
		}
	}

	if (digits == 1)
	{
		i = 10;

		if ((static_cast<int>(zahl / 1000*i) == 0))
		{
			a = 33;

			if ((static_cast<int>((zahl / 100*i)) % 10) == 0)
			{
				b = 33;

				if (static_cast<int>((zahl / 10*i)) % 10 == 0)
				{
					c = 16;

					if (static_cast<int>(zahl*i) % 10 == 0)
					{
						d = 0;
					}
					else
					{
						d = static_cast<int>(zahl*i) % 10;
					}
				}
				else
				{
					c = static_cast<int>((zahl / 10*i)) % 10 +16;
					d = static_cast<int>(zahl*i) % 10;
				}
			}
			else
			{

				b = static_cast<int>((zahl / 100*i)) % 10;
				c = static_cast<int>((zahl / 10 * i)) % 10 + 16;
				d = static_cast<int>(zahl*i) % 10;
			}
		}
		else
		{
			a = static_cast<int>(zahl / 1000*i);
			b = static_cast<int>((zahl / 100*i)) % 10;
			c = static_cast<int>((zahl / 10 * i)) % 10 + 16;
			d = static_cast<int>(zahl*i) % 10;
		}
	}

	if (digits == 2)
	{
		i = 100;

		if ((static_cast<int>(zahl / 1000 * i) == 0))
		{
			a = 33;

			if ((static_cast<int>((zahl / 100 * i)) % 10) == 0)
			{
				b = 16;

				if (static_cast<int>((zahl / 10 * i)) % 10 == 0)
				{
					c = 0;

					if (static_cast<int>(zahl * i) % 10 == 0)
					{
						d = 0;
					}
					else
					{
						d = static_cast<int>(zahl * i) % 10;
					}
				}
				else
				{
					c = static_cast<int>((zahl / 10 * i)) % 10 ;
					d = static_cast<int>(zahl * i) % 10;
				}
			}
			else
			{

				b = static_cast<int>((zahl / 100 * i)) % 10+16;
				c = static_cast<int>((zahl / 10 * i)) % 10;
				d = static_cast<int>(zahl * i) % 10 ;
			}
		}
		else
		{
			a = static_cast<int>(zahl / 1000 * i);
			b = static_cast<int>((zahl / 100 * i)) % 10+16;
			c = static_cast<int>((zahl / 10 * i)) % 10 ;
			d = static_cast<int>(zahl * i) % 10;
		}
	}

	if (digits == 3)
	{
		i = 1000;

		if ((static_cast<int>(zahl / 1000 * i) == 0))
		{
			a = 16;

			if ((static_cast<int>((zahl / 100 * i)) % 10) == 0)
			{
				b = 0;

				if (static_cast<int>((zahl / 10 * i)) % 10 == 0)
				{
					c = 0;

					if (static_cast<int>(zahl * i) % 10 == 0)
					{
						d = 0;
					}
					else
					{
						d = static_cast<int>(zahl * i) % 10;
					}
				}
				else
				{
					c = static_cast<int>((zahl / 10 * i)) % 10;
					d = static_cast<int>(zahl * i) % 10;
				}
			}
			else
			{

				b = static_cast<int>((zahl / 100 * i)) % 10;
				c = static_cast<int>((zahl / 10 * i)) % 10;
				d = static_cast<int>(zahl * i) % 10;
			}
		}
		else
		{
			a = static_cast<int>(zahl / 1000 * i)+16;
			b = static_cast<int>((zahl / 100 * i)) % 10;
			c = static_cast<int>((zahl / 10 * i)) % 10;
			d = static_cast<int>(zahl * i) % 10;
		}
	
	}

	set_7segment(a, 0); // Tausender
	set_7segment(b, 1); // Hunderter
	set_7segment(c, 2);  // Zehner
	set_7segment(d, 3);		  // Einer
}
