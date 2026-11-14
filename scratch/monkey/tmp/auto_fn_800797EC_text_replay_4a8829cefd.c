#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022BB20;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_803853C0;
extern const f64 lbl_80388170;
extern const f32 lbl_80388178;
extern const f32 lbl_80388190;
extern const M2C_UNK lbl_80388194;
extern const f32 lbl_8038819C;
extern f32 lbl_803881A8;
extern const M2C_UNK lbl_803881CC;
extern const f32 lbl_803881D0;
extern const f32 lbl_803881D4;

    extern M2C_UNK fn_80077614;
    extern M2C_UNK fn_80078B9C;
    extern M2C_UNK fn_80078A6C;
    extern M2C_UNK fn_80077F1C;
    extern M2C_UNK fn_80078594;
    extern M2C_UNK fn_8007871C;
    extern M2C_UNK fn_80078A00;
    extern M2C_UNK fn_80083B94;
u32 fn_800797EC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    M2C_UNK sp14;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f31;
    f64 var_f0;
    s32 *temp_r3_6;
    s32 temp_cr0_eq;
    s32 temp_r16;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r22;
    s32 var_r3;
    s32 var_r4_3;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r4;
    u32 var_r17;
    u32 var_r18;
    u32 var_r19;
    u32 var_r4;
    u8 *var_r6_2;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r6;
    u8 *temp_r17;
    u8 *temp_r18;
    void *temp_r3_2;
    void *temp_r7;
    void *temp_r7_2;
    u8 *var_r4_2;
    u8 *var_r6;

    u8 *sp10;
    u8 *spC;
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
    if (temp_r3 == 0) {
        goto block_55;
    }
    M2C_FIELD(temp_r3, s16 *, 0xE) = 0x3B0;
    M2C_FIELD(temp_r3, s32 *, 0x1C) = (s32) *((u8 *)&lbl_8022BB20 + 0x470 + ((arg2 * 4) & 0x1C));
    fn_80020288((s32) temp_r3, 5);
    fn_8002010C(temp_r3, 5U);
    fn_80032D40((void *) temp_r3, (s32) arg1);
    M2C_FIELD(temp_r3, s32 (**)(void *, void *, void *), 0xC4) = (int (*)(void *, void *, void *)) (fn_80083B94);
    M2C_FIELD(temp_r3, s16 *, 0xC8) = (s16) ((1 << arg1) | 0xC010);
    M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_8007871C);
    M2C_FIELD(temp_r3, u32 (**)(u32), 0x24) = (unsigned int (*)(unsigned int)) (fn_80078594);
    temp_r6 = arg1 & 3;
    M2C_FIELD(temp_r3, u32 (**)(u32), 0x2C) = (unsigned int (*)(unsigned int)) (fn_80077F1C);
    M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *)) (fn_80078A6C);
    temp_r16 = arg2 * 4;
    temp_r3_2 = (u8 *)&lbl_802A2B60 + (arg1 * 7);
    temp_r18 = (u8 *)&lbl_8022BB20 + 0x278;
    temp_r17 = (u8 *)&lbl_8022BB20 + 0x290;
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
    M2C_FIELD(temp_r3, u32 (**)(u32, u32, u32, u32), 0xF4) = (unsigned int (*)(unsigned int, unsigned int, unsigned int, unsigned int)) (fn_80078B9C);
    M2C_FIELD(temp_r3, u8 *, 0xE6) = temp_r6;
    M2C_FIELD(temp_r3, u8 *, 0x1FA) = temp_r6;
    M2C_FIELD(temp_r3, u8 *, 0x1FB) = (u8) arg2;
    M2C_FIELD(temp_r3, u8 *, 0x136) = (u8) M2C_FIELD(temp_r3_2, u8 *, 0x120);
    M2C_FIELD(temp_r3, u8 *, 0x137) = (u8) M2C_FIELD(temp_r3_2, u8 *, 0x124);
    M2C_FIELD(temp_r3, u8 *, 0x138) = (u8) M2C_FIELD(temp_r3_2, u8 *, 0x121);
    M2C_FIELD(temp_r3, u8 *, 0x139) = (u8) M2C_FIELD(temp_r3_2, u8 *, 0x126);
    M2C_FIELD(temp_r3, u32 *, 0x32C) = fn_80094DE8(*(temp_r18 + temp_r16), *(temp_r17 + temp_r16));
    temp_r4 = M2C_FIELD(temp_r3, u32 *, 0x32C);
    if (temp_r4 == 0) {
        goto block_3;
    }
    fn_800950A4(temp_r3 + 0x330, temp_r4 + 0x48, *(temp_r18 + temp_r16));
