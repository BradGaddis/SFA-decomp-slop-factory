#include "types.h"

typedef struct { u8 pad[0x38]; f32 f38; } Obj;
extern M2C_UNK fn_801F6028();
extern const f32 lbl_80389174;
extern const f32 lbl_80389178;
extern const f32 lbl_8038917C;
extern const f64 lbl_80389180;
extern u8 lbl_802D2590[];
f32 fn_800C3D54(Obj* self) {
    f32 sum;
    s32 i;
    if (!self) return lbl_80389174;
    sum = lbl_80389174;
    for (i = 0; 0x50 > i; i++) {
        sum += (f32) fn_801F6028(*(u32 *) (lbl_802D2590 + i * 4)) / lbl_80389178;
    }
    return (sum / lbl_8038917C) / self->f38;
}
