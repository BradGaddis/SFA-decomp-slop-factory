#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80227990;
extern M2C_UNK lbl_803851F8;
extern const f32 lbl_8038780C;
extern const f32 lbl_80387810;
extern f32 lbl_80387814;
extern f32 lbl_8038781C;
extern const f32 lbl_80387830;
extern const f32 lbl_80387834;
extern const f32 lbl_8038789C;
extern const f32 lbl_803878F8;
extern f32 lbl_803878FC;
extern f32 lbl_80387900;

u32 fn_8004E73C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 spB8;
    M2C_UNK spA4;
    M2C_UNK sp70;
    f32 sp6C;
    s32 sp68;
    s32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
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
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    u32 var_r0;
    u32 var_r4;

    u8 *spC0;
    u8 *spD4;
    u8 *spB0;
    u8 *spBC;
    u8 *spAA;
    __typeof__(fn_80061F84((u32) &sp58, (u32) &sp4C, (u32) &spA4, arg0, 2U, lbl_8038789C, lbl_80387900, lbl_8038780C, ((s32)0), ((s32)0))) __m2c_bw1;
    __typeof__(fn_80061EE4(lbl_80387814, spBC, ((s32)0), ((s32)0), ((s32)0), ((s32)0))) __m2c_bw2;
    __typeof__(fn_80061F84((u32) &sp10, (u32) &sp28, (u32) &sp70, arg0, 2U, temp_f30, temp_f31_3, temp_f3_2, temp_f4, lbl_8038780C)) __m2c_bw3;
    __typeof__(fn_80061EE4(lbl_8038789C, temp_f2_3, lbl_80387830, temp_f4_2, ((s32)0), ((s32)0))) __m2c_bw4;
    if (!(M2C_FIELD(arg0, f32 *, 0x2E4) > lbl_8038780C)) {
        goto block_2;
    }
    return 0U;
block_2:
    sp68 = 0;
    sp64 = (s32) (lbl_8038781C * M2C_FIELD(arg0, f32 *, 0x2C4));
    sp6C = lbl_803878F8 * (lbl_803878FC * (lbl_80387834 * M2C_FIELD(arg0, f32 *, 0x110)));
    fn_8003C754(&sp58, &sp64);
    sp58 += M2C_FIELD(arg0, f32 *, 0x80);
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x84);
    sp5C += temp_f3;
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x88);
    sp60 += temp_f2;
    if (fn_800610CC(arg0 + 0x80, (u32) &sp58, (u32) &spA4, arg0, 2U, lbl_80387814, temp_f2, temp_f3, ((s32)0), ((s32)0)) == 0) {
        goto block_4;
    }
    return 0U;
block_4:
    sp4C = lbl_8038780C;
    sp50 = lbl_80387810;
    sp54 = lbl_8038780C;
    __m2c_bw1 = (fn_80061F84((u32) &sp58, (u32) &sp4C, (u32) &spA4, arg0, 2U, lbl_8038789C, lbl_80387900, lbl_8038780C, ((s32)0), ((s32)0)));
    if (!((*( f32 *)(void *)&__m2c_bw1) < lbl_8038780C)) {
        goto block_6;
    }
    return 0U;
block_6:
    if (!((u32) spB0 < fn_8015EFD0((int) 0x3000))) {
        goto block_8;
    }
    return 0U;
block_8:
    if (spD4 == 0U) {
        goto block_10;
    }
    return 0U;
block_10:
    temp_f31 = M2C_FIELD(fn_8005751C(), f32 *, 8);
    temp_f1 = spB8 * spB8;
    temp_f2_2 = M2C_FIELD(fn_8005751C(), f32 *, 8) * temp_f31;
    if ((temp_f1 + ((u32) spC0 * (u32) spC0)) > temp_f2_2) {
        goto block_12;
    }
    if (fn_8006F280((u32) &spB8, 0U, temp_f1, temp_f2_2) >= 0) {
        goto block_13;
    }
block_12:
    var_r0 = 1U;
    goto block_14;
