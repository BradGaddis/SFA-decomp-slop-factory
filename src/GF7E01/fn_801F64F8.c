#include "types.h"

u32 fn_801F2934();
u32 fn_801F6AC8(void *);
s32 __flush_buffer(void *, u32);

typedef struct {
    u8 pad0[4];
    u16 pad4 : 2;
    u16 f4b : 3;
    u16 pad5 : 2;
    u16 f4a : 3;
    u16 pad6 : 6;
    u16 pad7;
    u8 f8 : 3;
    u8 pad8 : 5;
    u8 pad9;
    u8 fA;
    u8 padB;
    u8 padC[0xC];
    u32 f18;
    u8 pad1C[0xC];
    s32 f28;
} S;

u32 fn_801F64F8(S *arg0) {
    u32 var_r30;

    if (arg0 == 0) {
        return fn_801F2934();
    }
    if (arg0->fA != 0 || arg0->f4a == 0) {
        return -1;
    }
    if (arg0->f4b == 1) {
        return 0;
    }
    if (arg0->f8 >= 3) {
        arg0->f8 = 2;
    }
    if (arg0->f8 == 2) {
        arg0->f28 = 0;
    }
    if (arg0->f8 != 1) {
        arg0->f8 = 0;
        return 0;
    }
    if (arg0->f4a != 1) {
        var_r30 = 0;
    } else {
        var_r30 = fn_801F6AC8(arg0);
    }
    if (__flush_buffer(arg0, 0) != 0) {
        arg0->fA = 1;
        arg0->f28 = 0;
        return -1;
    }
    arg0->f8 = 0;
    arg0->f18 = var_r30;
    arg0->f28 = 0;
    return 0;
}
