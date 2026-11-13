#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct Obj {
    u32 field0;
    u8 pad[0xEC - 4];
    f32 fieldEC;
    f32 fieldF0;
} Obj;
typedef struct Parent {
    Obj *obj;
    u32 val;
} Parent;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
extern "C" const f32 lbl_80387438;
extern "C" const f32 lbl_8038743C;
#define COND (o->fieldEC <= lbl_80387438 || (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1 && M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 6))

extern "C" s32 fn_8003A290(Parent *p, s32 dt) {
    Obj *o;
    void *v;
    v = p->obj;
    o = (Obj *)v;
    if (v == 0) goto Z;
    if (o->field0 != p->val) goto Z;
    goto D;
Z:
    o = 0;
D:
    if (o == 0) { return 0; }
    if (o->fieldF0 > lbl_80387438) { return dt; }
    o->fieldEC = o->fieldEC - (f32)dt;
    if (COND) {
        p->obj = 0;
        p->val = 0;
        return dt;
    }
    o->fieldF0 = (f32)dt / lbl_8038743C;
    return dt;
}
