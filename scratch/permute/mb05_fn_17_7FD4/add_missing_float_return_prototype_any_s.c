#include "types.h"

typedef struct S_fn_17_7FD4_0 {
    u8 pad_000[0x20];
    s32 f_020;
    u8 pad_024[0xDC];
    s32 f_100;
    u8 pad_104[0x8];
    s32 f_10C;
    f32 f_110;
    u8 pad_114[0xEA];
    u8 f_1FE;
} S_fn_17_7FD4_0;
extern void fn_800D23DC(void *);
extern void fn_800D2718(void *, f32);
extern void fn_800D2EF8(void *, u32);
extern void fn_800D32DC(void *, u32, f32, f32);
extern const f32 lbl_17_rodata_C8;
extern f32 lbl_17_rodata_D0;
extern const f32 lbl_17_rodata_F4;
extern const f64 lbl_17_rodata_120;
extern u8 lbl_17_rodata_13C[];
extern u8 lbl_17_rodata_A0[];
extern u8 lbl_17_rodata_CC[];
extern u8 lbl_802B2900[];

    extern M2C_UNK fn_17_81F4;
s32 fn_17_7FD4(S_fn_17_7FD4_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    u16 s0;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s32 var_r26;
    s32 var_r3;
    u32 temp_r3;

    var_r3 = arg0->f_100;
    if ((u8) M2C_FIELD(var_r3, u8 *, 0x1FE) != 0) {
        *((s32 *) &temp_f27) = lbl_17_rodata_D0;
        temp_f29 = *lbl_17_rodata_CC;
        var_r26 = 0;
        temp_f30 = lbl_17_rodata_C8;
        temp_f31 = lbl_17_rodata_F4;
loop_9:
        var_r3 = arg0->f_100;
        if (var_r26 < (s32) M2C_FIELD(var_r3, u8 *, 0x1FE)) {
            sp38 = M2C_FIELD(lbl_17_rodata_A0, s32 *, 0);
            sp3C = M2C_FIELD(lbl_17_rodata_A0, s32 *, 4);
            sp40 = M2C_FIELD(lbl_17_rodata_A0, s32 *, 8);
            sp8 = 0;
            spC = -1;
            fn_800D335C((u32) &sp10, (u32) &sp8, (u32) arg0, 0xE4U, (u32) &sp38, 0U, 0U, 1U, *lbl_17_rodata_13C);
            sp18 = sp8;
            sp1C = spC;
            fn_800D2EF8(&sp18, (u32) &(*arg0).pad_024[0x1C]);
            sp20 = sp8;
            *((s32 *) &sp24) = spC;
            temp_f26 = temp_f27 * (f32) var_r26;
            fn_800D2718(&sp20, temp_f26 * temp_f29);
            temp_f1 = temp_f26 + temp_f30;
            *((s32 *) &sp28) = sp8;
            *((s32 *) &sp2C) = spC;
            fn_800D32DC(&sp28, 0U, temp_f29 * temp_f1, temp_f29 * (temp_f31 + temp_f1));
            sp30 = sp8;
            sp34 = spC;
            fn_800D23DC(&sp30);
            if ((s32) arg0->f_10C == 0) {
                /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_r3 = fn_8003D1D4((u32) lbl_802B2900, (u32) arg0, -1U, 0x120U);
                if (temp_r3 != 0) {
                    M2C_FIELD(temp_r3, f32 *, 0x110) = temp_f26;
                    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = &fn_17_81F4;
                }
            }
            var_r26 += 1;
            goto loop_9;
        }
    }
    return var_r3;
}
