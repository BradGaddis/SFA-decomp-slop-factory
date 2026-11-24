#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} VEC;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} S16VEC;

extern void fn_8015E904(VEC *, VEC *);
extern u32 fn_8015F1BC(f32, f32);
extern void fn_800D335C(void *, void *, s32, s32, void *, void *, s32, s32, f32);
extern void fn_800D2698(void *, void *, s32, s32, s32);
extern void fn_800D21CC(void *, s32);
extern void fn_800D1680(void *, s32, f32);

extern volatile f32 lbl_80385AA8;
extern volatile s32 lbl_80385AF4;
extern u8 lbl_80386170[];

extern const u8 lbl_14_rodata_94[];
extern const u8 lbl_14_rodata_A0[];
extern const f32 lbl_14_rodata_100;
extern const f32 lbl_14_rodata_A8;
extern const f32 lbl_14_rodata_B4;
extern const f32 lbl_14_rodata_C8;
extern const f32 lbl_14_rodata_CC;
extern const f32 lbl_14_rodata_D4;
extern const f32 lbl_14_rodata_D8;
extern const f32 lbl_14_rodata_DC;
extern const f32 lbl_14_rodata_E0;
extern const f32 lbl_14_rodata_E4;
extern const f32 lbl_14_rodata_E8;
extern const f64 lbl_14_rodata_F0;
extern const f64 lbl_14_rodata_F8;

