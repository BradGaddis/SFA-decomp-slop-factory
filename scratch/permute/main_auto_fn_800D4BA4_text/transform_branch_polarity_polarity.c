#include "types.h"

extern M2C_UNK memcpy();                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8025ACA0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D2700;
__declspec(section ".data") extern M2C_UNK lbl_802D28C0;
__declspec(section ".data") extern M2C_UNK lbl_802D28CC;
extern f32 lbl_80385B08;
extern f32 lbl_803861AC;
extern u32 lbl_803861B0;
extern f32 lbl_803861BC;
extern const f32 lbl_8038946C;
extern f32 lbl_80389470;
extern const f32 lbl_80389474;
extern const f32 lbl_80389498;
extern const f32 lbl_8038949C;
extern const f32 lbl_803894A0;
extern const f64 lbl_803894A8;
extern const f32 lbl_803894B0;
extern const f32 lbl_803894B4;

u32 fn_800D4BA4(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    M2C_UNK *var_r4_3;
    f32 temp_f1;
    f32 temp_f1_2;
    u32 var_r3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 var_f0_2;
    f32 var_f1;
    f64 var_f0;
    s16 temp_r31;
    s32 *temp_r4;
    s32 var_r29;
    s32 var_r29_2;
    s32 var_r29_3;
    s32 var_r29_4;
    s32 var_r29_5;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r4_4;
    u16 temp_r3_9;
    u32 *temp_r3_2;
    u32 *temp_r3_7;
    u32 temp_r30;
    u32 temp_r3;
    u32 var_r0;
    u32 var_r0_2;
    u32 var_r31;
    f32 temp_f1_3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 var_r0_3;
    u8 var_r0_4;
    u8 var_r0_5;
    u8 var_r4;
    u8 var_r4_2;
    void **temp_r3_13;
    void **temp_r3_3;
    void **temp_r3_4;
    void **temp_r3_5;
    void **temp_r3_6;
    void *temp_r3_10;
    void *temp_r3_11;
    void *temp_r3_12;
    void *temp_r3_14;
    void *temp_r3_8;

    u8 *sp4C;
    u8 *sp48;
    var_r3 = arg0;
    temp_r30 = var_r3;
    var_r4_3 = &lbl_802D2700;
    if (M2C_FIELD(var_r3, u16 *, 0x44) & 0x8000) {
        goto block_127;
    }
    var_r3 = (u32) &lbl_802A2B60;
    if (!(M2C_FIELD((u32) &lbl_802A2B60, u16 *, 0x148) & 1)) {
        goto block_3;
    }
    return (u32) &lbl_802A2B60;
block_3:
    temp_f2 = lbl_80385B08 * M2C_FIELD(temp_r30, f32 *, 0x60);
    lbl_803861BC = temp_f2;
    M2C_FIELD(temp_r30, f32 *, 0x50) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x50) + temp_f2);
    if (M2C_FIELD(temp_r30, f32 *, 0x50) < lbl_8038946C) {
        goto block_127;
    }
    if (!(M2C_FIELD(temp_r30, u16 *, 0x44) & 4)) {
        goto block_6;
    }
    lbl_803861BC = M2C_FIELD(temp_r30, f32 *, 0x5C);
    M2C_FIELD(temp_r30, u16 *, 0x44) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x44) & 0xFFFFFFFB);
