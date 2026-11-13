#include "types.h"

extern void fn_13_168C();
extern void fn_13_16C8();
__declspec(section ".data") extern M2C_UNK lbl_13_bss_8;
__declspec(section ".data") extern f32 lbl_13_rodata_178;
__declspec(section ".data") extern f32 lbl_13_rodata_17C;
extern M2C_UNK lbl_80230734;
extern M2C_UNK lbl_802B2900;

s32 fn_13_1810(s32 arg0, void *arg1) {
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f29;
    f32 temp_f31;
    s16 temp_r28_2;
    s16 var_r27;
    s32 temp_cr0_gt;
    s32 temp_r28;
    u32 temp_ret;
    u32 temp_r3;

    var_r27 = M2C_FIELD(arg1, s16 *, 0x1A);
    temp_f31 = lbl_13_rodata_17C;
loop_3:
    temp_cr0_gt = var_r27 > 0;
    var_r27 -= 1;
    if (temp_cr0_gt) {
        temp_r28 = fn_800203E4(0xFFF) * 0x10;
        temp_f28 = (f32) M2C_FIELD(arg1, s16 *, 0x16) * ((f32) fn_800203E4(0x3E8) / temp_f31);
        temp_f29 = (temp_f28 * fn_8015F068(temp_r28)) + M2C_FIELD(arg1, f32 *, 8);
        temp_f27 = M2C_FIELD(arg1, f32 *, 0xC);
        temp_f28_2 = (temp_f28 * fn_8015EFD0(temp_r28)) + M2C_FIELD(arg1, f32 *, 0x10);
        temp_r28_2 = M2C_FIELD(arg1, s16 *, 2);
        temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400);
        temp_r3 = temp_ret;
        if (temp_r3 != 0) {
            fn_8002010C(temp_r3, 4U, M2C_BITWISE(f32, temp_ret), ((s32)0));
            M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_13_16C8);
            M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_13_168C);
            fn_8001F4C0((void *) temp_r3, 0xA);
            M2C_FIELD(temp_r3, s16 *, 0xE4) = 1;
            M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x64A;
            M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x8000);
            M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x4000);
            M2C_FIELD(temp_r3, f32 *, 0x80) = temp_f29;
            M2C_FIELD(temp_r3, f32 *, 0x84) = temp_f27;
            M2C_FIELD(temp_r3, f32 *, 0x88) = temp_f28_2;
            M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) (fn_800203E4(0x7FFF) * 2);
            M2C_FIELD(temp_r3, f32 *, 0xA4) = (f32) lbl_13_rodata_178;
            M2C_FIELD(temp_r3, f32 *, 0xA0) = (f32) lbl_13_rodata_178;
            M2C_FIELD(temp_r3, f32 *, 0x9C) = (f32) lbl_13_rodata_178;
            M2C_FIELD(temp_r3, s16 *, 0x100) = temp_r28_2;
            fn_800950A4(temp_r3 + 0x104, (u32) &lbl_13_bss_8, (u32) (&lbl_80230734 + 0x34));
            fn_80094D18(temp_r3 + 0x104, 6, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        goto loop_3;
    }
    return 0;
}
