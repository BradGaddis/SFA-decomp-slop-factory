#include "types.h"

extern u32 lbl_80386C00;
extern s32 lbl_80386C04;
extern u8 lbl_80386C0C;

extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL level);
extern void fn_80200518(u32 *out);
extern void fn_8020077C(u32 *out);

s32 DBQueryData(void)
{
	u32 level;
	u32 value;

	lbl_80386C0C = 0;
	if (lbl_80386C04 == 0) {
		level = OSDisableInterrupts();
		fn_80200518(&value);
		if (value & 1) {
			fn_8020077C(&value);
			value &= 0x1FFFFFFFu;
			if ((value & 0x1F000000) == 0x1F000000) {
				lbl_80386C00 = value;
				lbl_80386C04 = value & 0x7FFF;
				lbl_80386C0C = 1;
			}
		}
		OSRestoreInterrupts(level);
	}
	return lbl_80386C04;
}
