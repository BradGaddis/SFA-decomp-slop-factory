#include "types.h"

extern M2C_UNK fn_11_3B674();                   /* extern */
extern void fn_11_5C1C();
extern void fn_11_5CDC();
__declspec(section ".data") extern f32 lbl_11_data_B8;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_6F8;
__declspec(section ".data") extern const f32 lbl_11_rodata_718;
__declspec(section ".data") extern f64 lbl_11_rodata_720;
__declspec(section ".data") extern f64 lbl_11_rodata_728;
__declspec(section ".data") extern f32 lbl_11_rodata_730;
__declspec(section ".data") extern f32 lbl_11_rodata_734;
__declspec(section ".data") extern const f32 lbl_11_rodata_738;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385AA8;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B08;
extern u8 lbl_80385C90;

void fn_11_54B8(u8 *arg0) {
    f32 sp18;
    M2C_UNK spC;
    f32 sp8;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 var_f4;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    s16 temp_r3_3;
    s32 temp_r30;
    s32 temp_r3;
    s32 var_r0;
    u32 temp_r3_2;
    u32 temp_ret;

    u8 *sp20;
    u8 *sp1C;
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) - lbl_80385B08);
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x110) != lbl_11_rodata_718) {
        goto block_27;
    }
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) lbl_11_rodata_718;
    temp_f30 = M2C_FIELD(arg0, f32 *, 0x140);
    temp_f31 = M2C_FIELD(arg0, f32 *, 0x13C);
    if (fn_8001DA20(0U, (u32) &spC) == 0) {
        goto block_22;
    }
    fn_8015E8A8(&sp18, &spC, arg0 + 0x130);
    ((s32)0);
    if ((u32) sp1C != -(float) temp_f30) {
        goto block_22;
    }
    ((s32)0);
    if ((u32) sp1C != (float) temp_f30) {
        goto block_22;
    }
    var_f4 = (sp18 * sp18) + ((u32) sp20 * (u32) sp20);
    ((s32)0);
    if (var_f4 != (temp_f31 * temp_f31)) {
        goto block_22;
    }
    if (!(var_f4 > lbl_11_rodata_718)) {
        goto block_7;
    }
    temp_f1 = __frsqrte(var_f4);
    temp_f1_2 = lbl_11_rodata_720 * temp_f1 * -(((f64) var_f4 * (temp_f1 * temp_f1)) - lbl_11_rodata_728);
    temp_f1_3 = lbl_11_rodata_720 * temp_f1_2 * -(((f64) var_f4 * (temp_f1_2 * temp_f1_2)) - lbl_11_rodata_728);
    var_f4 = (f32) ((f64) var_f4 * (lbl_11_rodata_720 * temp_f1_3 * -(((f64) var_f4 * (temp_f1_3 * temp_f1_3)) - lbl_11_rodata_728)));
    goto block_23;
block_7:
    if (!(var_f4 < lbl_11_rodata_718)) {
        goto block_9;
    }
    var_f4 = lbl_80385AA8;
    goto block_23;
block_9:
    sp8 = var_f4;
    temp_r3 = (*( s32 *)(void *)&(sp8)) & 0x7F800000;
    if (temp_r3 == 0x7F800000) {
        goto block_13;
    }
    if (temp_r3 >= 0x7F800000) {
        goto block_19;
    }
    if (temp_r3 == 0) {
        goto block_16;
    }
    goto block_19;
block_13:
    if (!((*( s32 *)(void *)&(sp8)) & 0x7FFFFF)) {
        goto block_15;
    }
    var_r0 = 1;
    goto block_20;
block_15:
    var_r0 = 2;
    goto block_20;
block_16:
    if (!((*( s32 *)(void *)&(sp8)) & 0x7FFFFF)) {
        goto block_18;
    }
    var_r0 = 5;
    goto block_20;
block_18:
    var_r0 = 3;
    goto block_20;
block_19:
    var_r0 = 4;
block_20:
    if (var_r0 != 1) {
        goto block_23;
    }
    var_f4 = lbl_80385AA8;
    goto block_23;
block_22:
    var_f4 = lbl_11_rodata_730;
