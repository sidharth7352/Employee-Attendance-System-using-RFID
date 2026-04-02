#include<lpc21xx.h>
#include"header.h"

void lcd_data(u8 data)
{
//higher nibble data
unsigned int temp;
IOCLR1=0x00FE0000; //clear all gpio pins
temp=(data & 0xF0)<<16; //write binary value on temp
IOSET1=temp;
IOSET1=1<<17;  // RS=1
IOCLR1=1<<18; // RW=0
IOSET1=1<<19; // EN=1
delay_ms(2);

IOCLR1=1<<19; // EN=0


//lower nibble

IOCLR1=0x00FE0000;//clear all gpio pins

temp=(data & 0x0f)<<20;

IOSET1=temp;

IOSET1=1<<17;

IOCLR1=1<<18;

IOSET1=1<<19;

delay_ms(2);

IOCLR1=1<<19;

}


void lcd_cmd(u8 cmd)

{

//higher nibble

unsigned int temp;

IOCLR1=0x00FE0000;

temp=(cmd & 0xF0)<<16;

IOSET1=temp;

IOCLR1=1<<17; //RS=0

IOCLR1=1<<18;

IOSET1=1<<19;

delay_ms(2);

IOCLR1=1<<19;


//lower nibble

IOCLR1=0x00FE0000;

temp=(cmd & 0x0F)<<20;

IOSET1=temp;

IOCLR1=1<<17;

IOCLR1=1<<18;

IOSET1=1<<19;

delay_ms(2);

IOCLR1=1<<19;

}


void lcd_init()

{

IODIR1=0x00FE0000;

PINSEL2|=0X0;

IOCLR1=1<<19;

lcd_cmd(0x02); //enable 4 bit mode

lcd_cmd(0x28);// enable lcd 4 bit mode

lcd_cmd(0x0e); //cursor

}


void lcd_string(char*ptr)
{
	while(*ptr)
	{
	lcd_data(*ptr);
	ptr++;
	}
}

void lcd_integer(int num)
{
int a[10];
	int i=0;
	while(num>0)
	{
		a[i]=num%10+48;

		num=num/10;

		i++;

	}

		for(i=i-1;i>=0;i--)

		{

			lcd_data(a[i]);

		}

	}


void lcd_cgram()

{

	int i;

	unsigned char s[10]={0x14,0x14,0x14,0x1f,0x05,0x05,0x05,0x00};

	lcd_cmd(0x40);

	for(i=0;i<8;i++)

	{

		lcd_data(s[i]);

	}

}





