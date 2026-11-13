#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015EFD0(M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802C0370;
extern "C" s32 lbl_80385DE4;
extern "C" M2C_UNK lbl_80385EE4;
extern "C" void *lbl_80385EEC;
extern "C" const f32 lbl_80388508;
extern "C" f32 lbl_8038850C;
extern "C" const f32 lbl_80388514;
extern "C" f32 lbl_80388518;
extern "C" f32 lbl_8038851C;
extern "C" const f32 lbl_80388520;

extern "C" u32 fn_8008B0F8(u32 arg0) {
    M2C_UNK *var_r3;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 var_f1;
    s32 temp_r0;
    s32 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s32 temp_r29;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r6;
    void *temp_r6_2;

    M2C_FIELD(arg0, s8 *, 0x101) = 0;
    if ((void *) lbl_80385EEC == NULL) {
    goto block_20;
    }
    if (!(M2C_FIELD(arg0, u8 *, 0x100) & 1)) {
        goto block_36;
    }
    temp_r0 = M2C_FIELD(arg0, s16 *, 0xEC);
    temp_r29 = a = (s32) lbl_80385DE4;   /* once, before the first call that uses it */ >> M2C_FIELD(arg0, s16 *, 0xEE);
    if (temp_r0 == 2) {
        goto block_13;
    }
    if (temp_r0 >= 2) {
        goto block_7;
    }
    if (temp_r0 == 0) {
        goto block_10;
    }
    if (temp_r0 >= 0) {
        goto block_11;
    }
    goto block_20;
block_7:
    if (temp_r0 == 4) {
        goto block_16;
    }
    if (temp_r0 >= 4) {
        goto block_20;
    }
    goto block_14;
block_10:
    goto block_20;
block_11:
    if (!(fn_8015F068(temp_r29) < lbl_8038850C)) {
        goto block_20;
    }
        goto block_36;
block_13:
    fn_8015F068(temp_r29);
    goto block_20;
block_14:
    if (!((lbl_80388508 + fn_8015F068(temp_r29)) > lbl_80388508)) {
        goto block_20;
    }
    goto block_20;
block_16:
    temp_f31 = (lbl_8038851C * fn_8015F068(temp_r29)) + lbl_80388518;
    temp_f31_2 = (lbl_80388520 * fn_8015EFD0((4 * temp_r29) + 0x700)) + temp_f31;
    temp_f31_3 = -((lbl_80388514 * fn_8015F068((temp_r29 * 7) + 0x1600)) - temp_f31_2);
    var_f1 = (lbl_80388514 * fn_8015F068((temp_r29 * 0xD) + 0xA500)) + temp_f31_3;
    if (!(var_f1 > lbl_80388508)) {
        goto block_18;
    }
    var_f1 = lbl_80388508;
block_18:
    if (!(var_f1 < lbl_8038850C)) {
        goto block_20;
    }
block_20:
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) ((s32)0);
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0xCC) != lbl_8038850C) {
        goto block_36;
    }
    temp_r0_2 = M2C_FIELD(arg0, s16 *, 0xEA);
    if (temp_r0_2 >= 3) {
        goto block_24;
    }
    if (temp_r0_2 == 0) {
        goto block_25;
    }
    goto block_26;
block_24:
    if (temp_r0_2 >= 5) {
        goto block_26;
    }
block_25:
    temp_r4 = (u8 *)&lbl_802C0370 + 0x290;
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x5C);
    M2C_FIELD(&lbl_802C0370, f32 *, 0x290) = (f32) (M2C_FIELD(arg0, f32 *, 0x50) * temp_f2);
    M2C_FIELD(temp_r4, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 0x54) * temp_f2);
    M2C_FIELD(temp_r4, f32 *, 0xC) = (f32) lbl_80388508;
    M2C_FIELD(temp_r4, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 0x58) * temp_f2);
    M2C_FIELD(lbl_80385EEC, u32 *, 0x38) = arg0;
    M2C_FIELD(lbl_80385EEC, s16 *, 0x40) = (s16) M2C_FIELD(arg0, s32 *, 0);
block_26:
    temp_r0_3 = M2C_FIELD(arg0, s16 *, 0xEA);
    if (temp_r0_3 == 2) {
        goto block_32;
    }
    if (temp_r0_3 >= 2) {
        goto block_30;
    }
    if (temp_r0_3 >= 1) {
        goto block_31;
    }
    goto block_32;
block_30:
    if (temp_r0_3 >= 4) {
        goto block_32;
    }
