#include<LPC21xx.h>
#include"delay.h"
#include"types.h"
#include"defines.h"
#include"lcd.h"
#define LCD_data 0xff//P0.0-P0.7 are lcd data lines
#define RS 8//RS->P0.8
#define RW 10//RW->P0.9
#define EN 9//EN->P0.10

void InitLCD(void)
{
	//P0.0-P0.10 are for GPIO functionality
	IODIR0|=LCD_data|(1<<RS)|(1<<RW)|(1<<EN);//P0.0-P0.10 should be for output
	delay_ms(20);//min of 15msec req
	CmdLCD(0x30);//Enable 8-bit mode
	delay_ms(8);//min of 5msec
	CmdLCD(0x30);//Enable 8-bit mode
	delay_ms(1);//min. of 160usec
	CmdLCD(0x30);//Enable 8-bit mode
	delay_ms(1);//min. of 160usec
	CmdLCD(0x38);//Enable 8-bit mode with 5*7 font with 2 lines disp
	CmdLCD(0x10);//Turn OFF the disp
	CmdLCD(0x01);//CLR Disp
	CmdLCD(0x06);//Inc cursor after writing everybyte
	CmdLCD(0x0C);//Enable disp with cursor blinking
}
void DispLCD(u8 val)
{
	IOCLR0=1<<RW;//Write operation sel
	WRITEBYTE(IOPIN0,0,val);
	IOSET0=1<<EN;
	delay_us(2);//min of 450 nsec
	IOCLR0=1<<EN;
	delay_ms(2);

}
void CmdLCD(u8 cmd)
{
	IOCLR0=1<<RS;//IR sel
	DispLCD(cmd);
}
void CharLCD(s8 dat)
{
	IOSET0=1<<RS;//DR sel
	DispLCD(dat);
}
void StrLCD(s8 *ptr)
{
	while(*ptr!='\0')
	{
		CharLCD(*ptr);
		ptr++;
	}
	
}
void IntLCD(s32 num)
{
	//itoa conversion
	s8 a[10],i=0;
	if(num==0)
		CharLCD(0+48);
	else
	{
		if(num<0)
		{
			CharLCD('-');
			num=-num;
		}
		while(num)
		{
			a[i++]=num%10+48;//ASCII Val
			num/=10;
		}
		--i;
		for(;i>=0;i--)
			CharLCD(a[i]);
	}
	
}

void WriteToCGRAM(void)
{
	s8 i,a[]={0x00,0x1f,0x11,0x11,0x11,0x1f,0x00,0x00};
	CmdLCD(0x60);//Cur is placed at CGRAM loc
	for(i=0;i<8;i++)
		CharLCD(a[i]);
}
