#include<LPC21xx.h>
#include<stdlib.h>
#include"rtc_edit.h"
#include"types.h"
#include"delay.h"
#include"lcd.h"
#include"utils.h"
#include"keypad.h"
#include"rtc.h"
void EditRTC(void)
{
   u8 key;
	 u32 num;
	 /*GetRTCTimeInfo(&hour,&min,&sec);
   GetRTCDateInfo(&dom,&month,&year);
   GetRTCDay(&dow);*/
	
	 CmdLCD(0x01);
	 CmdLCD(0x80);
	 StrLCD("1.H 2.M 3.S");
	 CmdLCD(0xC0);
	 StrLCD("4.Day 5.d 6.M 7.Y 8.E");
	 
	 //while(ColStat());
	 delay_ms(30);
	 key = ReadKeyVal();
	
	 
	 switch(key)
	 {
		case '1':
		start1:CmdLCD(0x01);
	           CmdLCD(0x80);
		       StrLCD("h: ");
			   CmdLCD(0xC0);
		       ReadKey(&num);
			   if(num>=0 && num<24)
			   {
				 CmdLCD(0x01);
				 StrLCD("updated");
				 delay_ms(100);
				 HOUR=num;
			   }
				 else
			   {
				 CmdLCD(0x01);
				 StrLCD("invalid");
				 delay_ms(100);
				 goto start1;
			   }
		         break;
		case '2':
		  start2:CmdLCD(0x01);
	             CmdLCD(0x80);
		         StrLCD("min: ");
				 CmdLCD(0xC0);
		         ReadKey(&num);
				 if(num>=0 && num<60)
				 {
				 CmdLCD(0x01);
				 StrLCD("updated");
				 delay_ms(100);
				 MIN=num;
				 }
				 else
				 {
				 CmdLCD(0x01);
				 StrLCD("invalid");
				 delay_ms(100);
				 goto start2;
				 }
		    break; 
		         
        case '3':
		start3:CmdLCD(0x01);
	         CmdLCD(0x80);
		       StrLCD("s: ");
		     ReadKey(&num);
				 CmdLCD(0xC0);
				 if(num>=0 && num<60)
				 {
				 CmdLCD(0x01);
				 StrLCD("updated");
				 delay_ms(100);
				 SEC=num;
				 }
				 else
				 {
				 CmdLCD(0x01);
				 StrLCD("invalid");
				 delay_ms(100);
				 goto start3;
				 }
		     break;         
		case '4':
         start4: CmdLCD(0x01);
	             CmdLCD(0x80); 
		         StrLCD("day: ");
		         ReadKey(&num);
				 CmdLCD(0xC0);
				 if(num>=0 && num<7)
				 {
				 CmdLCD(0x01);
				 StrLCD("updated");
				 delay_ms(100);
				 DOW=num;
				 }
				 else
				 {
				 CmdLCD(0x01);
				 StrLCD("invalid");
				 delay_ms(100);
				 goto start4;
				 }
		         break;       
		case '5':
		  start5:CmdLCD(0x01);
	             CmdLCD(0x80);
		         StrLCD("date: ");
		         ReadKey(&num);
				 CmdLCD(0xC0);
				 if(num>0 && num<=31)
				 {
				 CmdLCD(0x01);
				 StrLCD("updated");
				 delay_ms(100);
				 DOM=num;
				 }
				 else
				 {
				 CmdLCD(0x01);
				 StrLCD("invalid");
				 delay_ms(100);
				 goto start5;
				 }
		        break;     
		case '6':
	      start6:CmdLCD(0x01);
	             CmdLCD(0x80);
		         StrLCD("month: ");
		         ReadKey(&num);
				 CmdLCD(0xC0);
				 if(num>0 && num<=12)
				 {
				 CmdLCD(0x01);
				 StrLCD("updated");
				 delay_ms(100);
				 MONTH=num;
				 }
				 else
				 {
				 CmdLCD(0x01);
				 StrLCD("invalid");
				 delay_ms(100);
				 goto start6;
				 }
				 break; 
		case '7':
		  start7:  CmdLCD(0x01);
	             CmdLCD(0x80);
		         StrLCD("year: ");
		         ReadKey(&num);
				 CmdLCD(0xC0);
				 if(num>=2025 && num<2050)
				 {
				 CmdLCD(0x01);
				 StrLCD("updated");
				 delay_ms(100);
				 YEAR=num;
				 }
				 else
				 {
				 CmdLCD(0x01);
				 StrLCD("invalid");
				 delay_ms(100);
				 goto start7;
				 }
		         break;   
		case '8':CmdLCD(0x01);
				     SetRTCTimeInfo(HOUR,MIN,SEC);
             SetRTCDateInfo(DOM,MONTH,YEAR);
             SetRTCDay(DOW);
				     StrLCD("RTC Updated");
             delay_ms(800);
		         return;
   }
    	 
	 
}	