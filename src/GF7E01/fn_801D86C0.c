#include "types.h"

typedef struct {
    u8 pad0[0x44];
    s32 f44;
    s32 f48;
} Obj;

extern u8 lbl_8036C3E8[];

s32 fn_801D86C0(void) {
    Obj **p = (Obj **)(lbl_8036C3E8 + 0x204);
    s32 i;
    s32 ok;

    for (i = 0; i < 8; i++) {
        Obj *o = *p;
        if (o != NULL) {
            if ((u32)(o->f48 - 1) > 3) { ok = 1; } else if (o->f44 != 0) { ok = 0; } else { ok = 1; }
            if (!ok) { return 0; }
        }
        p++;
    }
    return 1;
}
