#include "types.h"

extern M2C_UNK fn_80014854();                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020B888;
__declspec(section ".data") extern M2C_UNK lbl_8020B8A4;
__declspec(section ".data") extern M2C_UNK lbl_802346F0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern s16 lbl_802BD0A0;
extern M2C_UNK lbl_80385478;
extern s8 lbl_80385E10;
extern u32 lbl_80385F8C;
extern u32 lbl_80385FA8;
extern const f32 lbl_803888B8;
extern const f32 lbl_803888BC;
extern const f32 lbl_80388958;

u32 fn_8009CB80(u32 arg0) {
    s16 spC;
    s16 spA;
    s16 sp8;
    M2C_UNK *var_r28;
    s32 var_r27;
    s32 var_r29;
    s32 var_r29_3;
    s32 var_r31;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 var_r27_2;
    u32 var_r27_3;
    u32 var_r28_3;
    void *temp_r6;
    u8 *var_r28_2;
    u8 *var_r29_2;

    if ((u32) lbl_80385FA8 == 0) {
        goto block_2;
    }
    fn_8003CE84((u32) &lbl_802B2900, lbl_80385FA8);
    fn_8003CFD0((u32) &lbl_802B2900, lbl_80385FA8);
    lbl_80385FA8 = 0;
block_2:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
        goto block_4;
    }
    return 0U;
block_4:
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
    if (temp_r3 == 0) {
        goto block_36;
    }
    M2C_FIELD(temp_r3, s16 *, 0xE) = 0x210;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8020B8A4;
    M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = fn_8009BC40;
    M2C_FIELD(temp_r3, void (**)(), 0x24) = fn_8009BC3C;
    var_r29 = 1;
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
    M2C_FIELD(temp_r3, u32 (**)(u32), 0x2C) = fn_8009B9E8;
    M2C_FIELD(temp_r3, void (**)(), 0x28) = fn_8009B9D8;
    M2C_FIELD(temp_r3, f32 *, 0x144) = (f32) lbl_803888B8;
    M2C_FIELD(temp_r3, s16 *, 0x142) = 0;
    M2C_FIELD(temp_r3, s16 *, 0x14E) = 0;
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0xC) {
        goto block_12;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) >= 0xC) {
        goto block_9;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) >= 0xB) {
        goto block_11;
    }
    goto block_14;
block_9:
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) >= 0xE) {
        goto block_14;
    }
    goto block_13;
block_11:
    M2C_FIELD(temp_r3, s16 *, 0xD0) = 1;
    M2C_FIELD(temp_r3, s16 *, 0xC8) = 1;
    M2C_FIELD(temp_r3, s16 *, 0xCA) = 1;
    M2C_FIELD(temp_r3, s16 *, 0x138) = 0;
    M2C_FIELD(temp_r3, s16 *, 0x14C) = 3;
    lbl_802BD0A0 |= 0x800;
    goto block_15;
block_12:
    M2C_FIELD(temp_r3, s16 *, 0xD0) = 1;
    M2C_FIELD(temp_r3, s16 *, 0xC8) = 1;
    M2C_FIELD(temp_r3, s16 *, 0xCA) = 0;
    M2C_FIELD(temp_r3, s16 *, 0x138) = 0;
    M2C_FIELD(temp_r3, s16 *, 0x14C) = 0;
    lbl_802BD0A0 &= 0xFFFFF7FF;
    goto block_15;
block_13:
    M2C_FIELD(temp_r3, s16 *, 0xD0) = 0;
    M2C_FIELD(temp_r3, s16 *, 0xC8) = 0;
    M2C_FIELD(temp_r3, s16 *, 0xCA) = 0;
    M2C_FIELD(temp_r3, s16 *, 0x138) = 1;
    fn_80089B70(0U, lbl_80388958, lbl_803888B8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8008C074(0U, 0U, 0U, (u32) ((u8 *)&lbl_802346F0 + 0x598), lbl_803888B8);
    lbl_802BD0A0 |= 0x800;
    goto block_15;
block_14:
    M2C_FIELD(temp_r3, s16 *, 0xD0) = 0;
    M2C_FIELD(temp_r3, s16 *, 0xC8) = 0;
    M2C_FIELD(temp_r3, s16 *, 0xCA) = 0;
    M2C_FIELD(temp_r3, s16 *, 0x138) = 0;
    fn_80089B70(0U, lbl_80388958, lbl_803888B8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8008C074(0U, 0U, 0U, (u32) ((u8 *)&lbl_802346F0 + 0x598), lbl_803888B8);
    var_r29 = 0;
    lbl_802BD0A0 |= 0x800;
block_15:
    var_r28 = &lbl_802346F0;
    M2C_FIELD(temp_r3, s8 *, 0x148) = 0;
    var_r27 = 0;
    M2C_FIELD(temp_r3, s8 *, 0x149) = 0;
    sp8 = 0;
    spA = 0;
    spC = 0;
    goto loop_17;
block_16:
    fn_8009C9B0(var_r27, (s32) temp_r3, (s32) var_r28, (s32) &sp8);
    var_r28 += 0xC;
    var_r27 += 1;
loop_17:
    if (var_r27 < (s16) M2C_FIELD(temp_r3, s16 *, 0x14C)) {
        goto block_16;
    }
    M2C_FIELD(temp_r3, u32 *, 0x200) = 0U;
    if (var_r29 == 0) {
        goto block_22;
    }
    temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x400);
    if (temp_r3_2 == 0) {
        goto block_21;
    }
    M2C_FIELD(temp_r3_2, s16 *, 0xE) = 0xD0;
    temp_r6 = (u8 *)&lbl_802346F0 + 0x5A8;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x1C) = &lbl_8020B888;
    M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) | 1);
    M2C_FIELD(temp_r3_2, void (**)(s32), 0x2C) = fn_8009B3C0;
    M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_802346F0, f32 *, 0x5A8);
    M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(temp_r6, f32 *, 4);
    M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(temp_r6, f32 *, 8);
    M2C_FIELD(temp_r3_2, s32 *, 0x90) = (s32) M2C_FIELD(&lbl_80385478, s16 *, 0);
    M2C_FIELD(temp_r3_2, s32 *, 0x94) = (s32) M2C_FIELD(&lbl_80385478, s16 *, 2);
    M2C_FIELD(temp_r3_2, s32 *, 0x98) = (s32) M2C_FIELD(&lbl_80385478, s16 *, 4);
    fn_80014E84(temp_r3_2 + 0x40, (u32) &lbl_80385478, 4U, (u32) temp_r6);
    M2C_FIELD(temp_r3_2, s16 *, 0xC0) = fn_80067D2C(0x84U, temp_r3_2, 0U, temp_r3_2 + 0x40, 0x21FFU);
