#pragma ppc_unroll_factor_limit 1
#include "types.h"

void fn_8015E8A8(void *, void *, void *);
f32 fn_8015ECE4(void *);
void fn_8015E904(void *, void *);
u32 fn_800259EC(void *, void *);
f32 fn_80061F84(void *, void *, void *, u32, u32, f32, f32);

extern const f32 lbl_80387088;

u32 fn_80025774(u32 arg0, u32 arg1) {
    u8 sp8[0x48];
    f32 f31;
    u32 var_r31;
    u32 t;
    void *fp;

    fn_8015E8A8(sp8, (void *) (arg0 + 0x10), (void *) (arg0 + 4));
    f31 = fn_8015ECE4(sp8);
    fn_8015E904(sp8, sp8);
    if ((var_r31 = fn_800259EC((void *) arg0, (void *) arg1)) != 0) {
        f31 *= M2C_FIELD(arg1, f32 *, 4);
    }
    if (fn_80061F84((void *) (arg0 + 4), sp8, sp8 + 0xC, M2C_FIELD(arg0, u32 *, 0),
                    0x2810U, M2C_FIELD(arg0, f32 *, 0x1C), f31) >= lbl_80387088) {
        var_r31 = *(u32 *) (sp8 + 0x3C);
        M2C_FIELD(arg1, u32 *, 0) = var_r31;
        M2C_FIELD(arg1, f32 *, 8) = *(f32 *) (sp8 + 0x20);
        M2C_FIELD(arg1, f32 *, 0xC) = *(f32 *) (sp8 + 0x24);
        M2C_FIELD(arg1, f32 *, 0x10) = *(f32 *) (sp8 + 0x28);
        M2C_FIELD(arg1, f32 *, 0x14) = *(f32 *) (sp8 + 0x14);
        M2C_FIELD(arg1, f32 *, 0x18) = *(f32 *) (sp8 + 0x18);
        M2C_FIELD(arg1, f32 *, 0x1C) = *(f32 *) (sp8 + 0x1C);
        M2C_FIELD(arg1, f32 *, 4) = (f31 - *(f32 *) (sp8 + 0x38)) / f31;
        M2C_FIELD(arg1, s8 *, 0x20) = (s8) *(s16 *) (sp8 + 0x12);
        if (var_r31 == 0 || !(M2C_FIELD(var_r31, u8 *, 5) & 2)) {
            var_r31 = 0xFFFFFFFFU;
        } else {
            t = M2C_FIELD(arg1, u32 *, 0);
            if (t != 0 && (M2C_FIELD(t, u8 *, 5) & 2) && M2C_FIELD(t, u32 *, 0) != 0xFFFFFFFFU
                && (fp = M2C_FIELD(t, void **, 0xC4)) != NULL
                && (u16) M2C_FIELD(arg0, u16 *, 0x28) < 0xA8U) {
                ((void (*)(u32, u32, u32)) fp)(t, arg0, arg1);
            }
        }
    } else if (var_r31 != 0) {
        t = M2C_FIELD(arg1, u32 *, 0);
        if (t != 0 && (M2C_FIELD(t, u8 *, 5) & 2) && M2C_FIELD(t, u32 *, 0) != 0xFFFFFFFFU
            && (fp = M2C_FIELD(t, void **, 0xC4)) != NULL
            && (u16) M2C_FIELD(arg0, u16 *, 0x28) < 0xA8U) {
            ((void (*)(u32, u32, u32)) fp)(t, arg0, arg1);
        }
    } else {
        var_r31 = 0;
    }
    return var_r31 != 0;
}
