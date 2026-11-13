#include "types.h"

typedef struct S_fn_18_3C94_0 {
    u8 pad_000[0x10];
    s32 f_010;
    u8 pad_014[0xEC];
    f32 f_100;
    f32 f_104;
    u8 f_108;
    u8 pad_109[0x3];
    f32 f_10C;
    u8 pad_110[0x5C];
    f32 f_16C;
} S_fn_18_3C94_0;
extern const f32 lbl_18_rodata_110;
extern const f32 lbl_18_rodata_134;
extern const f32 lbl_18_rodata_138;
extern const f32 lbl_18_rodata_13C;
extern const f32 lbl_18_rodata_70;
extern const f32 lbl_18_rodata_74;
extern const f64 lbl_18_rodata_B8;
extern u8 lbl_80385AF4[];

s32 fn_18_3C94(S_fn_18_3C94_0 * __restrict arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    S_fn_18_3C94_0 *self = arg0;
    S_fn_18_3C94_0 *var_r7;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 var_f6;
    u8 *var_r3;
    s32 var_ctr_2;
    s32 var_r4;
    u32 temp_r0;
    u32 var_ctr;
    u32 var_r5;
    s32 temp_r3;

    self->f_104 = M2C_BITWISE(f32, fn_8003C370(lbl_18_rodata_110, lbl_18_rodata_70, lbl_18_rodata_134, lbl_18_rodata_138, M2C_FIELD((*self).f_010, f32 *, 0x100) - self->f_100));
    var_f6 = lbl_18_rodata_74;
    var_r5 = 0x18;
    self->f_100 += self->f_104;
    temp_r0 = (*lbl_80385AF4 * 4) / 5;
    if ((s32) temp_r0 <= 0x18) {
        var_r5 = temp_r0;
    }
    M2C_FIELD((self + (self->f_108 * 4)), f32 *, 0x10C) = (f32) self->f_104;
    self->f_108 += 1;
    if ((s32) self->f_108 >= (s32) var_r5) {
        self->f_108 = 0;
    }
    var_r4 = 0;
    if ((s32) var_r5 > 0) {
        temp_r3 = var_r5 - 8;
        if ((s32) var_r5 > 8) {
            var_r7 = self;
            var_ctr = (u32) (temp_r3 + 7) >> 3U;
            if (temp_r3 > 0) {
                do {
                    var_r4 += 8;
                    temp_f5 = M2C_FIELD(var_r7, f32 *, 0x114);
                    temp_f4 = M2C_FIELD(var_r7, f32 *, 0x118);
                    temp_f3 = M2C_FIELD(var_r7, f32 *, 0x11C);
                    temp_f6 = var_f6 + var_r7->f_10C + M2C_FIELD(var_r7, f32 *, 0x110);
                    temp_f2 = M2C_FIELD(var_r7, f32 *, 0x120);
                    temp_f1 = M2C_FIELD(var_r7, f32 *, 0x124);
                    temp_f0 = M2C_FIELD(var_r7, f32 *, 0x128);
                    var_r7 += 0x20;
                    var_f6 = temp_f6 + temp_f5 + temp_f4 + temp_f3 + temp_f2 + temp_f1 + temp_f0;
                    var_ctr -= 1;
                } while (var_ctr != 0);
            }
        }
        var_r3 = (unsigned char *) (self + (var_r4 * 4));
        var_ctr_2 = var_r5 - var_r4;
        if (var_r4 < (s32) var_r5) {
            do {
                temp_f0_2 = M2C_FIELD(var_r3, f32 *, 0x10C);
                var_r3 += 4;
                var_f6 += temp_f0_2;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    self->f_16C = var_f6 / (f32) var_r5;
    self->f_16C *= lbl_18_rodata_13C;
    return (s32) &lbl_18_rodata_13C;
}
