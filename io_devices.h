#ifndef IO_DEVICES_H
#define IO_DEVICES_H

#include "types.h"

void Initinterfaces(void);
void ReadKey(u32 *num);
void DisplayCurrentTime(void);
void displayMedTime(void);

extern s32 rtc_h, rtc_min, rtc_s, rtc_d, rtc_mo, rtc_y, rtc_day;
extern s32 buzzer_h, buzzer_min, buzzer_s;
extern u8 flag;

#endif
