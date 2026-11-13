#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802346F0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern void *lbl_80385DD0;
extern M2C_UNK lbl_80385E0C;
extern u8 *lbl_80385FA8;
extern f32 lbl_803888B8;
extern f32 lbl_80388954;
extern const f32 lbl_80388958;
extern const f32 lbl_8038895C;
extern f32 lbl_80388960;

u32 fn_8009C678(u32 arg0) {
    void *sp10;
    void *spC;
    void *sp8;
    s32 var_ctr;
    s16 var_r6;
    s32 temp_r0;
    s32 temp_r10;
    s32 temp_r11;
    s32 temp_r12;
    s32 temp_r28;
    s32 temp_r29;
    s32 temp_r30;
    s32 temp_r7;
    s32 temp_r8;
    s32 temp_r9;
    f32 temp_f1;
    s32 var_r4;
    s32 var_r5;
    u32 temp_r3;
    u32 temp_r4;
    u32 var_r3;
    u8 *var_r3_2;

    var_r3 = arg0;
    if ((void *) lbl_80385FA8 == NULL) {
        goto block_29;
    }
    if ((s32) var_r3 == 3) {
        goto block_11;
    }
    if ((s32) var_r3 >= 3) {
        goto block_6;
    }
    if ((s32) var_r3 == 1) {
        goto block_9;
    }
    if ((s32) var_r3 >= 1) {
        goto block_10;
    }
    return var_r3;
block_6:
    if ((s32) var_r3 == 5) {
        goto block_17;
    }
    if ((s32) var_r3 >= 5) {
        goto block_29;
    }
    goto block_12;
block_9:
    M2C_FIELD(lbl_80385FA8, s16 *, 0xC8) = 1;
    M2C_FIELD(lbl_80385FA8, s16 *, 0xCA) = 0;
    return var_r3;
block_10:
    M2C_FIELD(lbl_80385FA8, s16 *, 0xC8) = 0;
    M2C_FIELD(lbl_80385FA8, s16 *, 0x138) = 1;
    M2C_FIELD(lbl_80385FA8, s16 *, 0xD0) = 0;
    fn_8008C074(0U, 0U, 0U, (u32) ((u8 *)&lbl_802346F0 + 0x598), lbl_80388954);
    return fn_80089B70(0U, lbl_80388958, lbl_8038895C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
block_11:
    M2C_FIELD(lbl_80385FA8, s16 *, 0x138) = 0;
    return var_r3;
block_12:
    var_r4 = 0;
    M2C_FIELD(lbl_80385FA8, s8 *, 0x14A) = 1;
    var_r5 = 0;
    var_r6 = 0;
    var_r3_2 = (u8 *)&lbl_802346F0 + 0x6C;
    M2C_FIELD(lbl_80385FA8, s16 *, 0x150) = (s16) (1 - M2C_FIELD(lbl_80385FA8, s16 *, 0x150));
    M2C_FIELD(lbl_80385FA8, s16 *, 0x152) = 0;
    M2C_FIELD(lbl_80385FA8, s32 *, 0x15C) = 0;
    M2C_FIELD(lbl_80385FA8, s16 *, 0x154) = 0xE89;
    M2C_FIELD(lbl_80385FA8, s16 *, 0x156) = 0xE8A;
    M2C_FIELD(lbl_80385FA8, s16 *, 0x158) = 0xE8B;
    M2C_FIELD(lbl_80385FA8, s16 *, 0x15A) = 0xE8C;
    M2C_FIELD(&lbl_80385E0C, s8 *, 0) = 0;
    M2C_FIELD(&lbl_80385E0C, s8 *, 1) = 0;
    M2C_FIELD(&lbl_80385E0C, s8 *, 2) = 0;
    M2C_FIELD(&lbl_80385E0C, s8 *, 3) = 0;
    var_ctr = 3;
loop_13:
    temp_r28 = var_r4 + 0x168;
    temp_r30 = var_r5 + 0x1A8;
    *(lbl_80385FA8 + (var_r4 + 0x160)) = M2C_FIELD(var_r3_2, f32 *, 0);
    temp_r29 = var_r5 + 0x1AA;
    temp_r12 = var_r5 + 0x1AC;
    temp_r11 = var_r4 + 0x184;
    temp_r10 = var_r4 + 0x188;
    temp_r9 = var_r4 + 0x18C;
    temp_r8 = var_r5 + 0x1BA;
    *(lbl_80385FA8 + (var_r4 + 0x164)) = M2C_FIELD(var_r3_2, f32 *, 4);
    temp_r7 = var_r5 + 0x1BC;
    temp_r0 = var_r5 + 0x1BE;
    var_r4 += 0xC;
    temp_f1 = M2C_FIELD(var_r3_2, f32 *, 8);
    var_r3_2 += 0xC;
    var_r5 += 6;
    *(lbl_80385FA8 + temp_r28) = temp_f1;
    *(lbl_80385FA8 + temp_r30) = 0;
    *(lbl_80385FA8 + temp_r29) = 0;
    *(lbl_80385FA8 + temp_r12) = 0;
    *(lbl_80385FA8 + temp_r29) = var_r6;
    var_r6 += 0x5555;
    *(lbl_80385FA8 + temp_r11) = lbl_803888B8;
    *(lbl_80385FA8 + temp_r10) = lbl_803888B8;
    *(lbl_80385FA8 + temp_r9) = lbl_803888B8;
    *(lbl_80385FA8 + temp_r8) = 0;
    *(lbl_80385FA8 + temp_r7) = 0;
    *(lbl_80385FA8 + temp_r0) = 0;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_13;
    }
    M2C_FIELD(lbl_80385FA8, s16 *, 0x1CC) = -1;
    if ((void *) lbl_80385FA8 == NULL) {
        goto block_16;
    }
    sp8 = lbl_80385FA8;
    spC = lbl_80385FA8 + 0x80;
    sp10 = lbl_80385FA8 + 0x90;
    fn_8003E14C(4U, (u32) ((u8 *)&lbl_802346F0 + 0x570), (u32) &sp8, lbl_803888B8);
    fn_8003E828(0x10U);
    fn_8003E878(0x10);
block_16:
    return fn_8008FD50(6, 2);
block_17:
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0xD) {
        goto block_25;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) >= 0xD) {
        goto block_22;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0xB) {
        goto block_29;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) >= 0xB) {
        goto block_24;
    }
    return var_r3;
