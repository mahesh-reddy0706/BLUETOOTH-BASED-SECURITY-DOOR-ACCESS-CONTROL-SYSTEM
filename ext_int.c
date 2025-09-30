	#include <lpc21xx.h>
#include "defines2.h"
#include "uart.h"
#include "delay.h"
#include "i2c_defines.h"
#include "i2c_eeprom.h"
#include "lcd.h"
#include<string.h>

#define EINT1_PIN 16     // External Interrupt Pin (P0.16)


void eint1_isr(void) __irq;
void Enable_EINT1(void);
void change_password(void);


extern char buff[100];
    extern unsigned char r_flag,i;

unsigned int count;
u8 stored_pass[5],i_flag=0;
extern u8 r_pass[5];

/*int main()
{
    Enable_EINT1();
    while(1)
    {
        count++; // Main loop running
    }        
} */

// External Interrupt ISR for Password Modification
void eint1_isr(void) __irq
{
   
           // Call function to modify password
    i_flag=1;
	EXTINT = (1 << 0);        // Clear EINT1 interrupt flag
    VICVectAddr = 0;           // Dummy write to acknowledge interrupt
}    


void Enable_EINT1(void)
{
    
    //CFGPIN(PINSEL0, 29, FUNC2);  
    PINSEL1|=0X15400001;
    SETBIT(VICIntEnable, 14);
    VICVectCntl1 = (1 << 5) | 14;  
    VICVectAddr1 = (unsigned)eint1_isr;
    SETBIT(EXTMODE, 0);
   // CLRBIT(EXTPOLAR, 1);
}

// Function to Change Password when Interrupt is Triggered
void change_password(void)
{
    u8 old_pass[5], new_pass[5], confirm_pass[5];
    memset(buff, '\0', 100);
	r_flag=0,i=0;
	CmdLCD(0x01);
    StrLCD("Enter old pass:");
    while (r_flag == 0); // Wait for user input
	CmdLCD(0xc0);
	StrLCD((s8 *)buff);
    r_flag = 0;
	i=0;
    strcpy((char*)old_pass, buff);
    //u8 stored_pass[5];
    i2c_eeprom_seq_read(I2C_SADDR, PASS_ADDR, stored_pass, 4);
    if(strcmp((const char*)old_pass, (const char*)stored_pass) == 0)
    {
        memset(buff, '\0', 100);
		CmdLCD(0x01);
        StrLCD("Enter new pass:");
		CmdLCD(0xc0);
        while (r_flag == 0);
        r_flag = 0;
		i=0;
        strcpy((char*)new_pass, buff);
        memset(buff, '\0', 100);
		CmdLCD(0x01);
        StrLCD("Confirm pass:");
		CmdLCD(0xc0);
        while (r_flag == 0);
        r_flag = 0;
		i=0;
        strcpy((char*)confirm_pass, buff);
        if (strcmp((const char*)new_pass, (const char*)confirm_pass) == 0)
        {
            i2c_eeprom_page_write(I2C_SADDR, PASS_ADDR, new_pass, 4);
			delay_ms(1000);
			i2c_eeprom_seq_read(I2C_SADDR,PASS_ADDR,r_pass,4);
            StrLCD("Pass changed!");
        }
        else
        {
            StrLCD("Mismatch!");
        }
    }
    else
    {
        StrLCD("Wrong old pass!");
    }
    delay_ms(1000);
    CmdLCD(0x01);
}

