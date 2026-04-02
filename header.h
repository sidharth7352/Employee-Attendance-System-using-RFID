#include<lpc21xx.h>

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned short int u16;

extern void delay_sec(unsigned int sec);
extern void delay_ms(unsigned int ms);

void lcd_data(unsigned char data);
void lcd_cmd(unsigned char cmd);
void lcd_init();

extern void spi0_init(void);
extern u8 spi0(u8 data);

extern void config_VIC_for_uart0(void);
extern void en_uart0_interrupt(void);

extern u16 mcp3204_adc_read(u8 ch_num);

extern void uart0_init(u32 baud);
extern void uart0_tx(u8 data);
extern u8 uart0_rx(void);
extern void uart0_tx_integer(u32 a);
extern void uart0_tx_string(unsigned char *ptr);

extern void adc_init();
extern u16 adc_read(u8 ch_num);

extern void config_vic_for_eint0(void);
extern void en_eint0_interrupt(void);

extern void i2c_init(void);
extern void i2c_byte_write_frame(u8 sa,u8 mr,u8 data);
extern u8 i2c_byte_read_frame(u8 sa,u8 mr);