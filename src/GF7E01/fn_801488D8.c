#include "types.h"

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32);

u32 fn_801488D8(u8 *arg0, u16 arg1) {
    s32 level;

    level = OSDisableInterrupts();
    *(s16 *) (arg0 + 0x146) = arg1;
    *(u32 *) (arg0 + 0x1C) |= 4;
    if (arg1 == 0) {
        *(s32 *) (arg0 + 0x20) = 1;
    }
    return OSRestoreInterrupts(level);
}
