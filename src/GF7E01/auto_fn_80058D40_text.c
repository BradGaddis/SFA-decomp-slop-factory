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

typedef struct S_out_entry {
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
} S_out_entry;

typedef struct S_in_entry {
    s32 f_000;
    f32 f_004;
    f32 f_008;
    f32 f_00C;
    f32 f_010;
    f32 f_014;
    f32 f_018;
    f32 f_01C;
} S_in_entry;

extern void *fn_8003D1D4(void *, void *, s32, s16);
extern const f32 lbl_80387A98;
extern u8 lbl_802B2900[];

s32 fn_80058D40(S_auto_fn_80058D40_text_0 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 farg0) {
    u8 *temp_r3;
    S_out_entry *out;
    S_in_entry *in;
    s32 i;

    temp_r3 = fn_8003D1D4(lbl_802B2900, arg0, -1, (s16) arg4);
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, s32 *, 0x38) = arg2;
        in = (S_in_entry *) arg1;
        out = (S_out_entry *) (temp_r3 + 0x40);
        for (i = 0; i < arg2; i++) {
            out->f_044 = in->f_000 | 0x10000000;
            out->f_000 = in->f_004;
            out->f_004 = in->f_008;
            out->f_008 = in->f_00C;
            out->f_010 = in->f_010;
            out->f_014 = in->f_014;
            out->f_018 = in->f_018;
            out->f_01C = in->f_01C;
            out->f_020 = lbl_80387A98;
            out->f_024 = lbl_80387A98;
            out->f_028 = 0;
            out->f_02C = 4;
            out->f_030 = lbl_80387A98;
            out->f_034 = lbl_80387A98;
            out->f_038 = lbl_80387A98;
            out->f_03C = lbl_80387A98;
            out->f_040 = arg3;
            in++;
            out++;
        }
        M2C_FIELD(temp_r3, u32 (**)(s32), 0x2C) = fn_80058F50;
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
    }
    return (s32) temp_r3;
}