block_6:
    temp_r3 = M2C_FIELD(temp_r30, u32 *, 0x1A4);
    var_r31 = 0U;
    if (!(temp_r3 == 0)) {
        return var_r3;
    }
        goto block_9;
        }
        if (fn_800EB4A0(temp_r3) != 0) {
        goto block_9;
        }
        var_r31 = 1U;
        block_9:
        if (!(M2C_FIELD(temp_r30, u8 *, 0x1AB) & 0x10)) {
        goto block_16;
        }
        temp_r3_2 = M2C_FIELD(temp_r30, u32 **, 0x1AC);
        var_r4 = 0;
        if (temp_r3_2 == NULL) {
        goto block_13;
        }
        if ((u32) *temp_r3_2 != (u32) M2C_FIELD(temp_r30, u32 *, 0x1B0)) {
        goto block_13;
        }
        var_r4 = 1;
        block_13:
        if (var_r4 != 0) {
        goto block_16;
        }
        M2C_FIELD(temp_r30, u8 *, 0x1AB) = (u8) (M2C_FIELD(temp_r30, u8 *, 0x1AB) & 0xFFFFFFEF);
        M2C_FIELD(temp_r30, u8 *, 0x1AB) = (u8) (M2C_FIELD(temp_r30, u8 *, 0x1AB) | 0x20);
        M2C_FIELD(temp_r30, f32 *, 0x1BC) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x1BC) + M2C_FIELD(temp_r30, f32 *, 0x50));
        if (lbl_80389474 == M2C_FIELD(temp_r30, f32 *, 0x1C0)) {
        goto block_16;
        }
        M2C_FIELD(temp_r30, u8 *, 0x1AB) = (u8) (M2C_FIELD(temp_r30, u8 *, 0x1AB) | 0x40);
        M2C_FIELD(temp_r30, f32 *, 0x1C0) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x1C0) + M2C_FIELD(temp_r30, f32 *, 0x50));
        block_16:
        var_r3 = (u32) M2C_FIELD(temp_r30, u8 *, 0x1AB);
        if (!(var_r3 & 4)) {
        goto block_18;
        }
        ((s32)0);
        if (M2C_FIELD(temp_r30, f32 *, 0x50) == M2C_FIELD(temp_r30, f32 *, 0x1B8)) {
        goto block_27;
        }
        block_18:
        if (!(var_r3 & 0x40)) {
        goto block_20;
        }
        ((s32)0);
        if (M2C_FIELD(temp_r30, f32 *, 0x50) == M2C_FIELD(temp_r30, f32 *, 0x1C0)) {
        goto block_27;
        }
        block_20:
        var_r29 = 0;
        goto loop_24;
        block_21:
        temp_r3_3 = (void **) (M2C_FIELD(temp_r30, s32 *, 0x1D8) + (M2C_FIELD(temp_r30, u16 *, 0x1D4) * var_r29));
        var_r3 = M2C_FIELD(*temp_r3_3, u32 (**)(void **), 0xC)(temp_r3_3);
        if (var_r3 == 0) {
        goto block_23;
        }
        var_r0 = 1U;
        goto block_26;
        block_23:
        var_r29 += 1;
        loop_24:
        if (var_r29 < (s32) M2C_FIELD(temp_r30, u8 *, 0x1D6)) {
        goto block_21;
        }
        var_r0 = 0U;
        block_26:
        if (var_r0 != 0U) {
        goto block_28;
        }
        block_27:
        var_r31 = 1U;
        goto block_31;
        block_28:
        temp_r4 = M2C_FIELD(temp_r30, s32 **, 0x3C);
        if (!temp_r4) {
        goto block_31;
        }
        var_r3 = (u32) -((M2C_FIELD(temp_r30, u8 *, 0x48) == 0) & 1);
        if ((s32) *temp_r4 >= (s32) (0x14 & ~var_r3)) {
        goto block_31;
        }
        var_r31 = 1U;
        block_31:
        if (var_r31 == 0U) {
        goto block_48;
        }
        if (!(M2C_FIELD(temp_r30, u16 *, 0x44) & 1)) {
        goto block_37;
        }
        var_r29_2 = 0;
        goto loop_35;
        block_34:
        temp_r3_4 = (void **) (M2C_FIELD(temp_r30, s32 *, 0x1D8) + (M2C_FIELD(temp_r30, u16 *, 0x1D4) * var_r29_2));
        M2C_FIELD(*temp_r3_4, M2C_UNK (**)(void **), 0x24)(temp_r3_4);
        var_r29_2 += 1;
        loop_35:
        if (var_r29_2 < (s32) M2C_FIELD(temp_r30, u8 *, 0x1D6)) {
        goto block_34;
        }
        M2C_FIELD(temp_r30, u8 *, 0x1D6) = 0U;
        fn_8003CE84((u32) &lbl_802B2900, temp_r30);
        return fn_8003CFD0((u32) &lbl_802B2900, temp_r30);
        block_37:
        var_r29_3 = 0;
        goto loop_41;
        block_38:
        temp_r3_5 = (void **) (M2C_FIELD(temp_r30, s32 *, 0x1D8) + (M2C_FIELD(temp_r30, u16 *, 0x1D4) * var_r29_3));
        var_r3 = M2C_FIELD(*temp_r3_5, u32 (**)(void **), 0xC)(temp_r3_5);
        if (var_r3 == 0) {
        goto block_40;
        }
        var_r0_2 = 1U;
        goto block_43;
        block_40:
        var_r29_3 += 1;
        loop_41:
        if (var_r29_3 < (s32) M2C_FIELD(temp_r30, u8 *, 0x1D6)) {
        goto block_38;
        }
        var_r0_2 = 0U;
        block_43:
        if (var_r0_2 == 0U) {
        goto block_127;
        }
        var_r29_4 = 0;
        goto loop_46;
        block_45:
        temp_r3_6 = (void **) (M2C_FIELD(temp_r30, s32 *, 0x1D8) + (M2C_FIELD(temp_r30, u16 *, 0x1D4) * var_r29_4));
        var_r3 = M2C_FIELD(*temp_r3_6, u32 (**)(void **), 0x24)(temp_r3_6);
        var_r29_4 += 1;
        loop_46:
        if (var_r29_4 < (s32) M2C_FIELD(temp_r30, u8 *, 0x1D6)) {
        goto block_45;
block_48:
    temp_r3_7 = M2C_FIELD(temp_r30, u32 **, 0x1AC);
    var_r4_2 = 0;
    if (temp_r3_7 == NULL) {
        goto block_51;
    }
    if ((u32) *temp_r3_7 != (u32) M2C_FIELD(temp_r30, u32 *, 0x1B0)) {
        goto block_51;
    }
    var_r4_2 = 1;
block_51:
    if (var_r4_2 != 0) {
        goto block_56;
    }
    if (M2C_FIELD(temp_r30, u16 *, 0x44) & 0x1000) {
        goto block_56;
    }
    if ((u32) M2C_FIELD(temp_r30, u32 *, 0xE0) != (u32) &lbl_8025ACA0) {
        goto block_55;
    }
    if ((u32) M2C_FIELD(temp_r30, u32 *, 0xE4) == (u32) &lbl_802D28C0) {
        goto block_56;
    }
block_55:
    fn_800D3E08(temp_r30);
block_56:
    if (M2C_FIELD(temp_r30, u8 *, 0x47) & 0x80) {
        goto block_69;
    }
    temp_f2_2 = M2C_FIELD(temp_r30, f32 *, 0x128);
    var_r0_3 = 0;
    if (temp_f2_2 != M2C_FIELD(&lbl_802D2700, f32 *, 0)) {
        goto block_60;
    }
    if (M2C_FIELD(temp_r30, f32 *, 0x12C) != M2C_FIELD(&lbl_802D2700, f32 *, 4)) {
        goto block_60;
    }
    if (M2C_FIELD(temp_r30, f32 *, 0x130) == M2C_FIELD(&lbl_802D2700, f32 *, 8)) {
        goto block_61;
    }
block_60:
    var_r0_3 = 1;
block_61:
    if (var_r0_3 == 0) {
        goto block_63;
    }
    M2C_FIELD(temp_r30, f32 *, 0x110) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x110) + (temp_f2_2 * lbl_803861BC));
    M2C_FIELD(temp_r30, f32 *, 0x114) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x114) + (M2C_FIELD(temp_r30, f32 *, 0x12C) * lbl_803861BC));
    M2C_FIELD(temp_r30, f32 *, 0x118) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x118) + (M2C_FIELD(temp_r30, f32 *, 0x130) * lbl_803861BC));
