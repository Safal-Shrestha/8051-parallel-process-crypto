#include <reg51.h>
#include "lcd.h"
#include "keypad.h"

#define ENCRYPT 0
#define DECRYPT 1
#define MAX_DATA_LEN 16

sbit s2_lcd_enable = P3^4; //0=lcd 1=s2
sbit s2_direction = P3^5;  //0=master-to-slave 1=slave-to-master 
sbit slaveMode = P3^3; //tells slaves whether to encrypt or decrypt byte; 0=encrypt 1=decrypt
sbit RDY2 = P3^S2;
sbit RDY1 = P3^5;

int j;
int processMode; //0=Encrypt 1=Decrypt
char processedBytes[MAX_DATA_LEN];
unsigned char rxBuffer[MAX_DATA_LEN];

unsigned char receiveFromSlave1()
{
	while (RDY1 == 0 && timeout--)
	{	delay(1);
	}
	if(timeout == 0) return 0xFF;
	return P0;
}


unsigned char receiveFromSlave2()
{
	while( RDY2 == 0 && timeout--){
		delay(1);
	}
	if (timeout == 0) return 0xFF;
	return P1;
}


void initEncrypt()
{
	slaveMode = ENCRYPT;
	s2_lcd_enable = 1;
	
	delay(20);
	for(j = 0; dataBytes[j] != '\0'; j+=2)
	{
		s2_direction = 0;
		P0 = dataBytes[j];
		P1 = dataBytes[j+1];
		
		delay(5);
		
		s2_direction = 1;
		P0 = 0xFF; // float lines so master reads
		P1 = 0xFF;
		processedBytes[j] = receiveFromSlave1();
		if (j+1 < dataLength) {
            processedBytes[j+1] = receiveFromSlave2();
        }
	}
	s2_lcd_enable = 0;
}


void initDecrypt()
{
	slaveMode = DECRYPT;
	s2_lcd_enable = 1;
	delay(20);
	for(j = 0; j<i; j+=2)
	{
		s2_direction = 0;
		P0 = dataBytes[j];
		P1 = dataBytes[j+1];
		
		s2_direction = 1;
		processedBytes[j] = receiveFromSlave1();
		processedBytes[j+1] = receiveFromSlave2();
	}
	s2_lcd_enable = 0;
}


void uartInit()
{
    TMOD = 0x20;   // Timer1 Mode2: 8-bit auto-reload
    TH1 = 0xFD;     // Baud rate 9600 for 11.0592MHz
    SCON = 0x50;    // 8-bit UART mode, REN enabled
    TR1 = 1;        // Start Timer1
}

void uartTx(unsigned char ch)
{
    SBUF = ch;
    while (TI == 0); // Wait for transmit complete
    TI = 0;          // Clear transmit interrupt flag
}

void uartSendString(char* str)
{
    int k = 0;
    while (str[k] != '\0') {
        uartTx(str[k]);
        k++;
    }
}

void main(void){
  s2_lcd_enable = 0;
  delay(10);
  initLCD();
	uartInit();
	
	
	lcd_print("Welcome");

    // Enable slave 2 for initial data
    s2_lcd_enable = 1;
    s2_direction = 0;
    P1 = 0xFF;

    s2_lcd_enable = 0;      // Enable LCD 
    delay(10);
			
		while (1){      
			scan_keypad();
			if(readEnterButton != 0)
			{
				break;
			}
    }
		
		clrscr();
		if(processMode == ENCRYPT)
		{
			dispEncrypt();
			initEncrypt();
			lcd_print(processedBytes);
    	uartSendString(processedBytes);
		}
		else if(processMode == DECRYPT)
		{
				dispDecrypt();
				initDecrypt();
		}
		
		delay(100);
}
