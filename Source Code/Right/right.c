#include <reg51.h>
#include "lcd.h"
#include "keypad.h"

void main(){	
	initLCD();
	delay(5);
	disp('a');
	delay(10);
	disp('A');
	
	while(1)
	{
		//scan_keypad();
	}
}