block_63:
    temp_f2_3 = M2C_FIELD(temp_r30, f32 *, 0x110);
    var_r0_4 = 0;
    if (temp_f2_3 != M2C_FIELD(&lbl_802D2700, f32 *, 0)) {
        goto block_66;
    }
    if (M2C_FIELD(temp_r30, f32 *, 0x114) != M2C_FIELD(&lbl_802D2700, f32 *, 4)) {
        goto block_66;
    }
    if (M2C_FIELD(temp_r30, f32 *, 0x118) == M2C_FIELD(&lbl_802D2700, f32 *, 8)) {
        goto block_67;
    }
block_66:
    var_r0_4 = 1;
block_67:
    if (var_r0_4 == 0) {
        goto block_69;
    }
    temp_r3_8 = (void *) (temp_r30 + M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x6C), u8 *, 0xA));
    M2C_FIELD(temp_r3_8, f32 *, 0x6C) = (f32) (M2C_FIELD(temp_r3_8, f32 *, 0x6C) + (temp_f2_3 * lbl_803861BC));
    M2C_FIELD(temp_r3_8, f32 *, 0x70) = (f32) (M2C_FIELD(temp_r3_8, f32 *, 0x70) + (M2C_FIELD(temp_r30, f32 *, 0x114) * lbl_803861BC));
    M2C_FIELD(temp_r3_8, f32 *, 0x74) = (f32) (M2C_FIELD(temp_r3_8, f32 *, 0x74) + (M2C_FIELD(temp_r30, f32 *, 0x118) * lbl_803861BC));