block_23:
    ((s32)0);
    if (var_f4 >= lbl_11_rodata_718) {
        goto block_27;
    }
    temp_f30_2 = M2C_FIELD(arg0, f32 *, 0x144);
    temp_r30 = M2C_FIELD(arg0, s32 *, 0x94);
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(arg0, s32 *, 0x10), -1, 0x120);
    temp_r3_2 = temp_ret;
    if (temp_r3_2 == 0) {
        goto block_26;
    }
    fn_8002010C(temp_r3_2, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *) (&fn_11_5CDC);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = (int *) (&fn_11_5C1C);
    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0x569;
    M2C_FIELD(temp_r3_2, s8 *, 0xAC) = 3;
    M2C_FIELD(temp_r3_2, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 0xC8) | 0x8000);
    M2C_FIELD(temp_r3_2, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 0xC8) | 0x4000);
    fn_8001F4C0((void *) temp_r3_2, 0x64);
    M2C_FIELD(temp_r3_2, s16 *, 0xE4) = 0;
    M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x120);
    M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x124);
    M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
    M2C_FIELD(temp_r3_2, s32 *, 0x94) = temp_r30;
    M2C_FIELD(temp_r3_2, f32 *, 0x100) = (f32) (lbl_11_rodata_734 * fn_8015F068(temp_r30));
    M2C_FIELD(temp_r3_2, f32 *, 0x108) = (f32) (lbl_11_rodata_734 * fn_8015EFD0(temp_r30));
    M2C_FIELD(temp_r3_2, f32 *, 0x10C) = temp_f30_2;
    M2C_FIELD(temp_r3_2, f32 *, 0x118) = (f32) lbl_11_rodata_718;
    M2C_FIELD(temp_r3_2, s16 *, 0x11C) = -1;
    lbl_11_data_B8 = *((u8 *)&lbl_11_rodata_6F8 + (lbl_80385C90 * 4));
block_26:
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) lbl_11_data_B8;
    M2C_FIELD(arg0, s16 *, 0x14C) = 1;
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) lbl_11_rodata_738;
block_27:
    temp_r3_3 = M2C_FIELD(arg0, s16 *, 0x14C);
    if (temp_r3_3 == 0) {
        goto block_34;
    }
    if (temp_r3_3 <= 0) {
        goto block_32;
    }
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) (M2C_FIELD(arg0, f32 *, 0x148) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x148) < lbl_11_rodata_718)) {
        goto block_34;
    }
    M2C_FIELD(arg0, s32 *, 0x104) = (s32) (M2C_FIELD(arg0, s32 *, 0x104) + (0x18000 / (s32) lbl_80385AF4));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x104) <= 0x4000) {
        goto block_34;
    }
    M2C_FIELD(arg0, s16 *, 0x14C) = -1;
    goto block_34;
block_32:
    M2C_FIELD(arg0, s32 *, 0x104) = (s32) (M2C_FIELD(arg0, s32 *, 0x104) - (0xC000 / (s32) lbl_80385AF4));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x104) >= 0) {
        goto block_34;
    }
    M2C_FIELD(arg0, s32 *, 0x104) = 0;
    M2C_FIELD(arg0, s16 *, 0x14C) = 0;
block_34:
    M2C_FIELD(arg0, s32 *, 0x154) = (s32) (M2C_FIELD(arg0, s32 *, 0x154) + ((s32) (M2C_FIELD(arg0, s32 *, 0x158) * 0x3C) / (s32) lbl_80385AF4));
    M2C_FIELD(arg0, s32 *, 0x150) = (s32) (M2C_FIELD(arg0, s32 *, 0x150) + ((s32) (M2C_FIELD(arg0, s32 *, 0x15C) * 0x3C) / (s32) lbl_80385AF4));
    M2C_FIELD(arg0, s32 *, 0x108) = (s32) ((f32) M2C_FIELD(arg0, s32 *, 0x160) * fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x154)));
    M2C_FIELD(arg0, s32 *, 0x10C) = (s32) ((f32) M2C_FIELD(arg0, s32 *, 0x160) * fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x150)));
    fn_8001FDE0(arg0);
    fn_11_3B674(arg0, M2C_FIELD(arg0, s32 *, 0x100));
    return;
}
