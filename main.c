#include <LPC21xx.H>
#include "header.h"

unsigned char temp=0;
char am_pm_flag = 0, *ptr, flag = 0;
unsigned int light , light_per, pot=0;
char *poter ;
int voltage=0,ambient_temp;
float temper;

CAN1 r1; 


int main()
{
	i2c_init();
	can1_init();	    			  // 12c initialization
	lcd_init();					  // lcd initialization
	uart0_init(9600);			  // uart0 initialization
	spi0_init();
	adc_init();
	lcd_data('A');
	delay_ms(1000);
	lcd_cmd(0x1);				  // to clear the lcd

	i2c_send(0xd0 , 0x0 , 0x55);  // setting seconds
	i2c_send(0xd0 , 0x1 , 0x59);  // setting minutes
	i2c_send(0xd0 , 0x2 , 0x51); //	setting the hours 12 hour mode
	delay_ms(50);

	while(1)
	{
		lcd_cmd(0x80);
		read_rtc();  			// to read the clock
		read_ext_adc(); 		// to read the ldr values
		read_onchip_sensors(); 	// reading the onchip potentiometer and temperature sensor
		can_send(ambient_temp , voltage);
		uart0_tx_string("\r\n");
		delay_ms(200);
	}
}