block_3:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) {
        goto block_7;
    }
    if ((s8) M2C_FIELD(temp_r3, u8 *, 0x1FA) != 0) {
        goto block_7;
    }
    M2C_FIELD(temp_r3, u32 *, 0x354) = fn_80094DE8(*(temp_r18 + temp_r16), *(temp_r17 + temp_r16));
    if ((u32) M2C_FIELD(temp_r3, u32 *, 0x354) != 0) {
        goto block_8;
    }
    M2C_FIELD(temp_r3, u32 *, 0x354) = (u32) M2C_FIELD(temp_r3, u32 *, 0x32C);
    goto block_8;
block_7:
    M2C_FIELD(temp_r3, u32 *, 0x354) = (u32) M2C_FIELD(temp_r3, u32 *, 0x32C);
block_8:
    if ((s8) *((u8 *)&lbl_803853C0 + (s8) M2C_FIELD(temp_r3, u8 *, 0x1FB)) == 0) {
        goto block_18;
    }
    temp_r3_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x400);
    temp_cr0_eq = temp_r3_3 == 0;
    if (temp_cr0_eq != 0) {
        goto block_17;
    }
    M2C_FIELD(temp_r3_3, s16 *, 0xE) = 0x224;
    var_r22 = 0;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x1C) = (int *) (&lbl_80388194);
    M2C_FIELD(temp_r3_3, s8 *, 4) = 0;
    M2C_FIELD(temp_r3_3, void (**)(void *), 0x28) = (void (*)(void *)) (fn_80077614);
    M2C_FIELD(temp_r3_3, u32 *, 0x38) = temp_r3;
    if (temp_cr0_eq != 0) {
        goto block_17;
    }
    temp_f31 = lbl_80388178;
    var_r19 = temp_r3_3;
    var_r18 = temp_r3_3;
    var_r17 = temp_r3_3;
loop_12:
    fn_800134B4();
    fn_80014340();
    M2C_FIELD(var_r19, s16 *, 0xC8) = 0;
    M2C_FIELD(var_r19, s16 *, 0xCA) = 0;
    M2C_FIELD(var_r19, s16 *, 0xCC) = 0;
    fn_800135E8((s32) &sp14, var_r19 + 0xC8, 0, (s32) &sp8);
    M2C_FIELD(var_r18, f32 *, 0x3C) = sp8;
    M2C_FIELD(var_r18, f32 *, 0x40) = (float)(u32) (spC);
    M2C_FIELD(var_r18, f32 *, 0x44) = (float)(u32) (sp10);
    M2C_FIELD(var_r18, f32 *, 0x80) = sp8;
    M2C_FIELD(var_r18, f32 *, 0x84) = (float)(u32) (spC);
    M2C_FIELD(var_r18, f32 *, 0x88) = (float)(u32) (sp10);
    temp_f1 = ((u32) sp10 * (u32) sp10) + ((sp8 * sp8) + ((u32) spC * (u32) spC));
    if (temp_f31 != temp_f1) {
        goto block_14;
    }
    var_f0 = lbl_80388170;
    goto block_15;
block_14:
    var_f0 = (f64) temp_f1 * __frsqrte(temp_f1);
block_15:
    var_r22 += 1;
    M2C_FIELD(var_r17, f32 *, 0x6C) = (f32) var_f0;
    var_r17 += 4;
    M2C_FIELD(var_r19, s16 *, 0xB0) = 0;
    M2C_FIELD(var_r19, s16 *, 0xB2) = 0;
    M2C_FIELD(var_r19, s16 *, 0xB4) = 0;
    M2C_FIELD(var_r19, s16 *, 0xE0) = 0;
    M2C_FIELD(var_r19, s16 *, 0xE2) = 0;
    M2C_FIELD(var_r19, s16 *, 0xE4) = 0;
    var_r19 += 6;
    M2C_FIELD(var_r18, f32 *, 0x1E8) = temp_f31;
    M2C_FIELD(var_r18, f32 *, 0x1EC) = temp_f31;
    M2C_FIELD(var_r18, f32 *, 0x1F0) = temp_f31;
    var_r18 += 0xC;
    if (var_r22 < 4) {
        goto loop_12;
    }
    M2C_FIELD(temp_r3_3, f32 *, 0x7C) = (f32) lbl_80388190;