block_13:
    var_r0 = 0U;
block_14:
    if (var_r0 == 0U) {
        goto block_16;
    }
    return 0U;
block_16:
    sp58 = spB8;
    sp5C = (float)(u32) (spBC);
    sp60 = (float)(u32) (spC0);
    __m2c_bw2 = (fn_80061EE4(lbl_80387814, spBC, ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    if (!((*( f32 *)(void *)&__m2c_bw2) > lbl_8038780C)) {
        goto block_20;
    }
    if (!((u32) spB0 < fn_8015EFD0((int) 0x3000))) {
        goto block_19;
    }
    return 0U;
block_19:
    sp58 = spB8;
    sp5C = (float)(u32) (spBC);
    sp60 = (float)(u32) (spC0);
block_20:
    temp_f30 = M2C_FIELD(&lbl_80227990, f32 *, 0x30);
    temp_f31_2 = (M2C_FIELD(&lbl_80227990, f32 *, 0) + M2C_FIELD(&lbl_80227990, f32 *, 0x18)) * lbl_80387830;
    sp10 = sp58;
    sp18 = sp60;
    spC = 0;
    spA = 0;
    sp14 = lbl_8038789C + (sp5C + temp_f31_2);
    sp8 = 0;
    sp1C = temp_f30;
    sp20 = temp_f31_2;
    sp24 = temp_f30;
    fn_80063C28((s32) &sp10, (s32) &sp8, 0, (s32) &sp1C, (s32) &sp70, (s32) arg0, 2);
    if (!(((s32)0) > lbl_8038780C)) {
        goto block_22;
    }
    var_r4 = 0U;
    goto block_25;
block_22:
    temp_f31_3 = temp_f31_2 * lbl_80387814;
    temp_f4 = sp5C + temp_f31_3;
    sp28 = lbl_8038780C;
    temp_f3_2 = temp_f4 + *((u8 *)&lbl_803851F8 + (M2C_FIELD(arg0, u8 *, 0x155) * 4));
    sp2C = lbl_80387810;
    sp14 = temp_f3_2;
    sp30 = lbl_8038780C;
    __m2c_bw3 = (fn_80061F84((u32) &sp10, (u32) &sp28, (u32) &sp70, arg0, 2U, temp_f30, temp_f31_3, temp_f3_2, temp_f4, lbl_8038780C));
    if (!((*( f32 *)(void *)&__m2c_bw3) > lbl_8038780C)) {
        goto block_24;
    }
    var_r4 = 0U;
    goto block_25;
block_24:
    var_r4 = 1U;
    M2C_FIELD(arg0, f32 *, 0x33C) = sp58;
    M2C_FIELD(arg0, f32 *, 0x340) = (f32) (sp5C + *((u8 *)&lbl_803851F8 + (M2C_FIELD(arg0, u8 *, 0x155) * 4)));
    M2C_FIELD(arg0, f32 *, 0x344) = sp60;
block_25:
    if (var_r4 != 0U) {
        goto block_27;
    }
    return 0U;
block_27:
    temp_f4_2 = M2C_FIELD(arg0, f32 *, 0x33C);
    sp40 = temp_f4_2;
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x340) - *((u8 *)&lbl_803851F8 + (M2C_FIELD(arg0, u8 *, 0x155) * 4));
    sp44 = lbl_80387830 + temp_f0;
    temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x344);
    sp48 = temp_f2_3;
    sp34 = temp_f4_2;
    sp38 = temp_f0 - lbl_80387830;
    sp3C = temp_f2_3;
    ((s32)0);
    __m2c_bw4 = (fn_80061EE4(lbl_8038789C, temp_f2_3, lbl_80387830, temp_f4_2, ((s32)0), ((s32)0)));
    if ((*( f32 *)(void *)&__m2c_bw4) != lbl_8038780C) {
        goto block_29;
    }
    return 0U;
block_29:
    if ((u32) spAA != 0x1F) {
        goto block_31;
    }
    return 0U;
block_31:
    return spD4 == 0U;
}
