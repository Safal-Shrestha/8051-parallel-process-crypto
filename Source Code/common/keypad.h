#ifndef KEYPAD_H
#define KEYPAD_H

#include "lcd.h"
#include <string.h>

unsigned char dataBytes[16];
extern unsigned int i = 0;
extern unsigned readEnterButton=0;

// Column pins on Port 0
sbit C1 = P2^3;
sbit C2 = P2^2;
sbit C3 = P2^1;
sbit C4 = P2^0;

// Row pins on Port 0
sbit R1 = P2^7;
sbit R2 = P2^6;
sbit R3 = P2^5;
sbit R4 = P2^4;

void dispEncrypt()
{
	clrscr();
	lcd_print("Encrypting");
	delay(20);
	disp('.');
	delay(20); 
	disp('.'); 
	delay(20); 
	disp('.');
}

void dispDecrypt ()
{
	clrscr();
	lcd_print("Decrypting");
	delay(20);
	disp('.');
	delay(20); 
	disp('.'); 
	delay(20); 
	disp('.');
}


void scan_keypad() {
    // C1 LOW
    C1 = 0; C2 = C3 = C4 = 1;
    delay(2);
    if (R1 == 0) { disp('7'); dataBytes[i]='7'; i++; while (R1 == 0); delay(5); }
    if (R2 == 0) { disp('4'); dataBytes[i]='4'; i++; while (R2 == 0); delay(5); }
    if (R3 == 0) { disp('1'); dataBytes[i]='1'; i++; while (R3 == 0); delay(5); }
    if (R4 == 0) { clrscr(); i=0; memset(dataBytes, 0, sizeof(dataBytes)); while (R4 == 0); delay(5); }

    // C2 LOW
    C1 = 1; C2 = 0; C3 = 1; C4 = 1;
    delay(2);
    if (R1 == 0) { disp('8'); dataBytes[i]='8'; i++; while (R1 == 0); delay(5); }
    if (R2 == 0) { disp('5'); dataBytes[i]='5'; i++; while (R2 == 0); delay(5); }
    if (R3 == 0) { disp('2'); dataBytes[i]='2'; i++; while (R3 == 0); delay(5); }
    if (R4 == 0) { disp('0'); dataBytes[i]='0'; i++; while (R4 == 0); delay(5); }

    // C3 LOW
    C1 = 1; C2 = 1; C3 = 0; C4 = 1;
    delay(2);
    if (R1 == 0) { disp('9'); dataBytes[i]='9'; i++; while (R1 == 0); delay(5); }
    if (R2 == 0) { disp('6'); dataBytes[i]='6'; i++; while (R2 == 0); delay(5); }
    if (R3 == 0) { disp('3'); dataBytes[i]='3'; i++; while (R3 == 0); delay(5); }
    if (R4 == 0) { readEnterButton=1; while (R4 == 0); delay(5);}

    // C4 LOW
    C1 = 1; C2 = 1; C3 = 1; C4 = 0;
    delay(2);
    if (R1 == 0) { disp('/'); dataBytes[i]='/'; i++; while (R1 == 0); delay(5); }
    if (R2 == 0) { disp('x'); dataBytes[i]='x'; i++; while (R2 == 0); delay(5); }
    if (R3 == 0) { disp('-'); dataBytes[i]='-'; i++; while (R3 == 0); delay(5); }
    if (R4 == 0) { disp('+'); dataBytes[i]='+'; i++; while (R4 == 0); delay(5); }

    // All columns high again
    C1 = C2 = C3 = C4 = 1;
}


#endif
