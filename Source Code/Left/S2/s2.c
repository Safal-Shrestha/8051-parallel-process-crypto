#include <reg51.h>
#include "enc_dec.h"

sbit encDecDeterminer = P1^1;
sbit raiseInterrupt = P1^0;

void main(void)
{
	generateKeys(key);
	while(1)
	{
		char toPerformFunction=P0;
		if(encDecDeterminer == 0)
		{
			char ct = encrypt(toPerformFunction);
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