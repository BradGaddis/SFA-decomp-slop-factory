#include <dolphin.h>
#include <dolphin/dvd.h>
#include "__dvd.h"
#include "__os.h"


struct __wf_shim_0 {
    u8 _pad_AlarmForTimeout[104];
    OSAlarm AlarmForTimeout;
};
extern struct __wf_shim_0 CommandList_802DE5B0;

void AlarmHandlerForTimeout_8013B804(OSAlarm* alarm, OSContext* context);
extern DVDLowCallback Callback_80386598;
extern volatile BOOL lbl_803865D0;
extern u32 lbl_80386594;
extern OSTime lbl_803865C8;
extern volatile BOOL StopAtNextInt_80386590;

static inline void SetTimeoutAlarm(struct __wf_shim_0* __wf_p0, OSTime timeout);

static inline void SetTimeoutAlarm(struct __wf_shim_0* __wf_p0, OSTime timeout) {
	OSCreateAlarm(&__wf_p0->AlarmForTimeout);
	OSSetAlarm(&__wf_p0->AlarmForTimeout, timeout, AlarmHandlerForTimeout_8013B804);
}

void fn_8013B874(void* address, u32 length, u32 offset, DVDLowCallback callback) {
    struct __wf_shim_0* __wf_p0 = &CommandList_802DE5B0;
	Callback_80386598 = callback;
	StopAtNextInt_80386590 = FALSE;
	lbl_803865D0 = TRUE;
	lbl_803865C8 = __OSGetSystemTime();

	__DIRegs[2] = 0xa8000000;
	__DIRegs[3] = offset / 4;
	__DIRegs[4] = length;
	__DIRegs[5] = (u32)address;
	__DIRegs[6] = length;
	lbl_80386594 = length;
	__DIRegs[7] = 3;

	if (length > 0xa00000) {
		SetTimeoutAlarm(__wf_p0, OSSecondsToTicks(20));
	} else {
		SetTimeoutAlarm(__wf_p0, OSSecondsToTicks(10));
	}
}
