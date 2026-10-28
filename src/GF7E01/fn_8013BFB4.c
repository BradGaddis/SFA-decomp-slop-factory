#include "types.h"

extern u32 Callback_80386598;
extern u32 StopAtNextInt_80386590;
extern char AlarmForTimeout_802DE618[];
extern void OSCreateAlarm(void *alarm);
extern void OSSetAlarm(void *alarm, s64 tick, void *handler);
extern void AlarmHandlerForTimeout_8013B804(void);

#define OS_TIMER_CLOCK (*(volatile unsigned int *)0x800000F8 >> 2)
volatile unsigned int __DIRegs[] : (0xCC006000);

BOOL fn_8013BFB4(u32 subcmd, u32 length, u32 offset, u32 callback)
{
	u32 ticks;

	Callback_80386598 = callback;
	StopAtNextInt_80386590 = FALSE;
	__DIRegs[2] = subcmd | 0xe1000000;
	__DIRegs[3] = offset >> 2;
	__DIRegs[4] = length;
	__DIRegs[7] = 1;
	ticks = 10 * OS_TIMER_CLOCK;
	OSCreateAlarm(AlarmForTimeout_802DE618);
	OSSetAlarm(AlarmForTimeout_802DE618, ticks, AlarmHandlerForTimeout_8013B804);
	return TRUE;
}
