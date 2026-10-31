#include "types.h"

typedef struct Obj {
    u8 pad[0xC];
    s32 fC;
} Obj;

s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);

s32 DVDGetCommandBlockStatus(Obj *o)
{
    s32 old;
    s32 v;
    s32 r;

    old = OSDisableInterrupts();
    v = o->fC;
    if (v == 3) {
        r = 1;
    } else {
        r = v;
    }
    OSRestoreInterrupts(old);
    return r;
}