block_17:
    M2C_FIELD(temp_r3, u32 *, 0x108) = temp_r3_3;
    goto block_19;
block_18:
    M2C_FIELD(temp_r3, u32 *, 0x108) = 0U;
block_19:
    var_r4 = temp_r3;
    M2C_FIELD(temp_r3, s8 *, 0x214) = 0x11;
    var_r6 = (u8 *)&lbl_8022BB20 + 0x264;
    var_r3 = 0;
    var_ctr = 2;
loop_20:
    temp_r7 = (void *) (temp_r3 + var_r3);
    M2C_FIELD(var_r4, s16 *, 0x21A) = 0;
    var_r3 += 8;
    M2C_FIELD(temp_r7, s8 *, 0x23C) = 0;
    M2C_FIELD(temp_r7, u8 *, 0x202) = (u8) M2C_FIELD(var_r6, u8 *, 0);
    M2C_FIELD(temp_r3, s8 *, 0x213) = 0;
    M2C_FIELD(var_r4, s16 *, 0x21C) = 0;
    M2C_FIELD(temp_r7, s8 *, 0x23D) = 0;
    M2C_FIELD(temp_r7, u8 *, 0x203) = (u8) M2C_FIELD(var_r6, u8 *, 1);
    M2C_FIELD(temp_r3, s8 *, 0x213) = 0;
    M2C_FIELD(var_r4, s16 *, 0x21E) = 0;
    M2C_FIELD(temp_r7, s8 *, 0x23E) = 0;
    M2C_FIELD(temp_r7, u8 *, 0x204) = (u8) M2C_FIELD(var_r6, u8 *, 2);
    M2C_FIELD(temp_r3, s8 *, 0x213) = 0;
    M2C_FIELD(var_r4, s16 *, 0x220) = 0;
    M2C_FIELD(temp_r7, s8 *, 0x23F) = 0;
    M2C_FIELD(temp_r7, u8 *, 0x205) = (u8) M2C_FIELD(var_r6, u8 *, 3);
    M2C_FIELD(temp_r3, s8 *, 0x213) = 0;
    M2C_FIELD(var_r4, s16 *, 0x222) = 0;
    M2C_FIELD(temp_r7, s8 *, 0x240) = 0;
    M2C_FIELD(temp_r7, u8 *, 0x206) = (u8) M2C_FIELD(var_r6, u8 *, 4);
    M2C_FIELD(temp_r3, s8 *, 0x213) = 0;
    M2C_FIELD(var_r4, s16 *, 0x224) = 0;
    M2C_FIELD(temp_r7, s8 *, 0x241) = 0;
    M2C_FIELD(temp_r7, u8 *, 0x207) = (u8) M2C_FIELD(var_r6, u8 *, 5);
    M2C_FIELD(temp_r3, s8 *, 0x213) = 0;
    M2C_FIELD(var_r4, s16 *, 0x226) = 0;
    M2C_FIELD(temp_r7, s8 *, 0x242) = 0;
    M2C_FIELD(temp_r7, u8 *, 0x208) = (u8) M2C_FIELD(var_r6, u8 *, 6);
    M2C_FIELD(temp_r3, s8 *, 0x213) = 0;
    M2C_FIELD(var_r4, s16 *, 0x228) = 0;
    var_r4 += 0x10;
    M2C_FIELD(temp_r7, s8 *, 0x243) = 0;
    temp_r0 = M2C_FIELD(var_r6, u8 *, 7);
    var_r6 += 8;
    M2C_FIELD(temp_r7, u8 *, 0x209) = temp_r0;
    M2C_FIELD(temp_r3, s8 *, 0x213) = 0;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_20;
    }
    var_r4_2 = (unsigned char *) (temp_r3 + (var_r3 * 2));
    var_r6_2 = (u8 *)&lbl_8022BB20 + 0x264 + var_r3;
    var_ctr_2 = 0x11 - var_r3;
    if (var_r3 >= 0x11) {
        goto block_23;
    }
