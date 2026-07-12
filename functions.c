#include <LPC21xx.H>
#include "header.h"

extern unsigned char temp;
extern char am_pm_flag, *ptr;
extern unsigned int light , light_per, pot;
extern char *poter ;
extern int voltage, ambient_temp;
extern float temper;
extern CAN1 r1;
unsigned char h, m,s;

void read_rtc()
{
		lcd_cmd(0x80);
		temp = i2c_receive(0xd1 , 0x2);	 // hour
		h=temp;
		if((temp>>6)&1 == 1)    // to check the 12 or 24 hour mode
		{
			if((temp >> 5)& 1 == 1)   // to check AM or PM
				am_pm_flag  = 1;										// PM
			else
				am_pm_flag  = 2;									// MEANS AM
			temp = temp & 0x1f;
		}
		lcd_data((temp/16)+48);	// hex value so divide by 16
		lcd_data((temp%16)+48);
	 lcd_data(':');
		uart0_tx((temp/16)+48);
		uart0_tx((temp%16)+48);
		uart0_tx(':');

		temp = i2c_receive(0xd1 , 0x1);   // minutes
		m = temp;
		lcd_data((temp/16)+48);
		lcd_data((temp%16)+48);
		lcd_data(':');
		uart0_tx((temp/16)+48);
		uart0_tx((temp%16)+48);
		uart0_tx(':');

		temp = i2c_receive(0xd1 , 0x0);	 // seconds
		s = temp;
		lcd_data((temp/16)+48);
		lcd_data((temp%16)+48);
		uart0_tx((temp/16)+48);
		uart0_tx((temp%16)+48);
		if(am_pm_flag == 1)
		{
		   uart0_tx_string(" PM ");
		   lcd_string(" PM ");
		}
		else if(am_pm_flag == 2)
		{
		   uart0_tx_string(" AM ");
		   lcd_string(" AM ");			
		}
		uart0_tx_string(" ");
		delay_ms(100);
}

void read_ext_adc()
{
	lcd_cmd(0xc0);
	lcd_string("L=");
	uart0_tx_string("ldr=");
	light = mcp3204_adc_read(2);  // reading the ldr data from channel 2
	light = 4095 - light;         // to calculate the light intensity
	light_per = ((float)light/4095)*100; // converting the values in percentage
	if(light_per < 10)       	  // to print 0 before the one digit number 
	lcd_data('0');
	ptr = itoa(light_per);  	  // integer conversion

	lcd_string(ptr);
	lcd_string("% ");	
	uart0_tx_string(ptr);
	uart0_tx_string(" ");
	delay_ms(100);
}

void read_onchip_sensors()
{
	// potentiometer data
	//lcd_cmd(0xc0);
	lcd_string("P=");
	uart0_tx_string("P= ");
	pot = adc_read(2);	   		  // ain2 channel 2 for poteniometer
	voltage = pot*3.3/1023;		  // converting into voltage
	poter = itoa(voltage);
	lcd_string(poter);
	lcd_string("V ");
	uart0_tx_string(poter);
	uart0_tx_string(" ");
	
	
	// temperature data
	lcd_string("T=");
	uart0_tx_string("T= ");
	temper = adc_read(1);	   		  // ain1 channel 1 for temperature
	temper = (temper*3.3)/1023;		  // converting to voltage
	ambient_temp= (temper - 0.5)/0.01;		  // converting into temperature
	poter = itoa(ambient_temp);
	lcd_string(poter);
	lcd_string("c ");
	uart0_tx_string(poter);		 // displaying the temperatuer 
	uart0_tx_string(" ");
	
}


void can_send( int data1, int data2)
{
                  	data1 = data1|(data2<<8)|(light_per<<16);
	data2 = h|(m<<8)|(s<<16);
	r1.id = 0x123;
	r1.rtr = 0;
	r1.byteA = data1;		// 1st byte temp,2nd pot,3d ldr
	r1.byteB = data2;		// hour, min, sec, day 
	r1.dlc = 8;
	can1_tx(r1);
}

