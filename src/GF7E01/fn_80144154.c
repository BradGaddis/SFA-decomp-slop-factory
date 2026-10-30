#include "types.h"

extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);
extern u32 lbl_80386748;
extern u32 *lbl_80386750;
extern s32 lbl_8038674C;

u32 fn_80144154(u32 arg0) {
    u32 old;
    s32 level;

    level = OSDisableInterrupts();
    old = lbl_80386748;
    lbl_80386748 = old + arg0;
    *lbl_80386750 = arg0;
    lbl_80386750 = lbl_80386750 + 1;
    lbl_8038674C = lbl_8038674C - 1;
    OSRestoreInterrupts(level);
    return old;
}
