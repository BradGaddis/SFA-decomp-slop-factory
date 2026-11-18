#include "types.h"
extern u32 fn_80058F50();

typedef struct S_auto_fn_80058D40_text_0 {
    u8 pad_000[0x6];
    u16 f_006;
    u8 pad_008[0x24];
    s32 f_02C;
    u8 pad_030[0x8];
    s32 f_038;
} S_auto_fn_80058D40_text_0;
typedef struct S_auto_fn_80058D40_text_4 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
    u8 pad_00C[0x4];
    f32 f_010;
    f32 f_014;
    f32 f_018;
    f32 f_01C;
    f32 f_020;
    f32 f_024;
    s32 f_028;
    s32 f_02C;
    f32 f_030;
    f32 f_034;
    f32 f_038;
    f32 f_03C;
    s32 f_040;
    s32 f_044;
    u8 pad_048[0x8];
    f32 f_050;
    f32 f_054;
    f32 f_058;
    u8 pad_05C[0x4];
    f32 f_060;
    f32 f_064;
    f32 f_068;
    f32 f_06C;
    f32 f_070;
    f32 f_074;
    s32 f_078;
    s32 f_07C;
    f32 f_080;
    f32 f_084;
    f32 f_088;
    f32 f_08C;
    s32 f_090;
    s32 f_094;
} S_auto_fn_80058D40_text_4;
extern void * fn_8003D1D4();
extern const f32 lbl_80387A98;
extern u8 lbl_802B2900[];

s32 fn_80058D40(S_auto_fn_80058D40_text_0 *arg0, s32 arg1, s32 arg2, s32 arg3, S_auto_fn_80058D40_text_4 *arg4, f32 farg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    s32 var_ctr_2;
    s32 var_r4;
    s32 var_r8;
    u32 temp_r0;
    u32 var_ctr;
    u8 *temp_r3;
    u8 *var_r7;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8003D1D4((u32) lbl_802B2900, (u32) arg0, -1, (s32) (s16) arg4);
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, s32 *, 0x38) = arg2;
        var_r8 = arg1;
        var_r4 = arg2;
        var_r7 = temp_r3 + 0x40;
        if (arg2 > 0) {
            temp_r0 = (u32) arg2 >> 1U;
            var_ctr = temp_r0;
            if (temp_r0 != 0) {
                do {
                    M2C_FIELD(var_r7, s32 *, 0x44) = (s32) (M2C_FIELD(var_r8, s32 *, 0) | 0x10000000);
                    M2C_FIELD(var_r7, f32 *, 0) = (f32) M2C_FIELD(var_r8, f32 *, 4);
                    M2C_FIELD(var_r7, f32 *, 4) = (f32) M2C_FIELD(var_r8, f32 *, 8);
                    M2C_FIELD(var_r7, f32 *, 8) = (f32) M2C_FIELD(var_r8, f32 *, 0xC);
                    M2C_FIELD(var_r7, f32 *, 0x10) = (f32) M2C_FIELD(var_r8, f32 *, 0x10);
                    M2C_FIELD(var_r7, f32 *, 0x14) = (f32) M2C_FIELD(var_r8, f32 *, 0x14);
                    M2C_FIELD(var_r7, f32 *, 0x18) = (f32) M2C_FIELD(var_r8, f32 *, 0x18);
                    M2C_FIELD(var_r7, f32 *, 0x1C) = (f32) M2C_FIELD(var_r8, f32 *, 0x1C);
                    M2C_FIELD(var_r7, f32 *, 0x20) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, f32 *, 0x24) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, s32 *, 0x28) = 0;
                    M2C_FIELD(var_r7, s32 *, 0x2C) = 4;
                    M2C_FIELD(var_r7, f32 *, 0x30) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, f32 *, 0x34) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, f32 *, 0x38) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, f32 *, 0x3C) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, s32 *, 0x40) = arg3;
                    M2C_FIELD(var_r7, s32 *, 0x94) = (s32) (M2C_FIELD(var_r8, s32 *, 0x20) | 0x10000000);
                    M2C_FIELD(var_r7, f32 *, 0x50) = (f32) M2C_FIELD(var_r8, f32 *, 0x24);
                    M2C_FIELD(var_r7, f32 *, 0x54) = (f32) M2C_FIELD(var_r8, f32 *, 0x28);
                    M2C_FIELD(var_r7, f32 *, 0x58) = (f32) M2C_FIELD(var_r8, f32 *, 0x2C);
                    M2C_FIELD(var_r7, f32 *, 0x60) = (f32) M2C_FIELD(var_r8, f32 *, 0x30);
                    M2C_FIELD(var_r7, f32 *, 0x64) = (f32) M2C_FIELD(var_r8, f32 *, 0x34);
                    M2C_FIELD(var_r7, f32 *, 0x68) = (f32) M2C_FIELD(var_r8, f32 *, 0x38);
                    temp_f1 = M2C_FIELD(var_r8, f32 *, 0x3C);
                    var_r8 += 0x40;
                    M2C_FIELD(var_r7, f32 *, 0x6C) = temp_f1;
                    M2C_FIELD(var_r7, f32 *, 0x70) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, f32 *, 0x74) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, s32 *, 0x78) = 0;
                    M2C_FIELD(var_r7, s32 *, 0x7C) = 4;
                    M2C_FIELD(var_r7, f32 *, 0x80) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, f32 *, 0x84) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, f32 *, 0x88) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, f32 *, 0x8C) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, s32 *, 0x90) = arg3;
                    var_r7 += 0xA0;
                    var_ctr -= 1;
                } while (var_ctr != 0);
                var_r4 &= 1;
                if (var_r4 != 0) {
                    goto block_5;
                }
            } else {
block_5:
                var_ctr_2 = var_r4;
                do {
                    M2C_FIELD(var_r7, s32 *, 0x44) = (s32) (M2C_FIELD(var_r8, s32 *, 0) | 0x10000000);
                    M2C_FIELD(var_r7, f32 *, 0) = (f32) M2C_FIELD(var_r8, f32 *, 4);
                    M2C_FIELD(var_r7, f32 *, 4) = (f32) M2C_FIELD(var_r8, f32 *, 8);
                    M2C_FIELD(var_r7, f32 *, 8) = (f32) M2C_FIELD(var_r8, f32 *, 0xC);
                    M2C_FIELD(var_r7, f32 *, 0x10) = (f32) M2C_FIELD(var_r8, f32 *, 0x10);
                    M2C_FIELD(var_r7, f32 *, 0x14) = (f32) M2C_FIELD(var_r8, f32 *, 0x14);
                    M2C_FIELD(var_r7, f32 *, 0x18) = (f32) M2C_FIELD(var_r8, f32 *, 0x18);
                    temp_f1_2 = M2C_FIELD(var_r8, f32 *, 0x1C);
                    var_r8 += 0x20;
                    M2C_FIELD(var_r7, f32 *, 0x1C) = temp_f1_2;
                    M2C_FIELD(var_r7, f32 *, 0x20) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, f32 *, 0x24) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, s32 *, 0x28) = 0;
                    M2C_FIELD(var_r7, s32 *, 0x2C) = 4;
                    M2C_FIELD(var_r7, f32 *, 0x30) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, f32 *, 0x34) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, f32 *, 0x38) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, f32 *, 0x3C) = (f32) lbl_80387A98;
                    M2C_FIELD(var_r7, s32 *, 0x40) = arg3;
                    var_r7 += 0x50;
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        }
        M2C_FIELD(temp_r3, u32 (**)(s32), 0x2C) = fn_80058F50;
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
    }
    return (s32) temp_r3;
}
