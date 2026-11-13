#include "types.h"

extern M2C_UNK memset();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_803870B8;
extern const f32 lbl_803870C8;
extern const f32 lbl_803870D8;

    extern M2C_UNK fn_800264B8;
u32 fn_800269D0(u32 arg0) {
    s8 sp3A;
    s16 sp38;
    s32 sp34;
    s8 sp30;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    s32 temp_r31;
    M2C_UNK sp8;
    M2C_UNK *var_r3;
    f32 temp_f1;
    s32 sp10;
    u16 temp_r28;
    u16 temp_r30;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_ret;
    void *temp_r28_2;
    void *temp_r3;

    temp_r28 = M2C_FIELD(arg0, u16 *, 0x138);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) lbl_803870B8;
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x150) != lbl_803870B8) {
        goto block_4;
    }
    if (temp_r28 >= 4U) {
        goto block_4;
    }
    if ((s32) M2C_FIELD(((u8 *)&lbl_802A2B60 + (temp_r28 * 0x48)), u8 *, 0xD) == 1) {
        goto block_4;
    }
    M2C_FIELD(arg0, f32 *, 0xE0) = (f32) lbl_803870B8;
block_4:
    fn_800267A4(arg0);
    var_r3 = M2C_FIELD(arg0, M2C_UNK **, 0);
    if ((u32) (var_r3 + 0x10000) != 0xFFFF) {
        goto block_7;
    }
    if (temp_r28 >= 4U) {
        goto block_19;
    }
    temp_r3 = (u8 *)&lbl_802A2B60 + (temp_r28 * 0x48);
    M2C_FIELD(temp_r3, s8 *, 0xD) = 0;
    return (u32) temp_r3;
block_7:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x154) != 1) {
        goto block_19;
    }
    if (temp_r28 >= 4U) {
        goto block_10;
    }
    var_r3 = (int *) ((u8 *)&lbl_802A2B60 + (temp_r28 * 0x48));
    M2C_FIELD(var_r3, s8 *, 0xD) = 0;
block_10:
    temp_r31 = M2C_FIELD(arg0, s32 *, 0x134);
    temp_r30 = M2C_FIELD(arg0, u16 *, 0x138);
    if (temp_r31 < 0) {
        goto block_19;
    }
    if (temp_r31 >= 0xA8) {
        goto block_19;
    }
    if (temp_r31 == 0x17) {
        goto block_14;
    }
    if (temp_r31 != 0x20) {
        goto block_17;
    }
block_14:
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, s32 *, 0x18C), -1, 0x400);
    temp_r3_2 = temp_ret;
    if (temp_r3_2 == 0) {
        goto block_16;
    }
    /* add `extern f32 fn_8001F194(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_3 = fn_8001F194((u32) (u16) temp_r31, (u32) (u64) temp_ret);
    M2C_FIELD(temp_r3_2, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_800264B8);
    M2C_FIELD(temp_r3_2, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0xC0) = temp_r31;
    M2C_FIELD(temp_r3_2, u16 *, 0xD4) = temp_r30;
    M2C_FIELD(temp_r3_2, f32 *, 0xC4) = (f32) lbl_803870B8;
    M2C_FIELD(temp_r3_2, f32 *, 0xC8) = (f32) lbl_803870D8;
    M2C_FIELD(temp_r3_2, f32 *, 0xCC) = (f32) lbl_803870B8;
    M2C_FIELD(temp_r3_2, f32 *, 0xD0) = (f32) M2C_FIELD(temp_r3_3, s16 *, 6);
    M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0xC0);
    M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0xC4);
    M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0xC8);
    M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) | 1);
    fn_800D335C((u32) &sp8, temp_r3_2 + 0xD8, 0U, 0x2A2U, arg0 + 0xC0, 0U, 0U, 1U, lbl_803870C8);
block_16:
    return fn_8009145C(0x85U, arg0 + 0xC0, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_803870C8, lbl_803870B8);
block_17:
    var_r3 = &lbl_802A3050;
    temp_r28_2 = (u8 *)&lbl_802A3050 + (temp_r31 * 0x28);
    if (M2C_FIELD(temp_r28_2, s16 *, 6) < 0) {
        goto block_19;
    }
    fn_8009145C(0x82U, arg0 + 0xC0, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_803870C8, lbl_803870B8);
    fn_800CDEF4(0U, (u32) temp_r31, 0U, arg0 + 0xC0, 0U, 1U, lbl_803870C8, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    memset(&sp10, 0, 0x2C);
    sp10 = 0;
    sp34 = 0xF70;
    sp30 = 1;
    sp14 = M2C_FIELD(arg0, f32 *, 0xC0);
    sp18 = M2C_FIELD(arg0, f32 *, 0xC4);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0xC8);
    sp1C = temp_f1;
    sp20 = (f32) M2C_FIELD(temp_r28_2, s16 *, 6);
    sp38 = (s16) temp_r31;
    sp3A = (s8) temp_r30;
    var_r3 = (int *) (fn_80025264((u32) &sp10, temp_f1));
block_19:
    return (u32) var_r3;
}