block_69:
    temp_f2_4 = M2C_FIELD(temp_r30, f32 *, 0x144);
    if (temp_f2_4 != lbl_8038946C) {
        goto block_72;
    }
    if (M2C_FIELD(temp_r30, f32 *, 0x148) != lbl_8038946C) {
        goto block_72;
    }
    if (M2C_FIELD(temp_r30, f32 *, 0x14C) == lbl_8038946C) {
        goto block_73;
    }
block_72:
    M2C_FIELD(temp_r30, f32 *, 0x138) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x138) + (temp_f2_4 * lbl_803861BC));
    M2C_FIELD(temp_r30, f32 *, 0x13C) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x13C) + (M2C_FIELD(temp_r30, f32 *, 0x148) * lbl_803861BC));
    M2C_FIELD(temp_r30, f32 *, 0x140) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x140) + (M2C_FIELD(temp_r30, f32 *, 0x14C) * lbl_803861BC));
block_73:
    temp_f2_5 = M2C_FIELD(temp_r30, f32 *, 0x138);
    if (temp_f2_5 != lbl_8038946C) {
        goto block_76;
    }
    if (M2C_FIELD(temp_r30, f32 *, 0x13C) != lbl_8038946C) {
        goto block_76;
    }
    if (M2C_FIELD(temp_r30, f32 *, 0x140) == lbl_8038946C) {
        goto block_80;
    }
block_76:
    M2C_FIELD(temp_r30, s16 *, 0x150) = (s16) (M2C_FIELD(temp_r30, s16 *, 0x150) + (s32) ((lbl_80389498 * (temp_f2_5 * lbl_803861BC)) / lbl_8038949C));
    M2C_FIELD(temp_r30, s16 *, 0x152) = (s16) (M2C_FIELD(temp_r30, s16 *, 0x152) + (s32) ((lbl_80389498 * (M2C_FIELD(temp_r30, f32 *, 0x13C) * lbl_803861BC)) / lbl_8038949C));
    M2C_FIELD(temp_r30, s16 *, 0x154) = (s16) (M2C_FIELD(temp_r30, s16 *, 0x154) + (s32) ((lbl_80389498 * (M2C_FIELD(temp_r30, f32 *, 0x140) * lbl_803861BC)) / lbl_8038949C));
    temp_r0 = M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x6C), u8 *, 9);
    if (temp_r0 == 0) {
        goto block_78;
    }
    var_r3_2 = temp_r30 + temp_r0 + 0x6C;
    goto block_79;
block_78:
    var_r3_2 = 0;
block_79:
    fn_800139B8(var_r3_2, temp_r30 + 0x150, 4, var_r3_2 + 0x24);
block_80:
    temp_f2_6 = M2C_FIELD(temp_r30, f32 *, 0x134);
    if (lbl_8038946C == temp_f2_6) {
        goto block_82;
    }
    M2C_FIELD(temp_r30, f32 *, 0xE8) = (f32) ((temp_f2_6 * lbl_803861BC) + M2C_FIELD(temp_r30, f32 *, 0xE8));
