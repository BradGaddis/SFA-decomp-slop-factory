#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct Obj Obj;
typedef struct Vtbl Vtbl;

struct Vtbl {
    u8 pad_00[0x18];
    void (*fn_18)(Obj *self, s32 a, s32 b, s32 *out);
    void (*fn_1C)(Obj *self, s32 a, s32 *in, Vtbl *vt);
    u8 pad_20[4];
    s32 (*fn_24)(Obj *self, s32 a);
};

struct Obj {
    Vtbl *vtbl;
};

typedef struct {
    s32 x;
    s32 y;
} Pair;

u32 fn_801CD020(u32 arg0, u32 arg1, s32 *arg2) {
    u8 *p = (u8 *) arg0 + (arg1 * 0x74);
    Pair b;
    Pair a;
    s32 max;
    Obj *obj;

    arg2[0] = 0;
    arg2[1] = 0;
    arg2[2] = 0;
    arg2[3] = 0;
    arg2[4] = 0;
    arg2[5] = 0;
    arg2[6] = 0;
    obj = *(Obj **) (p + 0x131C);
    if (*(s32 *) (p + 0x130C) == 0 || obj == NULL) {
        return 0;
    }
    max = obj->vtbl->fn_24(obj, 1);
    obj->vtbl->fn_18(obj, 1, 0x7FFFFFFF, (s32 *) &a);
    if (a.y < max) {
        obj->vtbl->fn_18(obj, 1, 0x7FFFFFFF, (s32 *) &b);
        obj->vtbl->fn_1C(obj, 1, (s32 *) &b, obj->vtbl);
    } else {
        b.x = 0;
        b.y = 0;
    }
    obj->vtbl->fn_1C(obj, 1, (s32 *) &a, obj->vtbl);
    arg2[0] = a.x;
    arg2[1] = a.y;
    arg2[2] = b.x;
    arg2[3] = b.y;
    return 0;
}
