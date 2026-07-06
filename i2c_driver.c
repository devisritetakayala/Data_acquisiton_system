#include <LPC21xx.H>
#include "header.h"


void i2c_init (void)
{
	PINSEL0|=0x50;// P0.2->SCL, P0.3->SDA
	I2SCLH = 300;
	I2SCLL = 300; // FREQUENCY SETTING WITH 100 kbps pclk 60 mhz
	I2CONSET = (1<<6); // ENABLE 12C PERIPHEAL
}

#define SI ((I2CONSET>>3)&1)

void i2c_send(unsigned char SA, unsigned char mr, unsigned char data)
{
	// the DS1307 SEND ADDRESS 0XD0
	// start condition
	I2CONSET = (1<<5);   // STA = 1 start bit 
	I2CONCLR = (1<<3);   // SI = 0   enableing the flag
	while(SI == 0);
	I2CONCLR = (1<<5); // STA  = 0;
	if(I2STAT != 0X8)
	{
		uart0_tx_string("\r unable to sent the messeage\n");
		goto out;
	}

	//slave address + write
	I2DAT = SA ;
	I2CONCLR = (1<<3);
	while(SI == 0);
	if(I2STAT == 0X20)
	{
		uart0_tx_string("\r sa is send but no ack received!\n");
		goto out;
	}

	// memory  adress 
	I2DAT = mr;
	I2CONCLR = (1<<3);
	while(SI == 0);
	if(I2STAT == 0X30)
	{
		uart0_tx_string("\r mr sent but no ack!\n");
		goto out;
	}
	// data 
	I2DAT = data;
	I2CONCLR = (1<<3); // SI =0
	while(SI == 0);
	if(I2STAT == 0X30)
	{
		uart0_tx_string("\r data sent but no ack!\n");
		goto out;
	}

out:
	// stop condition 
	I2CONSET = (1<<4); // STO =1 
	I2CONCLR = (1<<3);  // SI = 0	
}

char i2c_receive(unsigned char sa , unsigned char mr)
{
	// the DS1307 RECEIVE ADDRESS 0XD1
	unsigned temp =0;
	// start condition
	I2CONSET = (1<<5);   // STA = 1 start bit 
	I2CONCLR = (1<<3);   // SI = 0   enableing the flag
	while(SI == 0);
	I2CONCLR = (1<<5); // STA  = 0;
	if(I2STAT != 0X8)
	{
		uart0_tx_string("\r unable to sent the messeage\n");
		goto exit;
	}

	//slave address + write
	I2DAT = sa^1 ;
	I2CONCLR = (1<<3);
	while(SI == 0);
	if(I2STAT == 0X20)
	{
		uart0_tx_string("\r sa is send but no ack received!\n");
		goto exit;
	}

	// memory  adress 
	I2DAT = mr;
	I2CONCLR = (1<<3);
	while(SI == 0);
	if(I2STAT == 0X30)
	{
		uart0_tx_string("\r mr sent but no ack!\n");
		goto exit;
	}

	// restart condition
	I2CONSET = (1<<5);   // STA = 1 start bit 
	I2CONCLR = (1<<3);   // SI = 0   enableing the flag
	while(SI == 0);
	I2CONCLR = (1<<5); // STA  = 0;

	// slave address + read
	I2DAT = sa;	  // sa + read
	I2CONCLR = (1<<3); // SI = 0
	while(SI == 0);
	if(I2STAT == 0X48)
	{
		uart0_tx_string("\r sa+R sent but no ack!\n");
		goto exit;
	}
	
	// READ DATA 
	I2CONCLR = (1<<3);
	while(SI == 0);	  // WAITING FOR DATA TO RECEIVE 
	temp = I2DAT;

	// STOP CONDITION
	exit:
	I2CONSET = (1<<4); // STO = 1
	I2CONCLR = (1<<3);  // SI =0
	return temp;	
}
