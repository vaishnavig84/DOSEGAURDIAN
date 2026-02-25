#include <LPC21xx.h>
#include "KeyPadDefines.h"

/*---------------------------------------------------------
 Function: KeypadInit
 Purpose : Configure row pins as output
           (P1.16 – P1.19 typically used as R0–R3)
----------------------------------------------------------*/
void KeypadInit(void)
{
    // Set row pins as OUTPUT
    IODIR1 |= ((1<<R0) | (1<<R1) | (1<<R2) | (1<<R3));
}


/*---------------------------------------------------------
 Function: ColStat
 Purpose : Check if any key is pressed
 Return  : 1 -> No key pressed
           0 -> Key pressed
----------------------------------------------------------*/
int ColStat(void)
{
    // Read column pins and check if all are HIGH (no press)
    if(((IOPIN1 >> C0) & 0xf) == 0xf)
        return 1;   // No key pressed
    else
        return 0;   // Some key pressed
}


/*---------------------------------------------------------
 Function: ReadKeyVal
 Purpose : Scan keypad and return pressed key value
 Return  : Corresponding character from LUT
----------------------------------------------------------*/
char ReadKeyVal(void)
{
    char RowVal, ColVal;

    // Clear all rows initially (drive LOW)
    IOCLR1 = 15 << R0;

    // Wait until key is pressed
    while(ColStat());

    /* --------- ROW 0 CHECK --------- */
    IOCLR1 = 1 << R0;                              // Make R0 LOW
    IOSET1 = ((1<<R1) | (1<<R2) | (1<<R3));        // Other rows HIGH

    if(((IOPIN1 >> C0) & 0xf) != 0xf)
    {
        RowVal = 0;
        goto ColCheck;
    }

    /* --------- ROW 1 CHECK --------- */
    IOCLR1 = 15 << R1;
    while(ColStat());
    IOCLR1 = 1 << R1;
    IOSET1 = ((1<<R0) | (1<<R2) | (1<<R3));

    if(((IOPIN1 >> C0) & 0xf) != 0xf)
    {
        RowVal = 1;
        goto ColCheck;
    }

    /* --------- ROW 2 CHECK --------- */
    IOCLR1 = 15 << R2;
    while(ColStat());
    IOCLR1 = 1 << R2;
    IOSET1 = ((1<<R0) | (1<<R1) | (1<<R3));

    if(((IOPIN1 >> C0) & 0xf) != 0xf)
    {
        RowVal = 2;
        goto ColCheck;
    }

    /* --------- ROW 3 CHECK --------- */
    IOCLR1 = 15 << R3;
    while(ColStat());
    IOCLR1 = 1 << R3;
    IOSET1 = ((1<<R0) | (1<<R1) | (1<<R2));

    if(((IOPIN1 >> C0) & 0xf) != 0xf)
        RowVal = 3;


ColCheck:

    /* --------- COLUMN CHECK --------- */
    if(((IOPIN1 >> C0) & 1) == 0)
        ColVal = 0;
    else if(((IOPIN1 >> C1) & 1) == 0)
        ColVal = 1;
    else if(((IOPIN1 >> C2) & 1) == 0)
        ColVal = 2;
    else
        ColVal = 3;

    // Wait until key is released (debounce handling)
    while(((IOPIN1 >> C0) & 0xf) != 0xf);

    // Return mapped key from Lookup Table
    return (LUT[RowVal][ColVal]);
}
