#include "types.h"

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32);

void fn_80148814(u8 *arg0, s32 arg1) {
    s32 level;
    u8 *p;

    level = OSDisableInterrupts();
    p = arg0 + 0x138;
    switch (arg1) {
    case 0:
        *(s16 *) (p + 8) = 2;
        break;
    case 1:
        *(s16 *) (p + 8) = 1;
        break;
    case 2:
        *(s16 *) (p + 8) = 0;
        *(s16 *) (p + 0xA) = 0;
        break;
    case 3:
        *(s16 *) (p + 8) = 0;
        *(s16 *) (p + 0xA) = 1;
        break;
    case 4:
        *(s16 *) (p + 8) = 0;
        *(s16 *) (p + 0xA) = 2;
        break;
    }
    *(u32 *) (arg0 + 0x1C) |= 1;
    OSRestoreInterrupts(level);
}
