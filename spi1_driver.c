#include <LPC21xx.H>
#include"header.h"
void spi0_init(void){

	IODIR0|=(1<<7);//P0.7 is Out dir

	IOSET0=(1<<7);//diselect slave 

	PINSEL0|=0x1500;//P0.4->SCK0

				//P0.5->MISO0, P0.6->MOSI0			

	S0SPCR=0x20;

	S0SPCCR=15;//1MHz	

}

#define SPIF ((S0SPSR>>7)&1)

//spi transfer function

unsigned char spi0(unsigned char data){

	S0SPDR=data;//data from M->S

	while(SPIF==0);

	return S0SPDR;//data from S->M

}

// mcp3204 driver
unsigned int mcp3204_adc_read(unsigned char ch_num){

	unsigned char byteH,byteL;

	unsigned int result=0;
	unsigned int m =0 ;

	ch_num<<=6;//set ch_num

	

	IOCLR0=(1<<7);//CS0=0

	spi0(0x06);

	byteH=spi0(ch_num);

	byteL=spi0(0x00);

	IOSET0=(1<<7);//CS0=1

	

	byteH&=0x0F;
	uart0_tx((byteH/10)+48);
	uart0_tx((byteH%10)+48);
	uart0_tx(' ');
	uart0_tx((byteL/10)+48);
	uart0_tx((byteL%10)+48);
	uart0_tx_string("\r\n");

	m = ((int)byteH)<<8;
	result=(m)|byteL;

	return result;

}

