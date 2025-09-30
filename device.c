#include<lpc21xx.h>
#include "defines2.h"
#include "lcd.h"
#include "delay.h"

#define OP1  4 // P0.4
#define OP2  5 // P0.5
#define EN1_2  6 //P0.6
#define EN3_4  7 // P0.7



void motor(void)
{
	WRITENIBBLE(IODIR0,OP1,15);
	SETBIT(IOPIN0,EN1_2);
	CmdLCD(0x01);
	StrLCD("DOOR OPENING....");
	delay_ms(500);
	SETBIT(IOPIN0,OP2);
	CLRBIT(IOPIN0,OP1);
	delay_ms(5000);
	CLRBIT(IOPIN0,OP1);
	CLRBIT(IOPIN0,OP2);
	CmdLCD(0x01);
	StrLCD("DOOR OPENED");
	delay_ms(1000);
	CmdLCD(0X01);
	StrLCD("DOOR CLOSEING..");
	delay_ms(500);
	SETBIT(IOPIN0,OP1);
	CLRBIT(IOPIN0,OP2);
	delay_ms(5000);
	CLRBIT(IOPIN0,OP1);
	CLRBIT(IOPIN0,OP2);
	CmdLCD(0x01);
	StrLCD("DOOR CLOSED");
	delay_ms(500);

}

