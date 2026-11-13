#include "types.h"

extern s32 fn_13_2538();                                /* extern */
__declspec(section ".data") extern const f32 lbl_13_rodata_1C0;
__declspec(section ".data") extern f32 lbl_13_rodata_1C4;
__declspec(section ".data") extern f32 lbl_13_rodata_1C8;
__declspec(section ".data") extern f32 lbl_13_rodata_1CC;
__declspec(section ".data") extern f32 lbl_13_rodata_1D0;
__declspec(section ".data") extern f32 lbl_13_rodata_1D4;
__declspec(section ".data") extern f32 lbl_13_rodata_1D8;
__declspec(section ".data") extern f32 lbl_13_rodata_1DC;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_13_2B50(u8 *arg0) {
    M2C_UNK sp8;
    f32 temp_f1;
    s16 temp_r3;
    s32 temp_r29;
    s32 var_r30;
    u32 *var_r3;
    void *temp_r4;

    M2C_FIELD(arg0, f32 *, 0x164) = (f32) (M2C_FIELD(arg0, f32 *, 0x164) - lbl_80385B08);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 0) {
        goto block_2;
    }
    goto block_6;
block_2:
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x164) != lbl_13_rodata_1C0) {
        goto block_4;
    }
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) (lbl_13_rodata_1C4 + ((f32) fn_800203E4(0xBB8) / lbl_13_rodata_1C8));
    temp_r29 = fn_800203E4(0x1000) * 0x10;
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) (M2C_FIELD(arg0, f32 *, 0x15C) * fn_8015EFD0(temp_r29));
    M2C_FIELD(arg0, f32 *, 0x108) = (f32) (M2C_FIELD(arg0, f32 *, 0x15C) * fn_8015F068(temp_r29));
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x160) * ((f32) fn_800203E4(0x2710) / lbl_13_rodata_1CC));
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) (M2C_FIELD(arg0, f32 *, 0x100) + M2C_FIELD(arg0, f32 *, 0x150));
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) + M2C_FIELD(arg0, f32 *, 0x154));
    M2C_FIELD(arg0, f32 *, 0x108) = (f32) (M2C_FIELD(arg0, f32 *, 0x108) + M2C_FIELD(arg0, f32 *, 0x158));
block_4:
    if (fn_13_2538((s32) M2C_FIELD(arg0, f32 *, 0x168)) == 0) {
        goto block_6;
    }
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) lbl_13_rodata_1C8;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_6:
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x84);
    if (!(temp_f1 > lbl_13_rodata_1D0)) {
        goto block_8;
    }
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_8:
    temp_r4 = arg0 + 0x100;
    fn_800208FC((u32) arg0, (u32) temp_r4, (u32) temp_r4, (u32) &sp8, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    var_r30 = 0;
    M2C_FIELD(arg0, f32 *, 0x16C) = (f32) (M2C_FIELD(arg0, f32 *, 0x16C) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x16C) != lbl_13_rodata_1C0) {
        goto block_13;
    }
    M2C_FIELD(arg0, f32 *, 0x170) = (f32) (M2C_FIELD(arg0, f32 *, 0x170) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x170) != lbl_13_rodata_1C0) {
        goto block_13;
    }
    temp_r3 = M2C_FIELD(arg0, s16 *, 0x174);
    if (temp_r3 <= 0) {
        goto block_12;
    }
    var_r30 = 1;
    M2C_FIELD(arg0, s16 *, 0x174) = (s16) (temp_r3 - 1);
    M2C_FIELD(arg0, f32 *, 0x170) = (f32) (lbl_13_rodata_1D4 + ((f32) fn_800203E4(0xA) / lbl_13_rodata_1D8));
    goto block_13;
block_12:
    M2C_FIELD(arg0, s16 *, 0x174) = (s16) (fn_800203E4(2) + 3);
    M2C_FIELD(arg0, f32 *, 0x16C) = (f32) (lbl_13_rodata_1DC + ((f32) fn_800203E4(0x32) / lbl_13_rodata_1D8));
block_13:
    if ((s16) M2C_FIELD(arg0, s16 *, 0x178) != 0) {
        goto block_22;
    }
    var_r3 = M2C_FIELD(arg0, u32 **, 0x17C);
    if (var_r3 == NULL) {
        goto block_17;
    }
    if ((u32) *var_r3 != (u32) M2C_FIELD(arg0, u32 *, 0x180)) {
        goto block_17;
    }
    goto block_18;
block_17:
    var_r3 = NULL;
block_18:
    if (var_r3 == NULL) {
        goto block_21;
    }
    M2C_FIELD(var_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(var_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(var_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(var_r3, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0x90);
    M2C_FIELD(var_r3, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s32 *, 0x94);
    M2C_FIELD(var_r3, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x98);
    if (var_r30 == 0) {
        goto block_21;
    }
    fn_800469A8((u32) var_r3);
block_21:
    fn_8010B150(arg0 + 0x80, (s32) M2C_FIELD(arg0, s16 *, 0x176));
block_22:
    return;
}