#include "types.h"
extern u32 fn_8001E398();

extern s32 fn_8010942C();                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A21C;
extern const f32 lbl_8038A220;
extern const f32 lbl_8038A224;
extern f32 lbl_8038A22C;
extern f32 lbl_8038A240;
extern const f32 lbl_8038A258;
extern const f32 lbl_8038A25C;
extern const f32 lbl_8038A260;
extern const f32 lbl_8038A264;
extern f32 lbl_8038A268;
extern f32 lbl_8038A26C;
extern f32 lbl_8038A270;
extern const f32 lbl_8038A274;
extern const f32 lbl_8038A278;
extern const f32 lbl_8038A27C;
extern const f32 lbl_8038A280;

u32 fn_8010CF7C(u32 arg0) {
    M2C_UNK *var_r27;
    f32 var_f1;
    M2C_UNK *var_r31;
    f32 __attribute__((aligned(16))) temp_ret;
    M2C_UNK *var_r30;
    f32 var_f1_10;
    f32 var_f1_11;
    f32 var_f1_12;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f1_6;
    f32 var_f1_7;
    f32 var_f1_8;
    f32 var_f1_9;
    s32 var_r25;
    u32 temp_r24;
    u32 temp_r3;
    u32 var_r22;
    u32 var_r26;
    u32 var_r29;
    u32 var_r3;
    u8 temp_r0;
    void *temp_r27;
    u8 *temp_r5;

    var_r3 = arg0;
    temp_r24 = var_r3;
    var_r25 = 0;
    var_r31 = &lbl_802A2B60;
    var_r26 = 0;
    var_r30 = &lbl_802A2E54;
    var_r29 = temp_r24;
loop_1:
    if ((s8) M2C_FIELD(var_r31, u8 *, 0x17) == 0) {
        goto block_24;
    }
    if (!(fn_8001E398 == NULL)) {
        return var_r3;
    }
        goto block_21;
        }
        var_r27 = &lbl_802A2E54;
        var_r22 = 0;
        loop_4:
        var_r3 = (u32) M2C_FIELD(var_r30, u8 *, 0x14);
        if (var_r3 != (u8) M2C_FIELD(var_r27, u8 *, 0x14)) {
        goto block_7;
        }
        var_r3 = fn_8010942C(var_r22);
        if ((s32) var_r3 != 1) {
        goto block_7;
        }
        var_r25 += 1;
        block_7:
        var_r22 += 1;
        var_r27 += 1;
        if ((s32) var_r22 < 4) {
        goto loop_4;
        }
        if (var_r25 != 0) {
        goto block_24;
        }
        if ((u8) M2C_FIELD(var_r30, u8 *, 0x14) != (u8) M2C_FIELD(&lbl_802A2E54, u8 *, 0x14)) {
        goto block_12;
        }
        if ((s8) M2C_FIELD(temp_r24, u8 *, 0x90) != 0) {
        goto block_12;
        }
        M2C_FIELD(temp_r24, u8 *, 0x90) = 1U;
        block_12:
        temp_r5 = (u8 *)&lbl_802A2E54 + 1;
        if ((u8) M2C_FIELD(var_r30, u8 *, 0x14) != (u8) M2C_FIELD(&lbl_802A2E54, u8 *, 0x15)) {
        goto block_15;
        }
        if ((s8) M2C_FIELD(temp_r24, u8 *, 0x91) != 0) {
        goto block_15;
        }
        M2C_FIELD(temp_r24, u8 *, 0x91) = 1U;
        block_15:
        if ((u8) M2C_FIELD(var_r30, u8 *, 0x14) != (u8) M2C_FIELD(temp_r5, u8 *, 0x15)) {
        goto block_18;
        }
        if ((s8) M2C_FIELD(temp_r24, u8 *, 0x92) != 0) {
        goto block_18;
        }
        M2C_FIELD(temp_r24, u8 *, 0x92) = 1U;
        block_18:
        var_r3 = (u32) M2C_FIELD((temp_r5 + 1), u8 *, 0x15);
        if ((u8) M2C_FIELD(var_r30, u8 *, 0x14) != var_r3) {
        goto block_24;
        }
        var_r3 = (u32) (s8) M2C_FIELD(temp_r24, u8 *, 0x93);
        if (var_r3 != 0) {
        goto block_24;
        }
        M2C_FIELD(temp_r24, u8 *, 0x93) = 1U;
        goto block_24;
        block_21:
        var_r3 = fn_8010942C(var_r26);
        if ((s32) var_r3 != 0) {
        goto block_24;
        }
        var_r3 = var_r26 + 0x90;
        if ((s8) M2C_FIELD(temp_r24 + var_r3, M2C_UNK *, 0) != 0) {
        goto block_24;
        }
        M2C_FIELD(temp_r24 + var_r3, M2C_UNK *, 0) = 1;
        block_24:
        temp_r27 = (void *) (temp_r24 + var_r26);
        temp_r0 = M2C_FIELD(temp_r27, u8 *, 0x90);
        if ((s8) temp_r0 == 3) {
        goto block_38;
        }
        if ((s8) temp_r0 >= 3) {
        goto block_29;
        }
        if ((s8) temp_r0 == 1) {
        goto block_32;
        }
        if ((s8) temp_r0 >= 1) {
        goto block_33;
        }
        goto block_81;
        block_29:
        if ((s8) temp_r0 == 5) {
        goto block_79;
        }
        if ((s8) temp_r0 >= 5) {
        goto block_81;
        }
        goto block_57;
        block_32:
        M2C_FIELD(var_r29, f32 *, 0xB4) = (f32) lbl_8038A21C;
        M2C_FIELD(var_r29, f32 *, 0xC4) = (f32) lbl_8038A258;
        M2C_FIELD(var_r29, f32 *, 0xD4) = (f32) lbl_8038A21C;
        M2C_FIELD(var_r29, f32 *, 0xE4) = (f32) lbl_8038A224;
        M2C_FIELD(var_r29, f32 *, 0xF4) = (f32) lbl_8038A22C;
        M2C_FIELD(var_r29, f32 *, 0x104) = (f32) lbl_8038A21C;
        M2C_FIELD(var_r29, f32 *, 0x114) = (f32) lbl_8038A21C;
        M2C_FIELD(var_r29, f32 *, 0x124) = (f32) lbl_8038A224;
        M2C_FIELD(var_r29, f32 *, 0x134) = (f32) lbl_8038A21C;
        M2C_FIELD(var_r29, f32 *, 0x144) = (f32) lbl_8038A25C;
        M2C_FIELD(var_r29, f32 *, 0x154) = (f32) lbl_8038A260;
        M2C_FIELD(var_r29, f32 *, 0x164) = (f32) lbl_8038A220;
        M2C_FIELD(var_r29, f32 *, 0x174) = (f32) lbl_8038A264;
        M2C_FIELD(var_r29, f32 *, 0x184) = (f32) lbl_8038A268;
        M2C_FIELD(temp_r27, u8 *, 0x1A4) = 0U;
        M2C_FIELD(var_r29, f32 *, 0x194) = (f32) lbl_8038A21C;
        M2C_FIELD(temp_r27, u8 *, 0x90) = (u8) (M2C_FIELD(temp_r27, u8 *, 0x90) + 1);
        block_33:
        M2C_FIELD(var_r29, f32 *, 0xB4) = fn_800317AC(0x898);
        M2C_FIELD(var_r29, f32 *, 0xC4) = fn_800317AC(0x898);
        M2C_FIELD(var_r29, f32 *, 0xD4) = fn_800317AC(0x898);
        temp_ret = fn_800317AC(0x898);
        var_r3 = (*( u32 *)(void *)&(temp_ret));
        M2C_FIELD(var_r29, f32 *, 0xE4) = temp_ret;
        if (lbl_8038A21C != M2C_FIELD(var_r29, f32 *, 0xB4)) {
        goto block_81;
        }
        if (lbl_8038A21C != M2C_FIELD(var_r29, f32 *, 0xC4)) {
        goto block_81;
        }
        if (lbl_8038A21C != M2C_FIELD(var_r29, f32 *, 0xD4)) {
        goto block_81;
        }
        if (lbl_8038A26C != M2C_FIELD(var_r29, f32 *, 0xE4)) {
        goto block_81;
        }
        fn_80091A44(var_r26, 0x9FU, 0U, 0U, 0U, lbl_8038A220);
        var_r3 = (u32) M2C_FIELD(temp_r27, u8 *, 0x90);
        M2C_FIELD(temp_r27, u8 *, 0x90) = (u8) (var_r3 + 1);
        goto block_81;
        block_38:
        M2C_FIELD(var_r29, f32 *, 0x194) = (f32) (M2C_FIELD(var_r29, f32 *, 0x194) + lbl_80385B08);
        if (!(M2C_FIELD(var_r29, f32 *, 0x194) >= lbl_8038A270)) {
        goto block_52;
        }
        M2C_FIELD(var_r29, f32 *, 0x134) = (f32) ((lbl_8038A274 * lbl_80385B08) + M2C_FIELD(var_r29, f32 *, 0x134));
        M2C_FIELD(var_r29, f32 *, 0x144) = (f32) ((lbl_8038A274 * lbl_80385B08) + M2C_FIELD(var_r29, f32 *, 0x144));
        M2C_FIELD(var_r29, f32 *, 0x154) = (f32) ((lbl_8038A274 * lbl_80385B08) + M2C_FIELD(var_r29, f32 *, 0x154));
        M2C_FIELD(var_r29, f32 *, 0x164) = (f32) -((lbl_8038A274 * lbl_80385B08) - M2C_FIELD(var_r29, f32 *, 0x164));
        M2C_FIELD(var_r29, f32 *, 0x174) = (f32) -((lbl_8038A274 * lbl_80385B08) - M2C_FIELD(var_r29, f32 *, 0x174));
        M2C_FIELD(var_r29, f32 *, 0x184) = (f32) -((lbl_8038A274 * lbl_80385B08) - M2C_FIELD(var_r29, f32 *, 0x184));
        var_f1 = M2C_FIELD(var_r29, f32 *, 0x134);
        if (!(var_f1 >= lbl_8038A220)) {
        goto block_41;
        }
        var_f1 -= lbl_8038A220;
        block_41:
        M2C_FIELD(var_r29, f32 *, 0x134) = var_f1;
        var_f1_2 = M2C_FIELD(var_r29, f32 *, 0x144);
        if (!(var_f1_2 >= lbl_8038A220)) {
        goto block_43;
        }
        var_f1_2 -= lbl_8038A220;
        block_43:
        M2C_FIELD(var_r29, f32 *, 0x144) = var_f1_2;
        var_f1_3 = M2C_FIELD(var_r29, f32 *, 0x154);
        if (!(var_f1_3 >= lbl_8038A220)) {
        goto block_45;
        }
        var_f1_3 -= lbl_8038A220;
        block_45:
        M2C_FIELD(var_r29, f32 *, 0x154) = var_f1_3;
        var_f1_4 = M2C_FIELD(var_r29, f32 *, 0x164);
        if (!(var_f1_4 <= lbl_8038A21C)) {
        goto block_47;
        }
        var_f1_4 += lbl_8038A220;
        block_47:
        M2C_FIELD(var_r29, f32 *, 0x164) = var_f1_4;
        var_f1_5 = M2C_FIELD(var_r29, f32 *, 0x174);
        if (!(var_f1_5 <= lbl_8038A21C)) {
        goto block_49;
        }
        var_f1_5 += lbl_8038A220;
        block_49:
        M2C_FIELD(var_r29, f32 *, 0x174) = var_f1_5;
        var_f1_6 = M2C_FIELD(var_r29, f32 *, 0x184);
        if (!(var_f1_6 <= lbl_8038A21C)) {
        goto block_51;
        }
        var_f1_6 += lbl_8038A220;
        block_51:
        M2C_FIELD(var_r29, f32 *, 0x184) = var_f1_6;
        block_52:
        M2C_FIELD(var_r29, f32 *, 0xF4) = (f32) fn_80031848((s32) M2C_FIELD(var_r29, f32 *, 0xF4), 4, 0x44C, 1);
        M2C_FIELD(var_r29, f32 *, 0x104) = (f32) fn_80031848((s32) M2C_FIELD(var_r29, f32 *, 0x104), 0, 0x44C, 1);
        M2C_FIELD(var_r29, f32 *, 0x114) = (f32) fn_80031848((s32) M2C_FIELD(var_r29, f32 *, 0x114), 0x13C, 0x44C, 1);
        temp_r3 = fn_80031848((s32) M2C_FIELD(var_r29, f32 *, 0x124), 0xE0, 0x44C, 1);
        var_r3 = temp_r3 ^ 0x80000000;
        M2C_FIELD(var_r29, f32 *, 0x124) = (f32) temp_r3;
        if (lbl_8038A278 != M2C_FIELD(var_r29, f32 *, 0xF4)) {
        goto block_81;
        }
        if (lbl_8038A21C != M2C_FIELD(var_r29, f32 *, 0x104)) {
        goto block_81;
        }
        if (lbl_8038A27C != M2C_FIELD(var_r29, f32 *, 0x114)) {
        goto block_81;
        }
        if (lbl_8038A224 != M2C_FIELD(var_r29, f32 *, 0x124)) {
        goto block_81;
        }
        var_r3 = (u32) M2C_FIELD(temp_r27, u8 *, 0x90);
        M2C_FIELD(temp_r27, u8 *, 0x90) = (u8) (var_r3 + 1);
        goto block_81;
        block_57:
        M2C_FIELD(var_r29, f32 *, 0x134) = (f32) ((lbl_8038A274 * lbl_80385B08) + M2C_FIELD(var_r29, f32 *, 0x134));
        M2C_FIELD(var_r29, f32 *, 0x144) = (f32) ((lbl_8038A274 * lbl_80385B08) + M2C_FIELD(var_r29, f32 *, 0x144));
        M2C_FIELD(var_r29, f32 *, 0x154) = (f32) ((lbl_8038A274 * lbl_80385B08) + M2C_FIELD(var_r29, f32 *, 0x154));
        M2C_FIELD(var_r29, f32 *, 0x164) = (f32) -((lbl_8038A274 * lbl_80385B08) - M2C_FIELD(var_r29, f32 *, 0x164));
        M2C_FIELD(var_r29, f32 *, 0x174) = (f32) -((lbl_8038A274 * lbl_80385B08) - M2C_FIELD(var_r29, f32 *, 0x174));
        M2C_FIELD(var_r29, f32 *, 0x184) = (f32) -((lbl_8038A274 * lbl_80385B08) - M2C_FIELD(var_r29, f32 *, 0x184));
        M2C_FIELD(var_r29, f32 *, 0x194) = (f32) (M2C_FIELD(var_r29, f32 *, 0x194) + lbl_80385B08);
        if (!(M2C_FIELD(var_r29, f32 *, 0x194) >= lbl_8038A274)) {
        goto block_66;
        }
        if (!(M2C_FIELD(var_r29, f32 *, 0x134) >= lbl_8038A220)) {
        goto block_60;
        }
        var_r3 = (u32) M2C_FIELD(temp_r27, u8 *, 0x1A4);
        M2C_FIELD(temp_r27, u8 *, 0x1A4) = (u8) (var_r3 + 1);
        M2C_FIELD(var_r29, f32 *, 0x134) = (f32) lbl_8038A21C;
        block_60:
        if (!(M2C_FIELD(var_r29, f32 *, 0x144) >= lbl_8038A220)) {
        goto block_62;
        }
        var_r3 = (u32) M2C_FIELD(temp_r27, u8 *, 0x1A4);
        M2C_FIELD(temp_r27, u8 *, 0x1A4) = (u8) (var_r3 + 1);
        M2C_FIELD(var_r29, f32 *, 0x144) = (f32) lbl_8038A21C;
        block_62:
        if (!(M2C_FIELD(var_r29, f32 *, 0x154) >= lbl_8038A220)) {
        goto block_64;
        }
        var_r3 = (u32) M2C_FIELD(temp_r27, u8 *, 0x1A4);
        M2C_FIELD(temp_r27, u8 *, 0x1A4) = (u8) (var_r3 + 1);
        M2C_FIELD(var_r29, f32 *, 0x154) = (f32) lbl_8038A21C;
        block_64:
        if ((s8) M2C_FIELD(temp_r27, u8 *, 0x1A4) < 3) {
        goto block_81;
        }
        var_r3 = (u32) M2C_FIELD(temp_r27, u8 *, 0x90);
        M2C_FIELD(temp_r27, u8 *, 0x90) = (u8) (var_r3 + 1);
        goto block_81;
        block_66:
        var_f1_7 = M2C_FIELD(var_r29, f32 *, 0x134);
        if (!(var_f1_7 >= lbl_8038A220)) {
        goto block_68;
        }
        var_f1_7 -= lbl_8038A220;
        block_68:
        M2C_FIELD(var_r29, f32 *, 0x134) = var_f1_7;
        var_f1_8 = M2C_FIELD(var_r29, f32 *, 0x144);
        if (!(var_f1_8 >= lbl_8038A220)) {
        goto block_70;
        }
        var_f1_8 -= lbl_8038A220;
        block_70:
        M2C_FIELD(var_r29, f32 *, 0x144) = var_f1_8;
        var_f1_9 = M2C_FIELD(var_r29, f32 *, 0x154);
        if (!(var_f1_9 >= lbl_8038A220)) {
        goto block_72;
        }
        var_f1_9 -= lbl_8038A220;
        block_72:
        M2C_FIELD(var_r29, f32 *, 0x154) = var_f1_9;
        var_f1_10 = M2C_FIELD(var_r29, f32 *, 0x164);
        if (!(var_f1_10 <= lbl_8038A21C)) {
        goto block_74;
        }
        var_f1_10 += lbl_8038A220;
        block_74:
        M2C_FIELD(var_r29, f32 *, 0x164) = var_f1_10;
        var_f1_11 = M2C_FIELD(var_r29, f32 *, 0x174);
        if (!(var_f1_11 <= lbl_8038A21C)) {
        goto block_76;
        }
        var_f1_11 += lbl_8038A220;
        block_76:
        M2C_FIELD(var_r29, f32 *, 0x174) = var_f1_11;
        var_f1_12 = M2C_FIELD(var_r29, f32 *, 0x184);
        if (!(var_f1_12 <= lbl_8038A21C)) {
        goto block_78;
        }
        var_f1_12 += lbl_8038A220;
        block_78:
        M2C_FIELD(var_r29, f32 *, 0x184) = var_f1_12;
        goto block_81;
        block_79:
        M2C_FIELD(var_r29, f32 *, 0xF4) = (f32) -((lbl_8038A240 * lbl_80385B00) - M2C_FIELD(var_r29, f32 *, 0xF4));
        M2C_FIELD(var_r29, f32 *, 0x114) = (f32) ((lbl_8038A240 * lbl_80385B00) + M2C_FIELD(var_r29, f32 *, 0x114));
        M2C_FIELD(var_r29, f32 *, 0xC4) = (f32) -((lbl_8038A280 * lbl_80385B00) - M2C_FIELD(var_r29, f32 *, 0xC4));
        M2C_FIELD(var_r29, f32 *, 0xE4) = (f32) ((lbl_8038A280 * lbl_80385B00) + M2C_FIELD(var_r29, f32 *, 0xE4));
        if (!(M2C_FIELD(var_r29, f32 *, 0xB4) <= lbl_8038A258)) {
        goto block_81;
        }
        M2C_FIELD(temp_r27, u8 *, 0x90) = 0U;
        block_81:
        var_r26 += 1;
        var_r30 += 1;
        var_r29 += 4;
        var_r31 += 0x48;
        if ((s32) var_r26 < 4) {
        goto loop_1;
}
