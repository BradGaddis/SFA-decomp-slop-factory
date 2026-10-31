#include "types.h"

extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);
extern void fn_802006A0(u32, void *, u32);
extern u32 lbl_80386C00;
extern u32 lbl_80386C04;
extern u8 lbl_80386C0C;

s32 fn_802002A8(void *arg0, u32 arg1) {
    s32 level;
    u32 flags;

    level = OSDisableInterrupts();
    if (lbl_80386C00 & 0x10000) {
        flags = 0x1000;
    } else {
        flags = 0;
    }
    fn_802006A0(0x1E000 + flags, arg0, (arg1 + 3) & ~3);
    lbl_80386C04 = 0;
    lbl_80386C0C = 0;
    OSRestoreInterrupts(level);
    return 0;
}
