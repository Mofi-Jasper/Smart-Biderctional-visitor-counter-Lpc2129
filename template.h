				#include <LPC21xx.H>
#include "delay.h"

#define LCD_d 0xff<<0
#define RS    1<<11
#define E     1<<10

void LCD_INIT(void);
void LCD_COMMAND(unsigned char);
void LCD_DATA(unsigned char);
void LCD_STRING(unsigned char*);

void LCD_INIT(void)
{
    IODIR0 |= LCD_d | RS | E;

    LCD_COMMAND(0x01);
    LCD_COMMAND(0x02);
    LCD_COMMAND(0x0C);
    LCD_COMMAND(0x38);
}

void LCD_COMMAND(unsigned char c)
{
    IOCLR0 = LCD_d;
    IOSET0 = c;

    IOCLR0 = RS;
    IOSET0 = E;

    delay_ms(2);

    IOCLR0 = E;
}

void LCD_DATA(unsigned char d)
{
    IOCLR0 = LCD_d;
    IOSET0 = d;

    IOSET0 = RS;
    IOSET0 = E;

    delay_ms(2);

    IOCLR0 = E;
}

void LCD_STRING(unsigned char *s)
{
    while(*s)
    {
        LCD_DATA(*s++);
    }
}