s32 fn_14_AB4(u8 *self) {
    VEC v;
    VEC w;
    S16VEC s;
    u32 q24[2];
    u32 q1C[2];
    u32 q14[2];
    u32 qC[2];
    f32 f8;
    f64 dbl;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f5;
    f32 var_f0;
    f32 var_f0_2;
    f32 ty;
    f32 zz;
    s32 a;
    f32 xx;
    f32 var_f2;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    s32 temp_r3;
    s32 var_r0;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    void *temp_r4;

    temp_r0 = M2C_FIELD(self, u8 *, 0x10E);
    if (temp_r0 != 0) {
        goto block_61;
    }
    if ((u8) M2C_FIELD(self, u8 *, 0xE5) != 0) {
        goto block_49;
    }
    temp_r4 = M2C_FIELD(self, void **, 0xC4);
    if (*(u32 *) temp_r4 != *(u32 *) (self + 0xC8)) {
        goto block_49;
    }
    if (!(((u8) M2C_FIELD(temp_r4, u8 *, 0x10D) >> 6U) & 1)) {
        goto block_49;
    }
    M2C_FIELD(self, u8 *, 0xE5) = 1U;
    temp_r0_2 = M2C_FIELD(self, u8 *, 0xF8);
    if ((s32) temp_r0_2 == 8) {
        goto block_14;
    }
    if ((s32) temp_r0_2 >= 8) {
        goto block_9;
    }
    if ((s32) temp_r0_2 == 6) {
        goto block_12;
    }
    if ((s32) temp_r0_2 >= 6) {
        goto block_13;
    }
    goto block_31;
block_9:
    if ((s32) temp_r0_2 >= 0xD) {
        goto block_31;
    }
    if ((s32) temp_r0_2 >= 0xB) {
        goto block_16;
    }
    goto block_15;
block_12:
    M2C_FIELD(self, f32 *, 0xE8) = (f32) lbl_14_rodata_A8;
    M2C_FIELD(self, f32 *, 0xEC) = (f32) lbl_14_rodata_D4;
    M2C_FIELD(self, f32 *, 0xF0) = (f32) lbl_14_rodata_D8;
    goto block_31;
block_13:
    M2C_FIELD(self, f32 *, 0xE8) = (f32) lbl_14_rodata_DC;
    M2C_FIELD(self, f32 *, 0xEC) = (f32) lbl_14_rodata_A8;
    M2C_FIELD(self, f32 *, 0xF0) = (f32) lbl_14_rodata_C8;
    goto block_31;
block_14:
    M2C_FIELD(self, f32 *, 0xE8) = (f32) lbl_14_rodata_C8;
    M2C_FIELD(self, f32 *, 0xEC) = (f32) lbl_14_rodata_A8;
    M2C_FIELD(self, f32 *, 0xF0) = (f32) lbl_14_rodata_C8;
    goto block_31;
block_15:
    M2C_FIELD(self, f32 *, 0xE8) = (f32) lbl_14_rodata_A8;
    M2C_FIELD(self, f32 *, 0xEC) = (f32) lbl_14_rodata_E0;
    M2C_FIELD(self, f32 *, 0xF0) = (f32) lbl_14_rodata_C8;
    goto block_31;
block_16:
    dbl = -M2C_FIELD(self, f32 *, 0xCC);
    v.x = dbl;
    temp_f2 = (f32) dbl;
    v.y = -M2C_FIELD(self, f32 *, 0xD0);
    v.z = lbl_14_rodata_A8;
    if (!(temp_f2 < lbl_14_rodata_A8)) {
        goto block_18;
    }
    var_f0 = -temp_f2;
    goto block_19;
block_18:
    var_f0 = temp_f2;
block_19:
    if (!(var_f0 < lbl_14_rodata_B4)) {
        goto block_23;
    }
    if (!(temp_f2 < lbl_14_rodata_A8)) {
        goto block_22;
    }
    v.x = lbl_14_rodata_E4;
    goto block_23;
block_22:
    v.x = lbl_14_rodata_B4;
block_23:
    ty = v.y;
    if (!(ty < lbl_14_rodata_A8)) {
        goto block_25;
    }
    var_f0_2 = -ty;
    goto block_26;
block_25:
    var_f0_2 = ty;
block_26:
    if (!(var_f0_2 < lbl_14_rodata_B4)) {
        goto block_30;
    }
    if (!(ty < lbl_14_rodata_A8)) {
        goto block_29;
    }
    v.y = lbl_14_rodata_E4;
    goto block_30;
block_29:
    v.y = lbl_14_rodata_B4;
block_30:
    fn_8015E904(&v, &v);
    M2C_FIELD(self, f32 *, 0xE8) = v.x;
    M2C_FIELD(self, f32 *, 0xEC) = v.y;
    M2C_FIELD(self, f32 *, 0xF0) = (f32) lbl_14_rodata_C8;
block_31:
    w = *(const VEC *) lbl_14_rodata_94;
    a = lbl_80385AF4;
    temp_f5 = M2C_FIELD(self, f32 *, 0xF0);
    temp_f2_2 = lbl_14_rodata_E8 * ((f32) a * (-M2C_FIELD(self, f32 *, 0xE8) * temp_f5));
    w.x = temp_f2_2;
    w.y = lbl_14_rodata_E8 * ((f32) a * (M2C_FIELD(self, f32 *, 0xEC) * temp_f5));
    s = *(const S16VEC *) lbl_14_rodata_A0;
    xx = temp_f2_2 * temp_f2_2;
    zz = w.z * w.z;
    var_f2 = xx + zz;
    if (!(var_f2 > lbl_14_rodata_A8)) {
        goto block_33;
    }
    temp_f1_2 = __frsqrte(var_f2);
    temp_f1_3 = lbl_14_rodata_F0 * temp_f1_2 * -(((f64) var_f2 * (temp_f1_2 * temp_f1_2)) - lbl_14_rodata_F8);
    temp_f1_4 = lbl_14_rodata_F0 * temp_f1_3 * -(((f64) var_f2 * (temp_f1_3 * temp_f1_3)) - lbl_14_rodata_F8);
    var_f2 = (f32) ((f64) var_f2 * (lbl_14_rodata_F0 * temp_f1_4 * -(((f64) var_f2 * (temp_f1_4 * temp_f1_4)) - lbl_14_rodata_F8)));
    goto block_48;
block_33:
    if (!(var_f2 < lbl_14_rodata_A8)) {
        goto block_35;
    }
    var_f2 = lbl_80385AA8;
    goto block_48;
block_35:
    f8 = var_f2;
    temp_r3 = (*(s32 *) (void *) &(f8)) & 0x7F800000;
    switch (temp_r3) {
    case 0x7F800000:
        if ((*(s32 *) (void *) &(f8)) & 0x7FFFFF) {
            var_r0 = 1;
        } else {
            var_r0 = 2;
        }
        break;
    case 0x0:
        if ((*(s32 *) (void *) &(f8)) & 0x7FFFFF) {
            var_r0 = 5;
        } else {
            var_r0 = 3;
        }
        break;
    default:
        var_r0 = 4;
        break;
    }
    if (var_r0 == 1) {
        var_f2 = lbl_80385AA8;
    }
block_48:
    s.x = -fn_8015F1BC(w.y, var_f2);
    s.y = fn_8015F1BC(w.x, w.z);
    fn_800D335C(&q24, lbl_80386170, 0, 0x140, self + 0xD8, &s, 4, 1, lbl_14_rodata_100);
    q1C[0] = M2C_FIELD(&lbl_80386170, s32 *, 0);
    q1C[1] = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D2698(&q1C, &w, 1, 0, M2C_FIELD(&lbl_80386170, s32 *, 0));
    q14[0] = M2C_FIELD(&lbl_80386170, s32 *, 0);
    q14[1] = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D21CC(&q14, 0);
    qC[0] = M2C_FIELD(&lbl_80386170, s32 *, 0);
    qC[1] = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D1680(&qC, -1, lbl_14_rodata_CC);
block_49:
    if ((u8) M2C_FIELD(self, u8 *, 0xFA) != 0) {
        goto block_65;
    }
    if ((u8) M2C_FIELD(self, u8 *, 0xE5) == 0) {
        goto block_57;
    }
    M2C_FIELD(self, u8 *, 0xE5) = 0U;
    temp_r0_3 = M2C_FIELD(self, u8 *, 0x10F);
    if (temp_r0_3 != 0) {
        goto block_53;
    }
    M2C_FIELD(self, u8 *, 0xF8) = 2U;
    goto block_56;
block_53:
    if (temp_r0_3 & 1) {
        goto block_55;
    }
    M2C_FIELD(self, u8 *, 0xF8) = 0xDU;
    goto block_56;
block_55:
    M2C_FIELD(self, u8 *, 0xF8) = 0xEU;
block_56:
    M2C_FIELD(self, u8 *, 0xFA) = 1U;
    M2C_FIELD(self, s8 *, 0xF9) = 1;
    goto block_65;
block_57:
    if ((s32) M2C_FIELD(self, s32 *, 0x114) < 0xF) {
        goto block_59;
    }
    if ((u8) M2C_FIELD(self, u8 *, 0x10F) == 0) {
        goto block_60;
    }
block_59:
    M2C_FIELD(self, s8 *, 0x111) = 1;
    return 1;
block_60:
    M2C_FIELD(self, s8 *, 0x111) = 0;
    M2C_FIELD(self, s8 *, 0x112) = 0;
    M2C_FIELD(self, s32 *, 0x114) = 0;
    M2C_FIELD(self, u8 *, 0xF8) = 3U;
    M2C_FIELD(self, u8 *, 0xFA) = 1U;
    M2C_FIELD(self, s8 *, 0xF9) = 1;
    goto block_65;
block_61:
    if (!(temp_r0 & 1)) {
        goto block_63;
    }
    M2C_FIELD(self, u8 *, 0x10F) = 1U;
    M2C_FIELD(self, u8 *, 0xF8) = 4U;
    goto block_64;
block_63:
    M2C_FIELD(self, u8 *, 0x10F) = 2U;
    M2C_FIELD(self, u8 *, 0xF8) = 5U;
block_64:
    M2C_FIELD(self, u8 *, 0xFA) = 1U;
    M2C_FIELD(self, s8 *, 0xF9) = 1;
    M2C_FIELD(self, u8 *, 0x10E) = 0U;
    M2C_FIELD(self, s8 *, 0x111) = 0;
    M2C_FIELD(self, s8 *, 0x112) = 0;
    M2C_FIELD(self, s32 *, 0x114) = 0;
    M2C_FIELD(self, u8 *, 0xE5) = 0U;
    M2C_FIELD(self, s32 *, 0xF4) = 8;
block_65:
    return 0;
}