block_31:
    temp_r6 = (u8 *)&lbl_802C0370 + 0x260;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x5C);
    temp_r5 = (u8 *)&lbl_802C0370 + 0x278;
    M2C_FIELD(&lbl_802C0370, f32 *, 0x260) = (f32) (M2C_FIELD(arg0, f32 *, 0x38) * temp_f1);
    M2C_FIELD(temp_r6, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) * temp_f1);
    M2C_FIELD(temp_r6, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) * temp_f1);
    M2C_FIELD(temp_r6, f32 *, 0xC) = (f32) (M2C_FIELD(arg0, f32 *, 0x44) * temp_f1);
    M2C_FIELD(temp_r6, f32 *, 0x10) = (f32) (M2C_FIELD(arg0, f32 *, 0x48) * temp_f1);
    M2C_FIELD(temp_r6, f32 *, 0x14) = (f32) (M2C_FIELD(arg0, f32 *, 0x4C) * temp_f1);
    M2C_FIELD(&lbl_802C0370, f32 *, 0x278) = (f32) -M2C_FIELD(arg0, f32 *, 0x78);
    M2C_FIELD(temp_r5, f32 *, 4) = (f32) -M2C_FIELD(arg0, f32 *, 0x7C);
    M2C_FIELD(temp_r5, f32 *, 8) = (f32) -M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(&lbl_80385EE4, s16 *, 0) = (s16) M2C_FIELD(arg0, s16 *, 0x11C);
    M2C_FIELD(&lbl_80385EE4, s16 *, 2) = (s16) M2C_FIELD(arg0, s16 *, 0x11E);
    M2C_FIELD(&lbl_80385EE4, s16 *, 4) = (s16) M2C_FIELD(arg0, s16 *, 0x120);
    M2C_FIELD(lbl_80385EEC, u32 *, 0x38) = arg0;
    M2C_FIELD(lbl_80385EEC, s16 *, 0x40) = (s16) M2C_FIELD(arg0, s32 *, 0);
block_32:
    temp_r0_4 = M2C_FIELD(arg0, s16 *, 0xEA);
    if (temp_r0_4 >= 8) {
        goto block_36;
    }
    if (temp_r0_4 >= 6) {
        goto block_35;
    }
    goto block_36;
block_35:
    temp_r6_2 = (u8 *)&lbl_802C0370 + 0x2A0;
    temp_r5_2 = (u8 *)&lbl_802C0370 + 0x2B8;
    temp_r4_2 = (u8 *)&lbl_802C0370 + 0x2C4;
    M2C_FIELD(&lbl_802C0370, f32 *, 0x2A0) = (f32) M2C_FIELD(arg0, f32 *, 0x44);
    M2C_FIELD(temp_r6_2, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x48);
    M2C_FIELD(temp_r6_2, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x4C);
    M2C_FIELD(temp_r6_2, f32 *, 0xC) = (f32) M2C_FIELD(arg0, f32 *, 0x38);
    M2C_FIELD(temp_r6_2, f32 *, 0x10) = (f32) M2C_FIELD(arg0, f32 *, 0x3C);
    M2C_FIELD(temp_r6_2, f32 *, 0x14) = (f32) M2C_FIELD(arg0, f32 *, 0x40);
    M2C_FIELD(&lbl_802C0370, f32 *, 0x2B8) = (f32) -M2C_FIELD(arg0, f32 *, 0x78);
    M2C_FIELD(temp_r5_2, f32 *, 4) = (f32) -M2C_FIELD(arg0, f32 *, 0x7C);
    M2C_FIELD(temp_r5_2, f32 *, 8) = (f32) -M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(&lbl_802C0370, f32 *, 0x2C4) = (f32) M2C_FIELD(arg0, f32 *, 0xD4);
    M2C_FIELD(temp_r4_2, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0xD8);
    M2C_FIELD(temp_r4_2, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0xDC);
    M2C_FIELD(temp_r4_2, f32 *, 0xC) = (f32) M2C_FIELD(arg0, f32 *, 0xE0);
    M2C_FIELD(lbl_80385EEC, u32 *, 0x3C) = arg0;
    M2C_FIELD(lbl_80385EEC, s16 *, 0x42) = (s16) M2C_FIELD(arg0, s32 *, 0);
block_36:
    var_r3 = M2C_FIELD(arg0, M2C_UNK **, 0xC0);
    if (var_r3 == NULL) {
        goto block_39;
    }
    var_r3 = (int *) (*var_r3);
    if ((void *) (var_r3 + 0x10000) != (void *)-1U) {
        goto block_39;
    }
    var_r3 = (int *) (fn_8003CFD0((u32) &lbl_802B2900, arg0));
block_39:
    return (u32) var_r3;
}
