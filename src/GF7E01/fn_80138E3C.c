#include "types.h"

extern BOOL EXILock(s32, u32, void *);
extern BOOL EXIUnlock(s32);
extern BOOL EXISelect(s32, u32, u32);
extern BOOL EXIDeselect(s32);
extern BOOL EXIImm(s32, void *, s32, u32, void *);
extern BOOL EXISync(s32);
extern BOOL fn_80137EF4(s32, u32);
extern void fn_80138000(s32);

s32 fn_80138E3C(s32 chan, u32 dev, u32 *id)
{
    int err;
    u32 cmd;

    if (chan != 2 && dev == 0) {
        if (fn_80137EF4(chan, 0) == 0) {
            return 0;
        }
    }

    err = !EXILock(chan, dev, 0);
    if (err == 0) {
        err = !EXISelect(chan, dev, 0);
        if (err == 0) {
            cmd = 0x20011300;
            err = !EXIImm(chan, &cmd, 4, 1, 0);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, id, 4, 0, 0);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }
        EXIUnlock(chan);
    }

    if (chan != 2 && dev == 0) {
        fn_80138000(chan);
    }

    if (err) {
        return 0;
    }
    if (*id + 0x10000 != 0xFFFF) {
        return 1;
    }
    return 0;
}
