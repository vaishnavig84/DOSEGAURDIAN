#ifndef MENU_H
#define MENU_H

#include "types.h"

/* global variables (UNCHANGED) */
extern s32 hour,sec,min,dom,month,year,dow;
extern s32 rtc_h,rtc_min,rtc_s,rtc_d,rtc_mo,rtc_y,rtc_day;
extern s32 buzzer_h,buzzer_min,buzzer_s;
extern u8 flag;

/* functions */
void Initinterfaces(void);
void ReadKey(u32* num);
void DisplayCurrentTime(void);
void EditRTC(void);
void EditMedTime(void);
void MENU(void);
void displayMedTime(void);

#endif