loop_22:
    M2C_FIELD(var_r4_2, s16 *, 0x21A) = 0;
    temp_r7_2 = (void *) (temp_r3 + var_r3);
    var_r4_2 += 2;
    var_r3 += 1;
    M2C_FIELD(temp_r7_2, s8 *, 0x23C) = 0;
    temp_r0_2 = *var_r6_2;
    var_r6_2 += 1;
    M2C_FIELD(temp_r7_2, u8 *, 0x202) = temp_r0_2;
    M2C_FIELD(temp_r3, s8 *, 0x213) = 0;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_22;
    }
block_23:
    fn_80084DB0((void *) temp_r3, 0, -1);
    fn_8007A0A4(temp_r3, arg3, arg4);
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) {
        goto block_37;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 3) {
        goto block_35;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) >= 3) {
        goto block_29;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 1) {
        goto block_32;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) >= 1) {
        goto block_34;
    }
    goto block_37;
block_29:
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 5) {
        goto block_33;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) >= 5) {
        goto block_37;
    }
    goto block_36;
block_32:
    fn_80084DB0((void *) temp_r3, 0, 0);
    fn_80084DB0((void *) temp_r3, 5, -1);
    fn_800818BC(temp_r3, 1U);
    goto block_37;
block_33:
    M2C_FIELD(temp_r3, s8 *, 0x217) = 1;
block_34:
    fn_80084DB0((void *) temp_r3, 0, 0);
    fn_80084DB0((void *) temp_r3, 1, -1);
    fn_800818BC(temp_r3, 1U);
    goto block_37;
block_35:
    fn_80084DB0((void *) temp_r3, 0, 0);
    fn_80084DB0((void *) temp_r3, 8, -1);
    fn_800818BC(temp_r3, 1U);
    goto block_37;
block_36:
    M2C_FIELD(temp_r3, s8 *, 0x217) = 1;
block_37:
    fn_8001D3C0((s32) arg1, (void *) temp_r3);
    M2C_FIELD(temp_r3, f32 *, 0x254) = (f32) lbl_80388178;
    M2C_FIELD(temp_r3, s8 *, 0x216) = 0;
    fn_80032460(temp_r3, (u32) (s32) ((lbl_803881D4 * *((u8 *)&lbl_8022BB20 + 0x2A8 + (arg2 * 0xC))) + lbl_8038819C));
    M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(temp_r3, u8 *, 0x1FA) * 0x48)), s16 *, 0x18) = (s16) M2C_FIELD(temp_r3, s16 *, 0xDE);
    M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(temp_r3, u8 *, 0x1FA) * 0x48)), s16 *, 0x1A) = (s16) M2C_FIELD(temp_r3, s16 *, 0xE0);
    if (arg5 == 0) {
        goto block_43;
    }
    if (fn_80032A8C(temp_r3, arg5) != 0) {
        goto block_43;
    }
    if ((u32) (M2C_FIELD(temp_r3, s32 *, 0) + 0x10000) == 0xFFFF) {
        goto block_43;
    }
    M2C_FIELD(temp_r3, u32 *, 0x100) = arg5;
    M2C_FIELD(temp_r3, s8 *, 0x1FE) = 0;
    M2C_FIELD(temp_r3, s8 *, 0x1FF) = 0;
    temp_r3_4 = M2C_FIELD(temp_r3, u32 *, 0x104);
    if (temp_r3_4 == 0) {
        goto block_42;
    }
    fn_8003A23C(temp_r3_4 + 0x98);
block_42:
    M2C_FIELD(temp_r3, f32 *, 0x268) = (f32) lbl_80388178;
    M2C_FIELD(temp_r3, f32 *, 0x26C) = (f32) lbl_80388178;
    M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(temp_r3, u8 *, 0x1FA) * 0x48)), s8 *, 0x16) = 0;
    M2C_FIELD(temp_r3, u8 *, 0x200) = (u8) M2C_FIELD(temp_r3, u8 *, 0x201);
    fn_8008D4FC(temp_r3, 0U);
