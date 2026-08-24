#include "config.h"
#include <xc.h>
#include <stdio.h>


#define _XTAL_FREQ 8000000

#define LED     LATDbits.LATD0
#define BUZZER  LATDbits.LATD1

#define THRESHOLD 260
#define TEMPERATURE 120

// ---------------- LCD 16x2 ----------------
#define RS LATBbits.LATB0
#define EN LATBbits.LATB1
#define D4 LATBbits.LATB2
#define D5 LATBbits.LATB3
#define D6 LATBbits.LATB4
#define D7 LATBbits.LATB5

void LCD_EnablePulse(){
    EN = 1;
    __delay_ms(1);
    EN = 0;
    __delay_ms(1);
}

void LCD_SendNibble(unsigned char nibble){
    D4 = (nibble >> 0) & 0x01;
    D5 = (nibble >> 1) & 0x01;
    D6 = (nibble >> 2) & 0x01;
    D7 = (nibble >> 3) & 0x01;
    LCD_EnablePulse();
}

void LCD_Command(unsigned char cmd){
    RS = 0;
    LCD_SendNibble(cmd >> 4);
    LCD_SendNibble(cmd & 0x0F);
    __delay_ms(2);
}

void LCD_Char(unsigned char data){
    RS = 1;
    LCD_SendNibble(data >> 4);
    LCD_SendNibble(data & 0x0F);
    __delay_ms(2);
}

void LCD_Init(){
    TRISB = 0x00;
    LATB = 0x00;

    __delay_ms(20);

    RS = 0;
    LCD_SendNibble(0x03);
    __delay_ms(5);
    LCD_SendNibble(0x03);
    __delay_us(150);
    LCD_SendNibble(0x03);
    __delay_ms(5);

    LCD_SendNibble(0x02);   

    LCD_Command(0x28);     
    LCD_Command(0x0C);     
    LCD_Command(0x06);     
    LCD_Command(0x01);     
    __delay_ms(2);
}

void LCD_String(const char *str){
    while(*str){
        LCD_Char(*str++);
    }
}

void LCD_SetCursor(unsigned char row, unsigned char col){
    unsigned char pos = (row == 1) ? (0x80 + col - 1) : (0xC0 + col - 1);
    LCD_Command(pos);
}

// ---------------- ADC ----------------
void ADC_Init()
{
    ADCON1 = 0x0C;
    ADCON2 = 0xA9;
}

unsigned int ADC_Read(unsigned char channel)
{
    ADCON0 = (channel << 2) | 0x01;
    __delay_us(5);
    ADCON0bits.GO = 1;
    while(ADCON0bits.GO);
    return ((ADRESH << 8) + ADRESL);
}
// ---------------- END ADC ----------------

void main(void)
{
    TRISDbits.TRISD0 = 0;
    TRISDbits.TRISD1 = 0;
    LED = 0;
    BUZZER = 0;
    OSCCON = 0x72;

    LCD_Init();
    ADC_Init();

    unsigned int gas_value;
    unsigned int lm35;

    char temp_str[16];
    char gas_str[16];

 
    LCD_SetCursor(1,1);
    LCD_String("Temp: ");

    LCD_SetCursor(2,1);
    LCD_String("Gas: ");

    while(1)
    {
        gas_value = ADC_Read(1);
        lm35 = ADC_Read(0);

        float temp = (lm35 * 5.0 / 1023.0) * 100.0;
        unsigned int temp_int = (unsigned int)temp;
        unsigned int temp_frac = (unsigned int)((temp - temp_int) * 10);

        LCD_SetCursor(1,7);
        sprintf(temp_str, "%u.%uC   ", temp_int, temp_frac);
        LCD_String(temp_str);


      
        LCD_SetCursor(2,6);
        sprintf(gas_str,"%4u   ", gas_value);
        LCD_String(gas_str);

      
        if(gas_value >= THRESHOLD || temp >= TEMPERATURE)
        {
            LED = 1;
            BUZZER = 1;
        }
        else
        {
            LED = 0;
            BUZZER = 0;
        }

        __delay_ms(500);
    }
} 
