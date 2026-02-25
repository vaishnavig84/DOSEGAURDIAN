#include "menu.h"
#include "lcd.h"
#include "KeyPad.h"
#include "delay.h"
#include "rtc_edit.h"
#include "medtime.h"

void MENU()
{
    u8 key;
    CmdLCD(0x01);
    CmdLCD(0x80);
    StrLCD("1.E.RTC");
    CmdLCD(0xC0);
    StrLCD("2.E.TIME INFO");
    CmdLCD(0x88);
    StrLCD("3.EXIT");

    delay_ms(30);
    key = ReadKeyVal();

    switch (key)
    {
        case '1': EditRTC(); break;
        case '2': EditMedTime(); break;
        case '3': CmdLCD(0x01); break;
        default: break;
    }
}
