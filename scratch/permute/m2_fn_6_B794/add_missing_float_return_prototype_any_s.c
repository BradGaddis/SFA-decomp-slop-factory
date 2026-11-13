#include "types.h"

extern void *lbl_6_bss_260;
__declspec(section ".data") extern const f32 lbl_6_rodata_510;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_754;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_760;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_768;
extern M2C_UNK lbl_802A2D0C;

void fn_6_B794(s32 arg0, s32 arg2, s32 arg3, f32 farg0) {
    u16 s0;
    M2C_UNK sp8;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u8 temp_r0;

    temp_r0 = M2C_FIELD(lbl_6_bss_260, u8 *, 0x50);
    if (temp_r0 == 0xE) {
        goto block_28;
    }
    if (temp_r0 == 0xF) {
        goto block_28;
    }
    if (temp_r0 != 0x13) {
        goto block_4;
    }
    return;
block_4:
    fn_800A8E04((s32) &lbl_6_rodata_510, (s32) &lbl_6_bss_260, arg2, arg3);
    fn_800A7134((s32) &lbl_6_rodata_510, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    fn_800A70F4((s32) &lbl_6_rodata_510, M2C_ERROR(/* Read from unset register $r4 */));
    fn_800A70E4(0);
    fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_754, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_800A8E6C(0, 0x34);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_6;
    }
    goto block_7;
block_6:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_8;
block_7:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_8:
    temp_ret = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &sp8, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8278(0x280U, temp_ret, 3U, (*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    fn_800A8DA8(0);
    fn_800A8DF0((s32) &lbl_6_rodata_510, M2C_ERROR(/* Read from unset register $r4 */));
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_10;
    }
    goto block_19;
block_10:
    fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_760, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_800A8E6C(0x1C, 0x12F);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_12;
    }
    goto block_13;
block_12:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_14;
block_13:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_14:
    temp_ret_2 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &sp8, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_2, 3U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), (*( f32 *)(void *)&(temp_ret_2)), M2C_ERROR(/* Read from unset register $f2 */));
    fn_800A8DA8(0);
    fn_800A7134((s32) lbl_6_bss_260, (s32) &lbl_6_rodata_510, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_768, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_800A8E6C(0x1C, 0x183);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_16;
    }
    goto block_17;
block_16:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_18;
block_17:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_18:
    temp_ret_3 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &sp8, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_3, 3U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), (*( f32 *)(void *)&(temp_ret_3)), M2C_ERROR(/* Read from unset register $f2 */));
    fn_800A8DA8(0);
    return;
block_19:
    fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_760, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_800A8E6C(0x1C, 0x12D);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_21;
    }
    goto block_22;
block_21:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x29);
    goto block_23;
block_22:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x1A);
block_23:
    temp_ret_4 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &sp8, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_4, 3U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), (*( f32 *)(void *)&(temp_ret_4)), M2C_ERROR(/* Read from unset register $f2 */));
    fn_800A8DA8(0);
    fn_800A7134((s32) lbl_6_bss_260, (s32) &lbl_6_rodata_510, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_768, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_800A8E6C(0x1C, 0x17D);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_25;
    }
    goto block_26;
block_25:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x29);
    goto block_27;
block_26:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x1A);
block_27:
    /* add `extern f32 fn_800A8E98(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_5 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &sp8, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_5, 3U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), (*( f32 *)(void *)&(temp_ret_5)), M2C_ERROR(/* Read from unset register $f2 */));
    fn_800A8DA8(0);
block_28:
    return;
}
