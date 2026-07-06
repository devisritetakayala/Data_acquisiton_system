#include <LPC21xx.H>
#include"header.h"

void lcd_cmd(unsigned char cmd )
{
	unsigned int temp;
	IOCLR1 = 0XFE <<16;
	temp = (cmd &0xf0)<< 16;
	IOSET1 = temp;
	IOCLR1 = 1<<17;
	IOCLR1 = 1<<18;
	IOSET1 = 1<<19;
	delay_ms(2);
	IOCLR1 = 1<<19;

	IOCLR1 = 0XFE <<16;
	temp = (cmd &0x0f)<< 20;
	IOSET1 = temp;
	IOCLR1 = 1<<17;
	IOCLR1 = 1<<18;
	IOSET1 = 1<<19;
	delay_ms(2);
	IOCLR1 = 1<<19;
}

void lcd_data(unsigned char data )
{
	unsigned int temp;
	IOCLR1 = 0XFE <<16;
	temp = (data &0xf0)<< 16;
	IOSET1 = temp;
	IOSET1 = 1<<17;
	IOCLR1 = 1<<18;
	IOSET1 = 1<<19;
	delay_ms(2);
	IOCLR1 = 1<<19;

	IOCLR1 = 0XFE <<16;
	temp = (data &0x0f)<< 20;
	IOSET1 = temp;
	IOSET1 = 1<<17;
	IOCLR1 = 1<<18;
	IOSET1 = 1<<19;
	delay_ms(2);
	IOCLR1 = 1<<19;
}

void lcd_init()
{
	IODIR1 = 0XFE <<16;
	lcd_cmd(0X02); // 4 bit moode
	lcd_cmd(0X28); // enable double line in 4 bit mode
	lcd_cmd(0XE);
	lcd_cmd(0X01);
}


void lcd_string(char *ptr)
{
		while(*ptr)
		{
			lcd_data(*ptr);
			ptr++;
		}
}


int my_atoi(char * num)
{
		int negative_flag = 0, i,result = 0;

		if(*num == '-')
		{
			negative_flag = 1;
			num++;
		}

		for(i=0 ; num[i] ; i++)
		{
			if(num[i]>='0' && num[i]<='9')
						result= result*10+(num[i]-48);
			else
						return result;
		}
		if(negative_flag)
						result = -result ;

			return result;

}


char * itoa(int num)
{
		static char a[100];
		int i=0;
		char *s , *e , t;
			
		if(num == 0)
		{
			a[0] = num+48;
			a[1] = '\0';
			return a;	
		}

		if(num < 0)
		{
			num = -num;
			a[i] = '-';
			i++;
		}

		s=a+i;
		for(; num > 0; i++)
		{
					a[i] = num%10+48;
					num = num /10;
		}
		a[i] = '\0';

		e=s;
		while(*e)
			e++;
			e--;

	while(e>s)
	{
		t=*s;
		*s=*e;
		*e=t;
		e--;
		s++;
	}
	return a;
}
