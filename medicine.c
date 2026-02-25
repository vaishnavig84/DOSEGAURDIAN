#include"medtime.h"
#include"types.h"
#include"delay.h"
#include"lcd.h"
#include"keypad.h"
#include"utils.h"
void EditMedTime()
{	
	 u32 num;
	 u8 key;
	 CmdLCD(0x01);
	 CmdLCD(0x80);
	 StrLCD("1.H 2.M 3.S 4.EXIT");
	 //WRITENIBBLE(IOPIN1,16,0);
	 //while(ColStat());
	 delay_ms(30);
	 key = ReadKeyVal();
	 switch(key)
	 {
	  case '1':
		start1:  CmdLCD(0x01);
	             CmdLCD(0x80);
		         StrLCD("h: ");
				 CmdLCD(0xC0);
		         ReadKey(&num);
				 if(num>=0 && num<24)
				 {
				 CmdLCD(0x01);
				 StrLCD("updated");
				 delay_ms(100);
				 buzzer_h=num;
				 }
				 else
				 {
				 CmdLCD(0x01);
				 StrLCD("invalid");
				 delay_ms(100);
				 goto start1;
				 }
		     return; 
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
				 buzzer_min=num;
				 }
				 else
				 {
				 CmdLCD(0x01);
				 StrLCD("invalid");
				 delay_ms(100);
				 goto start2;
				 }
		     return;   
		         
        case '3':
		start3:  CmdLCD(0x01);
	             CmdLCD(0x80);
		         StrLCD("s: ");
		         ReadKey(&num);
				 CmdLCD(0xC0);
				 if(num>=0 && num<60)
				 {
				 CmdLCD(0x01);
				 StrLCD("updated");
				 delay_ms(100);
				 buzzer_s=num;
				 }
				 else
				 {
				 CmdLCD(0x01);
				 StrLCD("invalid");
				 delay_ms(100);
				 goto start3;
				 }
		       return;   
		
		case '4':CmdLCD(0x01);
		         return;	
	 }

	CmdLCD(0x01);
    StrLCD("Alarm Set");
    delay_ms(800);
}