#include <LPC21xx.h>
#include "lcd.h"
#include "rtc.h"
#include "delay.h"
#include "types.h"
#include "defines.h"
#include "utils.h"
#include "menu.h"

#define LED        12
#define BUZZER     13
#define SW1        14
#define SW2        15

int main()
{
    u32 miss = 0;

    Initinterfaces();

    SetRTCTimeInfo(20, 27, 00);
    SetRTCDateInfo(24, 12, 2025);
    SetRTCDay(4);

    while (1)
    {
        DisplayCurrentTime();

        if (((IOPIN0 >> SW1) & 1) == 0)
        {
            delay_ms(200);
            MENU();
        }

        if (rtc_h == buzzer_h &&
            rtc_min == buzzer_min &&
            rtc_s == buzzer_s &&
            flag == 0)
        {
            flag = 1;
            miss = 0;
        }

        if (flag)
        {
            IOSET0 = 1 << BUZZER;
            displayMedTime();

            if (((IOPIN0 >> SW2) & 1) == 0)
            {
                IOCLR0 = 1 << BUZZER;
                IOCLR0 = 1 << LED;
                CmdLCD(0X01);
                StrLCD("pill taken");

                flag = 0;
                miss = 0;
                delay_ms(200);
            }
            else
            {
                miss++;
                delay_ms(100);
                if (miss >= 10)
                {
                    IOSET0 = 1 << LED;
                    IOCLR0 = 1 << BUZZER;
                    CmdLCD(0X01);
                    StrLCD("pill missed");
                    flag = 0;
                }
            }
        }
    }
}
