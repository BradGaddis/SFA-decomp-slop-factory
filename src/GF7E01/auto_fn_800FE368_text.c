#include "types.h"

typedef struct {
    u8 pad0[0x18];
    u16 f18;
    u8 pad2[0x1E];
} Entry;

extern Entry lbl_802D94D0[];
extern void fn_800FCBEC(s32, u16);
extern void fn_800FE4A0(s32, u16);

void fn_800FE368(s32 arg0) {
    Entry *e;
    u16 v;

    if (arg0 < 0 || arg0 >= 4) {
        return;
    }
    e = &lbl_802D94D0[arg0];
    e->f18 = e->f18 - 1;
    v = e->f18;
    if (v == 2) {
        e->f18 = v - 1;
    } else if (v == 0) {
        e->f18 = 3;
    }
    fn_800FE4A0(arg0, e->f18);
    fn_800FCBEC(arg0, e->f18);
}
