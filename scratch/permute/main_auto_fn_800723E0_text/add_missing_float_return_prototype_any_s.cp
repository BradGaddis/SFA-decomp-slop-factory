#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80013160(void *, void *, M2C_UNK);
extern "C" M2C_UNK fn_8001CDA4();

extern "C" M2C_UNK fn_8001475C(void *, M2C_UNK);                    /* extern */
__declspec(section ".data") extern s16 lbl_802BD0A0[];
extern "C" f32 *lbl_80385190;
extern "C" u8 *lbl_803853A0;
extern "C" s32 lbl_80385B14;
extern "C" s16 lbl_80385E2C;
extern "C" const f32 lbl_8038805C;
extern "C" const f32 lbl_80388060;
extern "C" f32 lbl_80388078;

typedef struct {
    u8 pad0[0x50];
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    f32 f60;
    f32 f64;
    f32 f68;
    s16 f6C;
    s16 f6E;
} Obj;

extern "C" u32 fn_800723E0(Obj *o, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 sp[16];
    f32 temp_f0;
    f32 temp_f5;
    f32 t0;
    f32 t1;
    f32 t2;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 temp_r4;
    s32 temp_r3;
    s32 idx;

    fn_8001475C(&sp[3], (u32)&o->pad0[0x38]);
    temp_f5 = o->f68;
    for (temp_r3 = 0; temp_r3 < 9; temp_r3++) {
        sp[3 + temp_r3] = sp[3 + temp_r3] * temp_f5;
    }
    sp[0] = lbl_80385190[0] - o->f5C;
    sp[1] = lbl_80385190[1] - o->f60;
    sp[2] = lbl_80385190[2] - o->f64;
    fn_80013160(&sp[0], &sp[0], (u32)&o->pad0[0x38]);
    temp_f0 = o->f68;
    dx = sp[0] * sp[0];
    dy = sp[1] * sp[1];
    dz = sp[2] * sp[2];
    temp_f0 = temp_f0 * temp_f0;
    dx = dx + dy;
    dx = dz + dx;
    if (dx < temp_f0) {
        *((s32 *) &idx) = lbl_80385B14;
        if (sp[2] > lbl_8038805C) {
            lbl_802BD0A0[idx] |= o->f6C;
        } else {
            lbl_802BD0A0[idx] &= ~o->f6C;
        }
        if (lbl_803853A0 != NULL) {
            M2C_FIELD(lbl_803853A0, u8 *, 0x23D) = (o->f6E & 0xFF);
            if ((s16) o->f6C == 0x800) {
                M2C_FIELD(lbl_803853A0, f32 *, 0x240) = o->f50;
                M2C_FIELD(lbl_803853A0, f32 *, 0x244) = o->f54;
                M2C_FIELD(lbl_803853A0, f32 *, 0x248) = o->f58;
            } else {
                M2C_FIELD(lbl_803853A0, f32 *, 0x240) = -o->f50;
                M2C_FIELD(lbl_803853A0, f32 *, 0x244) = -o->f54;
                M2C_FIELD(lbl_803853A0, f32 *, 0x248) = -o->f58;
            }
        }
    }
    /* add `extern f32 fn_8001CDA4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8001CDA4();
    if (!temp_r3) {
        temp_r4 = lbl_802BD0A0[lbl_80385B14];
        lbl_80385E2C = temp_r4;
        if (lbl_803853A0 != NULL) {
            if ((s8) M2C_FIELD(lbl_803853A0, u8 *, 0x23D) != 0) {
                if (!(temp_r4 & 0xC00)) {
                    t1 = (M2C_FIELD(lbl_803853A0, f32 *, 0x248) * lbl_80385190[0x4C / 4]) + ((M2C_FIELD(lbl_803853A0, f32 *, 0x240) * lbl_80385190[0x44 / 4]) + (M2C_FIELD(lbl_803853A0, f32 *, 0x244) * lbl_80385190[0x48 / 4]));
                    if (t1 > lbl_80388060) {
                        lbl_80385E2C = temp_r4 | 0x400;
                    } else if (t1 < lbl_80388078) {
                        lbl_80385E2C = temp_r4 | 0x800;
                    }
                }
            }
        }
    }
    return (u32) lbl_80385190;
}
