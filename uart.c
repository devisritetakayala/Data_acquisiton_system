#include <LPC21xx.H>
#define THRE 	(U0LSR >> 5 &1)
#define RDR 	(U0LSR &1)

void uart0_init(unsigned int baud)
{
		int a[3]={15,60,30};
		int pclk , result = 0;
		pclk = a[VPBDIV]*1000000;
		result = pclk/(16*baud);

		PINSEL0 |= 0X05;
		U0LCR = 0X83;

		U0DLL = (result & 0xff);
		U0DLM = (result & 0xff00)>>8;
		U0LCR = 0X03;
}

void uart0_tx(unsigned int data)
{
		U0THR =	data;
		while(THRE == 0);
}

unsigned char uart0_rx(void)
{
			while(RDR == 0);
			return U0RBR;
}

void uart0_tx_string(char *ptr)
{
			while(*ptr)
			{
					uart0_tx(*ptr);
					ptr++;
			}
}

char * uart0_rx_string(char *ptr)
{
			static char ch[100];
			int i=0;

			while(1)
			{
					while(RDR == 0);
					if(U0RBR != 13)
						ch[i] = U0RBR;
					else
						break;
					uart0_tx(ch[i]);
					i++;		
			}
			uart0_tx(' ');
			ch[i] = '\0';
			return ch;
}
