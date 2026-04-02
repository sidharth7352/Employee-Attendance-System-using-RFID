 #include<lpc21xx.h>

#include"header.h"
void uart0_init(u32 baud)
{
 int a[]={15,60,30,15,15};
 u32 result=0;
 u32 pclk=a[VPBDIV]*1000000;
 result=pclk/(16*baud);

 PINSEL0|=0X5;
 U0LCR=0X83;
 U0DLL=result&0xFF;
 U0DLM=(result>>8)&0xFF;
 U0LCR=0x03;
 }


#define THRE ((U0LSR>>5)&1)
void uart0_tx(u8 data)
 {
 U0THR=data;
 while(THRE==0);
 }

#define RDR (U0LSR&1)
u8 uart0_rx(void)
{
 while(RDR==0);
 return U0RBR;

}

void uart0_tx_string(unsigned char *ptr)
{
 while(*ptr)
 {
  U0THR=*ptr;
  while(THRE==0);
  ptr++;

 }
}

void uart0_rx_string(s8 *ptr,s32 len)
{
s32 i;
for(i=0;i<len;i++)
{
 while(RDR==0);
 ptr[i]=U0RBR;
 if(ptr[i]=='\r')
 break;
}
ptr[i]='\0';
}

void uart0_tx_integer(u32 a)
{
 unsigned char b[10];
 sprintf(b,"%d",a);
 uart0_tx_string(b);
}