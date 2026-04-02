#include<lpc21xx.h>
#include"header.h"
void print_date();
extern u8 flag1;
extern u8 arr[13];
 u8 m,h,dt,mo,y;
 	
	char string[35];
int main()
{
	u8 flag2=0;
//	 u8 m,h,dt,mo,y;
	char temp[10];
	char temp1[15];
	char string[80];

  uart0_init(9600);
config_VIC_for_uart0();
 en_uart0_interrupt();
lcd_init();
 i2c_init();
    i2c_byte_write_frame(0xD0,0x1,0x38);
    i2c_byte_write_frame(0xD0,0x2,0x09);
	i2c_byte_write_frame(0xD0,0x4,0x02);
	i2c_byte_write_frame(0xD0,0x5,0x07);
	i2c_byte_write_frame(0xD0,0x6,0x24);
while(1)
{

	lcd_cmd(0x01);
	lcd_cmd(0x80);
	lcd_string("scan your id");
 
	print_date();

if(flag1==1)
{
	flag1=0;
	h=i2c_byte_read_frame(0xD0,0x2);
    m=i2c_byte_read_frame(0xD0,0x1);

	if(h<0x12)
	{
		sprintf(temp,"%d%d:%d%dam",(h/0x10),(h%0x10),(m/0x10),(m%0x10));
	}
	else
	{
	if(h<0x20)
	{
	h=h-0x12;
	sprintf(temp,"%d%d:%d%dpm",(h/0x10),(h%0x10),(m/0x10),(m%0x10));
	}
	else
	{
	h=h-24;
	 	sprintf(temp,"%d%d:%d%dpm",(h/0x10),(h%0x10),(m/0x10),(m%0x10));
	}
	}

	dt=i2c_byte_read_frame(0xD0,0x4);
	mo=i2c_byte_read_frame(0xD0,0x5);
	y=i2c_byte_read_frame(0xD0,0x6);


	sprintf(temp1,"%d%d/%d%d/20%d%d",(dt/0x10),(dt%0x10),(mo/0x10),(mo%0x10),(y/0x10),(y%0x10));

	//strcat(string,temp);	
	 sprintf(string,"%s%s%s",arr,temp,temp1);
	uart0_tx_string(string);
	uart0_tx_string("\r\n");
}
}	
}

void print_date()
{
    char temp4[10];
	char temp5[15];
	h=i2c_byte_read_frame(0xD0,0x2);
    m=i2c_byte_read_frame(0xD0,0x1);
	y=i2c_byte_read_frame(0xD0,0x6);
	mo=i2c_byte_read_frame(0xD0,0x5);
	dt=i2c_byte_read_frame(0xD0,0x4);

	lcd_cmd(0xc0);
	  	if(h<0x12)
	{
		sprintf(temp4,"%d%d:%d%dam",(h/0x10),(h%0x10),(m/0x10),(m%0x10));
	}
	else
	{
	if(h<0x20)
	{
	h=h-0x12;
	sprintf(temp4,"%d%d:%d%dpm",(h/0x10),(h%0x10),(m/0x10),(m%0x10));
	}
	else
	{
	h=h-24;
	 	sprintf(temp4,"%d%d:%d%dpm",(h/0x10),(h%0x10),(m/0x10),(m%0x10));
	   }
	   }
	lcd_string(temp4);

	   	lcd_cmd(0xc8);
	sprintf(temp5,"%d%d/%d%d/%d%d",(dt/0x10),(dt%0x10),(mo/0x10),(mo%0x10),(y/0x10),(y%0x10));
	lcd_string(temp5);

}