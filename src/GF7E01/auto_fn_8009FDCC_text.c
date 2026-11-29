#include "types.h"

f32 fn_8015EFD0(s32, s32);

__declspec(section ".data") extern M2C_UNK lbl_802350C0;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
extern s32 lbl_80385AF4;
extern s32 lbl_80385FEC;
extern const f32 lbl_80388AB4;
extern const f32 lbl_80388AB8;
extern const f32 lbl_80388AC0;
extern f32 lbl_80388AC4;
extern M2C_UNK lbl_80388AC8;
extern const f32 lbl_80388AD0;
extern const f32 lbl_80388AD4;
extern const M2C_UNK lbl_80388AD8;
extern const M2C_UNK lbl_80388AE0;
extern const f32 lbl_80388AE8;
extern f64 lbl_80388AF0;

void fn_8009FDCC(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r3_3;
    s32 temp_r29;
    s32 var_r28;
    void *temp_r3_2;
    void *temp_r26;
    s32 temp_r28;
    s32 temp_r29_2;
    s32 temp_r24;
    s32 temp_r3;
    s32 temp_r4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 var_r4;

    fn_8015D1C4();
    temp_r4 = lbl_80385FEC;
    temp_r3 = temp_r4 + ((0x10000 / (s32) lbl_80385AF4) * 2);
    lbl_80385FEC = temp_r3;
    temp_f0 = fn_8015EFD0(temp_r3, temp_r4);
    temp_f31 = (lbl_80388AC0 * temp_f0) + lbl_80388AC0;
    fn_800A90E0();
    temp_r26 = &lbl_802350C0;
    switch ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) {
    case 1:
        var_r28 = 0x24;
        fn_800A8D94(0, 0);
        break;
    default:
        var_r28 = 0x18;
        fn_800A8D94(0, 0);
        break;
    }
    temp_f30 = (f32) var_r28 * lbl_80388AC4;
    fn_800A8DA8((s8) var_r28);
    temp_r3_2 = (void *) (fn_800A8E98((u32) temp_r26, (u32) &lbl_80388AC8, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU));
    temp_r3_3 = fn_800A9068(temp_r3_2);
    temp_r29 = var_r28 * (temp_r3_3 + 1);
    temp_f2 = lbl_80388AB4 - (f32) (temp_r29 + 0x28);
    temp_r24 = (s32) (temp_f2 * lbl_80388AC0);
    fn_800A1160(0x10003A0FU, 0x38U, (u32) temp_r24, lbl_80388AB8, temp_f2);
    fn_800A0FF0(0x10003A10U, 0x38U, temp_r24 + 0x28, lbl_80388AB8, lbl_80388AB8, (temp_f30 * (f32) (temp_r3_3 + 1)) + lbl_80388AD0);
    fn_800A1160(0x10003A11U, 0x38U, (u32) (s32) (lbl_80388AD4 + (f32) (temp_r24 + temp_r29 + 0x28)), lbl_80388AB8);
    temp_r29_2 = temp_r24 + 0x30;
    temp_ret = fn_800A8E6C(0x46, temp_r29_2 - 0x18);
    fn_800A8DF0(lbl_80388AB8, lbl_80388AB8);
    fn_800A8E04(lbl_80388AB8, lbl_80388AB8, lbl_80388AB8, lbl_80388AB8);
    temp_r28 = temp_r29_2 + ((var_r28 * temp_r3_3) + 0xC);
    fn_800A8E6C(0xF6, temp_r28);
    temp_ret_2 = fn_800A8E98((u32) temp_r26, (u32) &lbl_80388AD8, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_2, 1U);
    switch ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) {
    case 1:
        fn_800A8E6C(0x164, temp_r28);
        break;
    default:
        fn_800A8E6C(0x171, temp_r28);
        break;
    }
    temp_ret_3 = fn_800A8E98((u32) temp_r26, (u32) &lbl_80388AE0, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_3, 1U);
    switch ((s32) arg0) {
    case 0:
        switch ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) {
        case 1:
            var_r4 = 0x152;
            break;
        default:
            var_r4 = 0x149;
            break;
        }
        break;
    default:
        var_r4 = 0xD8;
        break;
    }
    temp_ret_4 = fn_800A1160(0x10003A17U, var_r4, temp_r28 - 4, temp_f31);
    fn_800A8DF0(lbl_80388AE8, lbl_80388AB8);
    fn_800A8E04(lbl_80388AB8, lbl_80388AB8, lbl_80388AB8, lbl_80388AB8);
    fn_800A8E6C(0x46, temp_r29_2);
    fn_800A8D5C((void *)1);
    fn_8017BC00();
    temp_ret_5 = fn_800A8278(0x1F4U, (u32) temp_r3_2, temp_r3_3 + 1);
    fn_800A8DF0(lbl_80388AB8, lbl_80388AB8);
    return;
}
