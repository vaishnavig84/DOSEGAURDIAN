#include<LPC21xx.h>
#include"KeyPadDefines.h"

void KeypadInit(void)
{
		IODIR1|=((1<<R0)|(1<<R1)|(1<<R2)|(1<<R3));//P1.16-P1.19 are output pins
}
int ColStat(void)
{
	if(((IOPIN1>>C0)&0xf)==0xf)
		return 1;
	  else
		return 0;
}
char ReadKeyVal(void)
{
		char RowVal,ColVal;
		IOCLR1=15<<R0;
		while(ColStat());
		IOCLR1=1<<R0;IOSET1=((1<<R1)|(1<<R2)|(1<<R3));
		if(((IOPIN1>>C0)&0xf)!=0xf)
		{
			RowVal=0;
			goto ColCheck;
		}
		IOCLR1=15<<R1;
		while(ColStat());
		IOCLR1=1<<R1;IOSET1=((1<<R0)|(1<<R2)|(1<<R3));
		if(((IOPIN1>>C0)&0xf)!=0xf)
		{
			RowVal=1;
			goto ColCheck;
		}
		IOCLR1=15<<R2;
		while(ColStat());
		IOCLR1=1<<R2;IOSET1=((1<<R0)|(1<<R1)|(1<<R3));
		if(((IOPIN1>>C0)&0xf)!=0xf)
		{
			RowVal=2;
			goto ColCheck;
		}
		IOCLR1=15<<R3;
		while(ColStat());
		IOCLR1=1<<R3;IOSET1=((1<<R0)|(1<<R1)|(1<<R2));
		if(((IOPIN1>>C0)&0xf)!=0xf)
			RowVal=3;
	
		ColCheck:
			if(((IOPIN1>>C0)&1)==0)
				ColVal=0;
			else if(((IOPIN1>>C1)&1)==0)
				ColVal=1;
			else if(((IOPIN1>>C2)&1)==0)
				ColVal=2;
			else
				ColVal=3;
				
		while(((IOPIN1>>C0)&0xf)!=0xf);
		//waiting for key release
		return(LUT[RowVal][ColVal]);
}