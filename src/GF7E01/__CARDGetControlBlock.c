#include "types.h"

typedef struct {
    s32 field_0;
    s32 field_4;
    u8 pad8[0xC8];
    u32 field_D0;
    u8 padD4[0x38];
    u32 field_10C;
} Entry;

extern u8 lbl_802F9820[];
extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);

s32 __CARDGetControlBlock(s32 arg0, void **arg1) {
    s32 ret;
    Entry *p;
    s32 level;

    p = (Entry *) (lbl_802F9820 + arg0 * 0x110);
    if (arg0 < 0 || arg0 >= 2 || p->field_10C == 0) {
        return -0x80;
    }
    level = OSDisableInterrupts();
    if (p->field_0 == 0) {
        ret = -3;
    } else if (p->field_4 == -1) {
        ret = -1;
    } else {
        p->field_4 = -1;
        p->field_D0 = 0;
        *arg1 = p;
        ret = 0;
    }
    OSRestoreInterrupts(level);
    return ret;
}