block_82:
    temp_f3 = M2C_FIELD(temp_r30, f32 *, 0x58);
    if (lbl_8038946C == temp_f3) {
        goto block_87;
    }
    M2C_FIELD(temp_r30, f32 *, 0x54) = (f32) ((temp_f3 * lbl_80385B08) + M2C_FIELD(temp_r30, f32 *, 0x54));
    temp_f1 = M2C_FIELD(temp_r30, f32 *, 0x54);
    if (!(temp_f1 < lbl_8038946C)) {
        goto block_85;
    }
    M2C_FIELD(temp_r30, f32 *, 0x54) = (f32) lbl_8038946C;
    goto block_87;
block_85:
    if (!(temp_f1 > lbl_80389470)) {
        goto block_87;
    }
    M2C_FIELD(temp_r30, f32 *, 0x54) = (f32) lbl_80389470;
block_87:
    fn_800D5E48(temp_r30);
    temp_r3_9 = M2C_FIELD(temp_r30, u16 *, 0x44);
    if (!(temp_r3_9 & 2)) {
        goto block_89;
    }
    M2C_FIELD(temp_r30, u16 *, 0x44) = (u16) (temp_r3_9 & 0xFFFFFFFD);
    temp_f3_2 = -lbl_803861BC;
    M2C_FIELD(temp_r30, f32 *, 0xF8) = (f32) (M2C_FIELD(temp_r30, f32 *, 0xEC) * temp_f3_2);
    M2C_FIELD(temp_r30, f32 *, 0xFC) = (f32) (M2C_FIELD(temp_r30, f32 *, 0xF0) * temp_f3_2);
    M2C_FIELD(temp_r30, f32 *, 0x100) = (f32) (M2C_FIELD(temp_r30, f32 *, 0xF4) * temp_f3_2);
    goto block_90;
block_89:
    temp_r3_10 = (void *) (temp_r30 + M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x6C), u8 *, 8));
    M2C_FIELD(temp_r30, f32 *, 0xF8) = (f32) (M2C_FIELD(temp_r30, f32 *, 0xEC) - M2C_FIELD(temp_r3_10, f32 *, 0x6C));
    M2C_FIELD(temp_r30, f32 *, 0xFC) = (f32) (M2C_FIELD(temp_r30, f32 *, 0xF0) - M2C_FIELD(temp_r3_10, f32 *, 0x70));
    M2C_FIELD(temp_r30, f32 *, 0x100) = (f32) (M2C_FIELD(temp_r30, f32 *, 0xF4) - M2C_FIELD(temp_r3_10, f32 *, 0x74));
block_90:
    temp_r3_11 = (void *) (temp_r30 + M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x6C), u8 *, 8));
    M2C_FIELD(temp_r30, f32 *, 0xEC) = (f32) M2C_FIELD(temp_r3_11, f32 *, 0x6C);
    M2C_FIELD(temp_r30, f32 *, 0xF0) = (f32) M2C_FIELD(temp_r3_11, f32 *, 0x70);
    M2C_FIELD(temp_r30, f32 *, 0xF4) = (f32) M2C_FIELD(temp_r3_11, f32 *, 0x74);
    if (!(M2C_FIELD(temp_r30, u8 *, 0x47) & 0x80)) {
        goto block_92;
    }
    var_r4_3 = (int *) (temp_r30 + 0x110);
    goto block_93;
block_92:
block_93:
    M2C_FIELD(&lbl_802D28CC, f32 *, 0) = (f32) M2C_FIELD(var_r4_3, f32 *, 0);
    M2C_FIELD(&lbl_802D28CC, f32 *, 4) = (f32) M2C_FIELD(var_r4_3, f32 *, 4);
    M2C_FIELD(&lbl_802D28CC, f32 *, 8) = (f32) M2C_FIELD(var_r4_3, f32 *, 8);
    if (M2C_FIELD(temp_r30, u8 *, 0x47) & 0x40) {
        goto block_95;
    }
    fn_80089FA4(&sp44);
    M2C_FIELD(&lbl_802D28CC, f32 *, 0) = (f32) (M2C_FIELD(&lbl_802D28CC, f32 *, 0) + (sp44 * lbl_803894A0));
    M2C_FIELD(&lbl_802D28CC, f32 *, 4) = (f32) (M2C_FIELD(&lbl_802D28CC, f32 *, 4) + ((u32) sp48 * lbl_803894A0));
    M2C_FIELD(&lbl_802D28CC, f32 *, 8) = (f32) (M2C_FIELD(&lbl_802D28CC, f32 *, 8) + ((u32) sp4C * lbl_803894A0));
