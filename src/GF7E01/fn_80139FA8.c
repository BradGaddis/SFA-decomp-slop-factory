#include "types.h"

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32);

__declspec(section ".data") extern u32 Type_80263FD0;

u32 fn_80139FA8(u32 arg0) {
    s32 level;
    u32 *p;
    u32 v;

    level = OSDisableInterrupts();
    v = *(volatile u32 *) 0xCC006438;
    v = v >> ((3 - arg0) * 8);
    if (v & 8) {
        p = &Type_80263FD0 + arg0;
        if ((*p & 0x80) == 0) {
            *p = 8;
        }
    }
    OSRestoreInterrupts(level);
    return v;
}
