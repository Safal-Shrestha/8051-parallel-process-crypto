#include <reg51.h>
#include "enc_dec.h"

sbit encDecDeterminer = P1^1;
sbit raiseInterrupt = P1^0;

void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 1275; j++);  // Approximate 1ms delay at 12MHz
}

void main(void)
{
	char ct;
	generateKeys(key);
	delay_ms(10);
	while(1)
	{
		char toPerformFunction=P0;
		P2 = toPerformFunction;
		if(encDecDeterminer == 0)
		{
			ct = encrypt(toPerformFunction);
		}
		else
		{
			ct = decrypt(toPerformFunction);
		}
		raiseInterrupt = 1;
		delay_ms(2);
		P0 = ct;
	}
	
}