block_95:
    M2C_FIELD(&lbl_802D28CC, f32 *, 0) = (f32) ((f64) M2C_FIELD(&lbl_802D28CC, f32 *, 0) * (f64) lbl_803861BC);
    M2C_FIELD(&lbl_802D28CC, f32 *, 4) = (f32) ((f64) M2C_FIELD(&lbl_802D28CC, f32 *, 4) * (f64) lbl_803861BC);
    M2C_FIELD(&lbl_802D28CC, f32 *, 8) = (f32) ((f64) M2C_FIELD(&lbl_802D28CC, f32 *, 8) * (f64) lbl_803861BC);
    if (!(M2C_FIELD(temp_r30, u8 *, 0x47) & 0x20)) {
        goto block_113;
    }
    temp_f2_7 = M2C_FIELD(temp_r30, f32 *, 0xF8);
    var_r0_5 = 0;
    if (temp_f2_7 != M2C_FIELD(&lbl_802D2700, f32 *, 0)) {
        goto block_99;
    }
    if (M2C_FIELD(temp_r30, f32 *, 0xFC) != M2C_FIELD(&lbl_802D2700, f32 *, 4)) {
        goto block_99;
    }
    if (M2C_FIELD(temp_r30, f32 *, 0x100) == M2C_FIELD(&lbl_802D2700, f32 *, 8)) {
        goto block_100;
    }
block_99:
    var_r0_5 = 1;
block_100:
    if (var_r0_5 == 0) {
        goto block_113;
    }
    sp20 = temp_f2_7 * lbl_80389474;
    sp28 = M2C_FIELD(temp_r30, f32 *, 0x100) * lbl_80389474;
    sp24 = M2C_FIELD(temp_r30, f32 *, 0xFC) * lbl_80389474;
    sp40 = sp28;
    sp38 = sp20;
    *((s32 *) &sp3C) = sp24;
    temp_r31 = fn_8015F1BC(sp38, sp40, lbl_80389474);
    temp_f1_2 = (sp38 * sp38) + (sp40 * sp40);
    if (lbl_8038946C != temp_f1_2) {
        goto block_103;
    }
    var_f0 = lbl_803894A8;
    goto block_104;
block_103:
    var_f0 = (f64) temp_f1_2 * __frsqrte(temp_f1_2);
block_104:
    var_r3_3 = 0;
    M2C_FIELD(temp_r30, s16 *, 0x150) = (s16) -fn_8015F1BC(sp3C, (f32) var_f0, ((s32)0));
    M2C_FIELD(temp_r30, s16 *, 0x152) = temp_r31;
    M2C_FIELD(temp_r30, s16 *, 0x154) = 0;
    temp_r0_2 = M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x6C), u8 *, 9);
    if (temp_r0_2 == 0) {
        goto block_106;
    }
    var_r3_3 = temp_r30 + temp_r0_2 + 0x6C;
block_106:
    fn_800139B8(var_r3_3, temp_r30 + 0x150, 4, var_r3_3 + 0x24);
    temp_r3_12 = M2C_FIELD(temp_r30, void **, 0x6C);
    temp_r0_3 = M2C_FIELD(temp_r3_12, u8 *, 9);
    if (temp_r0_3 == 0) {
        goto block_108;
    }
    var_r4_4 = temp_r30 + temp_r0_3 + 0x6C;
    goto block_109;
block_108:
    var_r4_4 = 0;
block_109:
    temp_r0_4 = M2C_FIELD(temp_r3_12, u8 *, 7);
    if (temp_r0_4 == 0) {
        goto block_111;
    }
    var_r3_4 = temp_r30 + temp_r0_4 + 0x6C;
    goto block_112;
block_111:
    var_r3_4 = 0;
