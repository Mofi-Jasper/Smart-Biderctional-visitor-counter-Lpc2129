#include <LPC21xx.H>
#include "template.h"

volatile int count = 0;

int manual_mode = 0;
int fan_status = 0;

int old_count = -1;
int old_fan = -1;
int old_mode = -1;
int lcd_old_count = -1;

// OUTPUT PINS - ACTIVE LOW
#define LED  (1<<14)
#define FAN  (1<<15)
#define BUZ  (1<<17)

// INPUT PINS
#define S1   (1<<12)
#define S2   (1<<13)

// EINT0 INTERRUPT
void Eint0_isr(void) __irq
{
    count = 0;

    EXTINT = (1<<0);

    VICVectAddr = 0;
}

// UART1 INITIALIZATION
void UART1_INIT(void)
{
    PINSEL0 &= ~(0xF<<16);
    PINSEL0 |= (0x5<<16);

    U1LCR = 0x83;
    U1DLL = 97;
    U1DLM = 0;
    U1LCR = 0x03;
}

// UART TRANSMIT
void UART1_TX(char data)
{
    while((U1LSR & (1<<5)) == 0);

    U1THR = data;
}

// SEND STRING
void UART1_STRING(char *s)
{
    while(*s)
    {
        UART1_TX(*s++);
    }
}

// SEND COUNT
void UART1_NUMBER(int n)
{
    if(n >= 10)
        UART1_TX('0' + n/10);

    UART1_TX('0' + n%10);
}

// SEND STATUS TO BLUETOOTH
void SEND_STATUS(void)
{
    UART1_STRING("COUNT=");

    UART1_NUMBER(count);

    UART1_TX('\r');
    UART1_TX('\n');

    if(count >= 5)
    {
        UART1_STRING("FULL CAPACITY");
        UART1_TX('\r');
        UART1_TX('\n');
    }

    if(fan_status)
        UART1_STRING("FAN=ON");
    else
        UART1_STRING("FAN=OFF");

    UART1_TX('\r');
    UART1_TX('\n');

    if(manual_mode)
        UART1_STRING("MODE=MANUAL");
    else
        UART1_STRING("MODE=AUTO");

    UART1_TX('\r');
    UART1_TX('\n');

    UART1_TX('\r');
    UART1_TX('\n');
}

int main()
{
    char ch;

    // EINT0 CONFIGURATION
    PINSEL1 &= ~(3<<0);
    PINSEL1 |= (1<<0);

    VICIntSelect = 0;

    VICVectCntl0 = (1<<5) | 14;
    VICVectAddr0 = (unsigned long)Eint0_isr;

    EXTMODE = 0x01;
    EXTPOLAR = 0x00;

    VICIntEnable = (1<<14);

    // UART INITIALIZATION
    UART1_INIT();

    // GPIO CONFIGURATION
    PINSEL0 &= ~((3U<<28) | (3U<<30));
    PINSEL1 &= ~(3<<2);

    // OUTPUT CONFIGURATION
    IODIR0 |= LED | FAN | BUZ;

    // INPUT CONFIGURATION
    IODIR0 &= ~(S1 | S2);

    // INITIAL OUTPUT STATE
    IOSET0 = LED | FAN | BUZ;

    // LCD INITIALIZATION
    LCD_INIT();

    while(1)
    {
        // PERSON ENTERING: S1 FIRST, THEN S2

        if((IOPIN0 & S1) == 0)
        {
            delay_ms(50);

            if((IOPIN0 & S1) == 0)
            {
                while((IOPIN0 & S2) != 0);

                delay_ms(50);

                if((IOPIN0 & S2) == 0)
                {
                    count++;
                }

                while((IOPIN0 & S1) == 0 ||
                      (IOPIN0 & S2) == 0);
            }
        }

        // PERSON LEAVING: S2 FIRST, THEN S1

        else if((IOPIN0 & S2) == 0)
        {
            delay_ms(50);

            if((IOPIN0 & S2) == 0)
            {
                while((IOPIN0 & S1) != 0);

                delay_ms(50);

                if((IOPIN0 & S1) == 0)
                {
                    if(count > 0)
                        count--;
                }

                while((IOPIN0 & S1) == 0 ||
                      (IOPIN0 & S2) == 0);
            }
        }

        // BLUETOOTH RECEIVE

        if(U1LSR & 0x01)
        {
            ch = U1RBR;

            if(ch == '1')
            {
                manual_mode = 1;
                fan_status = 1;
            }
            else if(ch == '0')
            {
                manual_mode = 1;
                fan_status = 0;
            }
            else if(ch == 'A')
            {
                manual_mode = 0;
            }
        }

        // LED AND BUZZER CONTROL

        if(count >= 5)
        {
            IOCLR0 = LED | BUZ;
        }
        else if(count > 0)
        {
            IOCLR0 = LED;
            IOSET0 = BUZ;
        }
        else
        {
            IOSET0 = LED | BUZ;
        }

        // FAN CONTROL

        if(manual_mode)
        {
            if(fan_status)
                IOCLR0 = FAN;
            else
                IOSET0 = FAN;
        }
        else
        {
            if(count > 0)
            {
                IOCLR0 = FAN;
                fan_status = 1;
            }
            else
            {
                IOSET0 = FAN;
                fan_status = 0;
            }
        }

        // LCD DISPLAY

        if(count != lcd_old_count)
        {
            LCD_COMMAND(0x01);
            delay_ms(5);

            LCD_COMMAND(0x80);

            if(count >= 5)
            {
                LCD_STRING("FULL CAPACITY");
            }
            else
            {
                LCD_STRING("PERSON COUNT =");
                LCD_DATA(count + '0');
            }

            lcd_old_count = count;
        }

        // BLUETOOTH TRANSMISSION

        if(count != old_count ||
           fan_status != old_fan ||
           manual_mode != old_mode)
        {
            SEND_STATUS();

            old_count = count;
            old_fan = fan_status;
            old_mode = manual_mode;
        }
    }
}