block_22:
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) >= 0xF) {
        goto block_29;
    }
    goto block_27;
block_24:
    fn_80089B70(0U, lbl_80388958, lbl_803888B8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_r3 = fn_8008C074(0U, 0U, 0U, (u32) ((u8 *)&lbl_802346F0 + 0x598), lbl_803888B8);
    M2C_FIELD(lbl_80385FA8, s16 *, 0x138) = 1;
    M2C_FIELD(lbl_80385FA8, s16 *, 0xC8) = 0;
    M2C_FIELD(lbl_80385FA8, f32 *, 0xC0) = (f32) lbl_803888B8;
    return temp_r3;
block_25:
    if ((void *) lbl_80385DD0 == NULL) {
        goto block_29;
    }
    M2C_FIELD(lbl_80385DD0, f32 *, 0x2C) = (f32) lbl_80388960;
    return var_r3;
block_27:
    temp_r4 = M2C_FIELD(lbl_80385FA8, u32 *, 0x200);
    if (temp_r4 == 0) {
        goto block_29;
    }
    /* add `extern f32 fn_8003CFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_8003CFD0((u32) &lbl_802B2900, temp_r4);
    M2C_FIELD(lbl_80385FA8, u32 *, 0x200) = 0U;
block_29:
    return var_r3;
}
