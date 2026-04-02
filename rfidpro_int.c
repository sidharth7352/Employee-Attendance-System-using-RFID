#include"header.h"

u8 temp3;


u8 flag1;

u8 arr[13];

void uart0_Handler(void)__irq

{	
 static int i;
int r=U0IIR;
r>>=1&7;
if(r==2){
arr[i]=U0RBR;
  i++;
if(i==12)
{
i=0;
arr[i]=='\0';
flag1=1;
}
//uart0_tx(temp);
 }
VICVectAddr=0;
}


void config_VIC_for_uart0(void)
{
VICIntSelect=0;
VICVectCntl0=6|(1<<5);
VICVectAddr0=(u32)uart0_Handler;
VICIntEnable|=(1<<6);
}

 
void en_uart0_interrupt(void)
{
U0IER=3;
}