block_112:
    memcpy(var_r3_4, var_r4_4, 0x24);
block_113:
    lbl_803861B0 = 1U;
    var_r29_5 = 0;
    lbl_803861AC = lbl_803894B0;
    goto loop_115;
block_114:
    temp_r3_13 = (void **) (M2C_FIELD(temp_r30, s32 *, 0x1D8) + (M2C_FIELD(temp_r30, u16 *, 0x1D4) * var_r29_5));
    M2C_FIELD(*temp_r3_13, M2C_UNK (**)(void **), 0x28)(temp_r3_13);
    var_r29_5 += 1;
loop_115:
    if (var_r29_5 < (s32) M2C_FIELD(temp_r30, u8 *, 0x1D6)) {
        goto block_114;
    }
    if ((u32) lbl_803861B0 == 0U) {
        goto block_118;
    }
    temp_r3_14 = (void *) (temp_r30 + M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x6C), u8 *, 8));
    M2C_FIELD(temp_r30, f32 *, 0x16C) = (f32) M2C_FIELD(temp_r3_14, f32 *, 0x6C);
    M2C_FIELD(temp_r30, f32 *, 0x170) = (f32) M2C_FIELD(temp_r3_14, f32 *, 0x70);
    M2C_FIELD(temp_r30, f32 *, 0x174) = (f32) M2C_FIELD(temp_r3_14, f32 *, 0x74);
    M2C_FIELD(temp_r30, f32 *, 0x160) = (f32) M2C_FIELD(temp_r30, f32 *, 0x16C);
    M2C_FIELD(temp_r30, f32 *, 0x164) = (f32) M2C_FIELD(temp_r30, f32 *, 0x170);
    M2C_FIELD(temp_r30, f32 *, 0x168) = (f32) M2C_FIELD(temp_r30, f32 *, 0x174);
block_118:
    temp_f1_3 = M2C_FIELD(temp_r30, f32 *, 0x160) + M2C_FIELD(temp_r30, f32 *, 0x16C);
    temp_f4 = M2C_FIELD(temp_r30, f32 *, 0x164) + M2C_FIELD(temp_r30, f32 *, 0x170);
    temp_f5 = M2C_FIELD(temp_r30, f32 *, 0x168) + M2C_FIELD(temp_r30, f32 *, 0x174);
    sp14 = temp_f1_3;
    sp18 = temp_f4;
    M2C_FIELD(temp_r30, f32 *, 0x178) = (f32) ((f32) temp_f1_3 * lbl_803894B4);
    M2C_FIELD(temp_r30, f32 *, 0x17C) = (f32) ((f32) temp_f4 * lbl_803894B4);
    M2C_FIELD(temp_r30, f32 *, 0x180) = (f32) ((f32) temp_f5 * lbl_803894B4);
    sp8 = M2C_FIELD(temp_r30, f32 *, 0x16C) - M2C_FIELD(temp_r30, f32 *, 0x178);
    spC = M2C_FIELD(temp_r30, f32 *, 0x170) - M2C_FIELD(temp_r30, f32 *, 0x17C);
    var_r3 = (*( u32 *)(void *)&(sp8));
    sp2C = (*( f32 *)(void *)&(var_r3));
    sp30 = spC;
    var_f1 = sp2C;
    sp10 = M2C_FIELD(temp_r30, f32 *, 0x174) - M2C_FIELD(temp_r30, f32 *, 0x180);
    var_f0_2 = sp30;
    sp1C = temp_f5;
    sp34 = sp10;
    if (!(var_f1 > var_f0_2)) {
        goto block_122;
    }
    if (!(var_f1 > sp34)) {
        goto block_121;
    }
    goto block_126;
block_121:
    var_f1 = sp34;
    goto block_126;
block_122:
    if (!(var_f0_2 > sp34)) {
        goto block_124;
    }
    goto block_125;
block_124:
    var_f0_2 = sp34;
block_125:
    var_f1 = var_f0_2;
block_126:
    M2C_FIELD(temp_r30, f32 *, 0x184) = var_f1;
    M2C_FIELD(temp_r30, f32 *, 0x184) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x184) + lbl_803861AC);
block_127:
    return var_r3;
}
