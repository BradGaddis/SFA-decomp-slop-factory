#include "types.h"

typedef struct Obj {
    u8 pad[0x920];
    s32 unk920;
} Obj;

extern u32 lbl_8021A6D0[];
extern s32 fn_801CEA44(Obj* o);
extern u32 fn_801CEB3C(s32 a, s32 b);

u32 fn_801D9CFC(Obj* o, u32* out)
{
    s32 idx;

    *out = -1;
    if (fn_801CEA44(o) != 0) {
        return fn_801CEB3C(0, -0xFFFEE5);
    }
    idx = o->unk920;
    if (idx == 0) {
        return 0;
    }
    *out = lbl_8021A6D0[idx];
    return 0;
}
