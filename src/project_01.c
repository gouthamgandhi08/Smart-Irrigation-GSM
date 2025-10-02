#include <LPC21xx.h>
#include "UART.h"
#include "LCD.h"

#define SM 23
#define Motor (1 << 26)

void GSM_Sentmsg(char*);

int main()
{
    char on[] = "SOIL DRY: Motor ON";
    char off[] = "SOIL WET: Motor OFF";
    char flag = 0;

    IODIR1 = Motor;        // Set Motor pin as output
    UART_init();           // Initialize UART for GSM
    LCD_init();            // Initialize LCD

    LCD_command(0x80);
    GSM_Sentmsg("GSM IS WROKING");   // Initial test SMS

    while (1)
    {
        // Soil is wet
        if ((((IOPIN1 >> SM) & 1) == 0) && (flag == 1))
        {
            IOCLR1 = Motor;    // Turn OFF motor
            flag = 0;
            GSM_Sentmsg(off);

            LCD_command(0x01);
            LCD_command(0x80);
            LCD_STR("SOIL : WET");
            LCD_command(0xC0);
            LCD_STR("MOTOR OFF");

            while (((IOPIN1 >> SM) & 1) == 0);  // Blocking until soil is dry again
        }
        else
        {
            // Soil is dry
            if (flag == 0)
            {
                IOSET1 = Motor;    // Turn ON motor
                flag = 1;
                GSM_Sentmsg(on);

                LCD_command(0x01);
                LCD_command(0x80);
                LCD_STR("SOIL : DRY");
                LCD_command(0xC0);
                LCD_STR("MOTOR ON");
            }
            while (((IOPIN1 >> SM) & 1) == 1);  // Blocking until soil is wet again
        }
    }
}

// Function to send SMS via GSM module
void GSM_Sentmsg(char *ch)
{
    UART_STR("AT\r\n");
    delay_ms(500);

    UART_STR("AT+CMGF=1\r\n");           // Set text mode
    delay_ms(500);

    UART_STR("AT+CMGS=\"+91xxxxxxxxxx\"\r\n");  // Replace with your phone number
    delay_ms(2000);

    UART_STR(ch);                        // Send message
    UART_Tx(26);                         // CTRL+Z to send SMS
    delay_ms(5000);
}
