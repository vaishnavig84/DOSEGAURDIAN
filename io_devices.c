#include <LPC21xx.h>
#include "lcd.h"
#include "rtc.h"
#include "KeyPad.h"
#include "delay.h"
#include "types.h"
#include "defines.h"
#include "io_devices.h"

#define LED        12
#define BUZZER     13
#define SW1        14
#define SW2        15

// RTC read
s32 rtc_h, rtc_min, rtc_s, rtc_d, rtc_mo, rtc_y, rtc_day;

// medicine time
s32 buzzer_h = 20, buzzer_min = 27, buzzer_s = 3;
u8 flag = 0;

void Initinterfaces()
{
    IODIR0 |= (1 << LED) | (1 << BUZZER);
    InitLCD();
    RTC_Init();
    KeypadInit();
}

void ReadKey(u32 *num)
{
    u8 key;
    *num = 0;
    while (1)
    {
        key = ReadKeyVal();
        delay_ms(200);
        if (key >= '0' && key <= '9')
        {
            *num = (*num * 10) + (key - 48);
            CharLCD(key);
        }
        else if (key == '*')
        {
            *num /= 10;
            CmdLCD(0x10);
            CharLCD(' ');
            CmdLCD(0x10);
        }
        else if (key == '#')
        {
            break;
        }
    }
}

void displayMedTime()
{
    CmdLCD(0x01);
    CmdLCD(0x80);
    StrLCD("pilltime");
    CmdLCD(0xC0);
    StrLCD("press SW2");
}

void DisplayCurrentTime()
{
    GetRTCTimeInfo(&rtc_h, &rtc_min, &rtc_s);
    DisplayRTCTime(rtc_h, rtc_min, rtc_s);

    GetRTCDateInfo(&rtc_d, &rtc_mo, &rtc_y);
    DisplayRTCDate(rtc_d, rtc_mo, rtc_y);

    GetRTCDay(&rtc_day);
    DisplayRTCDay(rtc_day);
}