block_43:
    temp_r3_5 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x400);
    if (temp_r3_5 == 0) {
        goto block_47;
    }
    M2C_FIELD(temp_r3_5, s16 *, 0xE) = 0x240;
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0x1C) = (int *) (&lbl_803881CC);
    M2C_FIELD(temp_r3_5, s8 *, 4) = 0;
    M2C_FIELD(temp_r3_5, u32 *, 0x38) = temp_r3;
    fn_8005E0BC(temp_r3_5 + 0xE0);
    fn_8003A450(temp_r3_5 + 0x98);
    var_r4_3 = -1;
    M2C_FIELD(temp_r3_5, s16 *, 0x134) = -1;
    M2C_FIELD(temp_r3_5, s16 *, 0x136) = -1;
    M2C_FIELD(temp_r3_5, void (**)(void *), 0x28) = (void (*)(void *)) (fn_80078A00);
    M2C_FIELD(temp_r3_5, s32 **, 0x1A0) = NULL;
    temp_r3_6 = M2C_FIELD(temp_r3_5, s32 **, 0x1A0);
    if (temp_r3_6 == NULL) {
        goto block_46;
    }
    var_r4_3 = *temp_r3_6;
block_46:
    M2C_FIELD(temp_r3_5, s32 *, 0x1A4) = var_r4_3;
    M2C_FIELD(temp_r3_5, f32 *, 0x1A8) = (f32) lbl_803881D0;
    M2C_FIELD(temp_r3_5, s16 *, 0x210) = (s16) ((fn_80015AFC(0) >> 1) + 0x3C);
    M2C_FIELD(temp_r3_5, f32 *, 0x214) = (f32) lbl_80388178;
    M2C_FIELD(temp_r3_5, f32 *, 0x218) = (f32) lbl_803881A8;
    M2C_FIELD(temp_r3_5, s16 *, 0x228) = 0;
    M2C_FIELD(temp_r3_5, s16 *, 0x22A) = 0;
    M2C_FIELD(temp_r3_5, s16 *, 0x22C) = 0;
    M2C_FIELD(temp_r3_5, s16 *, 0x22E) = 0;
    M2C_FIELD(temp_r3_5, s16 *, 0x230) = 0;
    M2C_FIELD(temp_r3_5, s8 *, 0x233) = -1;
    M2C_FIELD(temp_r3_5, s8 *, 0x232) = 0;
    M2C_FIELD(temp_r3_5, s8 *, 0x234) = -1;
    M2C_FIELD(temp_r3_5, s32 *, 0x1B0) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2A4);
    M2C_FIELD(temp_r3_5, s32 *, 0x1B4) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2A8);
    M2C_FIELD(temp_r3_5, s32 *, 0x1B8) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2AC);
    M2C_FIELD(temp_r3_5, s32 *, 0x1BC) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2B0);
    M2C_FIELD(temp_r3_5, s32 *, 0x1C0) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2B4);
    M2C_FIELD(temp_r3_5, s32 *, 0x1C4) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2B8);
    M2C_FIELD(temp_r3_5, s32 *, 0x1C8) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2BC);
    M2C_FIELD(temp_r3_5, s32 *, 0x1CC) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2C0);
    M2C_FIELD(temp_r3_5, s32 *, 0x1D0) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2C4);
    M2C_FIELD(temp_r3_5, s32 *, 0x1D4) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2C8);
    M2C_FIELD(temp_r3_5, s32 *, 0x1D8) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2CC);
    M2C_FIELD(temp_r3_5, s32 *, 0x1DC) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2D0);
    fn_800134B4(lbl_80388178);
    M2C_FIELD(temp_r3_5, f32 *, 0x1AC) = (f32) lbl_80388178;
block_47:
    M2C_FIELD(temp_r3, u32 *, 0x104) = temp_r3_5;
    if ((u32) M2C_FIELD(temp_r3, u32 *, 0x104) != 0) {
        goto block_49;
    }
    fn_8003CE84((u32) &lbl_802B2900, temp_r3);
    fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
    return 0U;
block_49:
    temp_r0_3 = M2C_FIELD(temp_r3, u8 *, 0x136);
    if ((s8) temp_r0_3 == 7) {
        goto block_54;
    }
    if ((s8) temp_r0_3 >= 7) {
        goto block_52;
    }
    if ((s8) temp_r0_3 == 3) {
        goto block_53;
    }
block_52:
    M2C_FIELD(temp_r3, s32 *, 0x130) = 0;
    goto block_55;
block_53:
    fn_80088634((s32) temp_r3, 1);
    M2C_FIELD(temp_r3, s32 *, 0x130) = (s32) ((s32)0);
    goto block_55;
block_54:
    fn_80088634((s32) temp_r3, 2);
    M2C_FIELD(temp_r3, s32 *, 0x130) = (s32) ((s32)0);
block_55:
    return temp_r3;
}
