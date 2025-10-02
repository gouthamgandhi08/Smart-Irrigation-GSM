#include<LPC21xx.h>

void UART_init(void);
void UART_Tx(unsigned char);
unsigned char UART_Rx(void);
void UART_STR(char*);

void UART_init(void)
{
	PINSEL0=0x05;
	U0LCR=0x83;
	U0DLL=97;
	U0DLM=0;
	U0LCR=0x03;
}

void UART_Tx(unsigned char d)
{
  while(((U0LSR>>5)&1)==0);
     U0THR=d;	
}

unsigned char UART_Rx (void)
{
  while((U0LSR&1)==0);
    return U0RBR;	
}

void UART_STR(char *p)
{
	while(*p!='\0')
	{
		UART_Tx(*p++);
	}
}