block_21:
    M2C_FIELD(temp_r3, u32 *, 0x200) = temp_r3_2;
block_22:
    var_r27_2 = temp_r3;
    var_r28_2 = (u8 *)&lbl_802346F0 + 0x24;
    var_r29_2 = (u8 *)&lbl_802346F0 + 0x3C;
    lbl_80385E10 = (s8) M2C_FIELD(temp_r3, s16 *, 0x14C);
    var_r31 = 0;
loop_23:
    fn_800139B8(var_r27_2 + 0xD4, (s32) var_r29_2, 4, (s32) var_r28_2);
    var_r31 += 1;
    var_r29_2 += 6;
    var_r27_2 += 0x30;
    var_r28_2 += 0xC;
    if (var_r31 < 2) {
        goto loop_23;
    }
    M2C_FIELD(temp_r3, s16 *, 0x150) = 0;
    M2C_FIELD(temp_r3, s16 *, 0x152) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x15C) = 0;
    fn_80014854(temp_r3 + 0x1D0);
    M2C_FIELD(temp_r3, s16 *, 0xCC) = fn_80067D2C(0x14CU, temp_r3, temp_r3 + 0x1D0, 0U, 0x11FFU);
    M2C_FIELD(temp_r3, s16 *, 0xCE) = fn_80067D2C(0x14DU, temp_r3, temp_r3 + 0x1D0, 0U, 0x11FFU);
    var_r27_3 = temp_r3;
    var_r28_3 = temp_r3;
    var_r29_3 = 0;
loop_25:
    var_r29_3 += 1;
    M2C_FIELD(var_r28_3, s16 *, 0x13C) = fn_80067D2C(0x150U, temp_r3, var_r27_3 + 0xD4, 0U, 0x11FFU);
    var_r27_3 += 0x30;
    var_r28_3 += 2;
    if (var_r29_3 < 2) {
        goto loop_25;
    }
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) lbl_803888B8;
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) lbl_803888B8;
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) lbl_803888B8;
    M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
    fn_80015A30(temp_r3 + 0x40);
    if ((s16) M2C_FIELD(temp_r3, s16 *, 0x138) == 0) {
        goto block_28;
    }
    M2C_FIELD(temp_r3, f32 *, 0x134) = (f32) lbl_803888BC;
    goto block_29;
block_28:
    M2C_FIELD(temp_r3, f32 *, 0x134) = (f32) lbl_803888B8;
    fn_80067A14((u32) M2C_FIELD(temp_r3, s16 *, 0x13E), (u32) (u64) fn_80067A14((u32) M2C_FIELD(temp_r3, s16 *, 0x13C), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */)), M2C_ERROR(/* Read from unset register $r5 */));
block_29:
    if ((s16) M2C_FIELD(temp_r3, s16 *, 0xC8) == 0) {
        goto block_31;
    }
    M2C_FIELD(temp_r3, f32 *, 0xC0) = (f32) lbl_803888BC;
    goto block_32;
block_31:
    M2C_FIELD(temp_r3, f32 *, 0xC0) = (f32) lbl_803888B8;
    fn_80067A14((u32) M2C_FIELD(temp_r3, s16 *, 0xCC), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
block_32:
    if ((s16) M2C_FIELD(temp_r3, s16 *, 0xCA) == 0) {
        goto block_34;
    }
    M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_803888BC;
    goto block_35;
block_34:
    M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_803888B8;
    fn_80067A14((u32) M2C_FIELD(temp_r3, s16 *, 0xCE), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
block_35:
    M2C_FIELD(temp_r3, s16 *, 0x140) = -1;
    M2C_FIELD(temp_r3, s8 *, 0x14A) = 0;
    lbl_80385FA8 = temp_r3;
block_36:
    lbl_80385F8C = lbl_80385FA8;
    return temp_r3;
}