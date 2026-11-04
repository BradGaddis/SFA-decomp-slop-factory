#include "types.h"

typedef struct {
    u8 pad[0x188];
    s32 f188;
} Obj;

extern u32 lbl_8036AAA0;
extern u32 lbl_8036AAAC[];
extern u32 fn_801B4FC4(u32, u32);

u32 fn_801B740C(Obj *o, u32 idx, u32 *out) {
    u32 *tbl;
    s32 v;

    if (o == 0) {
        tbl = lbl_8036AAAC;
    } else {
        lbl_8036AAA0 = (u32) o;
        if (o == 0) {
            v = -1;
        } else if (o->f188 != 2) {
            v = -1;
        } else {
            v = 0;
        }
        if (v != 0) {
            return fn_801B4FC4(0, 0xFF030210);
        }
        tbl = (u32 *) ((u8 *) o + 0x190);
    }
    *out = tbl[idx];
    return 0;
}
