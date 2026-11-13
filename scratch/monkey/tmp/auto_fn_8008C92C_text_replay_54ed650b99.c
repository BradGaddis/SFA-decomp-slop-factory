#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802C0370;
extern const f32 lbl_80388508;
extern const f32 lbl_8038850C;

    extern M2C_UNK __m2c_bw1;
u32 fn_8008C92C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 __m2c_bw1;
    u8 sp_frame[320] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp8 (*(s32 *)(sp_frame - 0x18))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))
#define arg_sp94 (*(f32 *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_sp9C (*(f32 *)(sp_frame + 0x7C))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spAC (*(f32 *)(sp_frame + 0x8C))
#define arg_spB0 (*(f32 *)(sp_frame + 0x90))
#define arg_spB4 (*(f32 *)(sp_frame + 0x94))
#define arg_spB8 (*(f32 *)(sp_frame + 0x98))
#define arg_spBC (*(f32 *)(sp_frame + 0x9C))
#define arg_spC0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spC8 (*(f32 *)(sp_frame + 0xA8))
#define arg_spCC (*(f32 *)(sp_frame + 0xAC))
#define arg_spE8 (*(f32 *)(sp_frame + 0xC8))
#define arg_spEC (*(f32 *)(sp_frame + 0xCC))
#define arg_spF0 (*(f32 *)(sp_frame + 0xD0))
#define arg_spF4 (*(f32 *)(sp_frame + 0xD4))
#define arg_spF8 (*(f32 *)(sp_frame + 0xD8))
#define arg_spFC (*(f32 *)(sp_frame + 0xDC))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f28_3;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f6_4;
    f32 temp_f6_5;
    f32 temp_f6_6;
    f32 temp_f6_7;
    f32 temp_f6_8;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r8;
    u8 *temp_r8_2;
    f32 phi_f30;
    f32 phi_f6;
    f32 phi_f7;
    f32 phi_f6_2;
    f32 phi_f7_2;
    f32 phi_f6_3;
    f32 phi_f8;
    f32 phi_f6_4;
    f32 phi_f7_3;
    f32 phi_f0;
    f32 phi_f10;
    f32 phi_f1;
    f32 phi_f9;
    f32 phi_f2;
    f32 phi_f0_2;
    f32 phi_f3;
    f32 phi_f1_2;
    f32 phi_f4;
    f32 phi_f0_3;
    f32 phi_f5;
    f32 phi_f2_2;
    f32 phi_f8_2;
    f32 phi_f6_5;
    f32 phi_f7_4;
    f32 phi_f3_2;
    f32 phi_f0_4;
    f32 phi_f6_6;
    f32 phi_f1_3;
    f32 phi_f4_2;
    f32 phi_f0_5;
    f32 phi_f27;
    f32 phi_f28;
    f32 phi_f31;
    f32 phi_f0_6;
    f32 phi_f6_7;
    f32 phi_f1_4;
    f32 phi_f0_7;
    f32 phi_f2_3;
    f32 phi_f1_5;
    f32 phi_f3_3;
    f32 phi_f0_8;
    f32 phi_f4_3;
    f32 phi_f1_6;
    f32 phi_f5_2;
    f32 phi_f0_9;
    f32 phi_f3_4;
    f32 phi_f0_10;
    f32 phi_f6_8;
    f32 phi_f1_7;
    f32 phi_f4_4;
    f32 phi_f0_11;
    u32 phi_r3;

    arg_sp20 = lbl_8038850C;
    arg_sp24 = lbl_8038850C;
    arg_sp2C = lbl_80388508;
    phi_r3 = arg0;
    if ((s32) arg6 == 0) {
        goto block_6;
    }
    if ((s32) arg6 >= 0) {
        goto block_4;
    }
    if ((s32) arg6 >= -1) {
        goto block_66;
    }
    goto block_153;
block_4:
    if ((s32) arg6 >= 2) {
        goto block_153;
    }
    goto block_63;
block_6:
    arg_sp8 = 0;
    temp_r3 = fn_8008B92C(arg0, (u32) &arg_spA0, (u32) &arg_sp30, (u32) &arg_sp60, (u32) &arg_sp20, (u32) &arg_sp10, arg4, arg5, lbl_8038850C, farg1, farg2, farg3, farg4, farg5, farg6, ((s32)0));
    temp_r8 = (u8 *)&lbl_802C0370 + 0x260;
    temp_r4 = (u8 *)&lbl_802C0370 + 0x290;
    temp_r5 = (u8 *)&lbl_802C0370 + 0x278;
    temp_f7 = lbl_80388508 - arg_sp20;
    temp_f0 = arg_spA0 * arg_sp20;
    temp_f1 = arg_spA4 * arg_sp20;
    temp_f2 = arg_spA8 * arg_sp20;
    temp_f3 = arg_spAC * arg_sp20;
    temp_f4 = arg_spB0 * arg_sp20;
    temp_f5 = arg_spB4 * arg_sp20;
    temp_f29 = M2C_FIELD(temp_r5, f32 *, 4);
    temp_f13 = M2C_FIELD(temp_r5, f32 *, 8);
    arg_spE8 = M2C_FIELD(&lbl_802C0370, f32 *, 0x260);
    arg_spEC = M2C_FIELD(&lbl_802C0370, f32 *, 0x264);
    arg_spF0 = M2C_FIELD(&lbl_802C0370, f32 *, 0x268);
    arg_spF4 = M2C_FIELD(temp_r8, f32 *, 0xC);
    arg_spF8 = M2C_FIELD(temp_r8, f32 *, 0x10);
    arg_spFC = M2C_FIELD(temp_r8, f32 *, 0x14);
    arg_sp54 = M2C_FIELD(&lbl_802C0370, f32 *, 0x278);
    arg_sp58 = temp_f29;
    arg_sp5C = temp_f13;
    arg_sp90 = M2C_FIELD(&lbl_802C0370, f32 *, 0x290);
    arg_sp94 = M2C_FIELD(temp_r4, f32 *, 4);
    arg_sp98 = M2C_FIELD(temp_r4, f32 *, 8);
    arg_sp9C = M2C_FIELD(temp_r4, f32 *, 0xC);
    phi_f0_6 = temp_f0;
    phi_f1_4 = temp_f1;
    phi_f2_3 = temp_f2;
    phi_f3_3 = temp_f3;
    phi_f4_3 = temp_f4;
    phi_f5_2 = temp_f5;
    phi_r3 = temp_r3;
    if (!(temp_f7 > lbl_8038850C)) {
        goto block_12;
    }
    temp_f31 = (arg_sp34 * arg_sp20) + (temp_f29 * temp_f7);
    temp_f28 = (arg_sp30 * arg_sp20) + (M2C_FIELD(&lbl_802C0370, f32 *, 0x278) * temp_f7);
    temp_f27 = (arg_sp38 * arg_sp20) + (temp_f13 * temp_f7);
    ((s32)0);
    phi_f27 = temp_f27;
    phi_f28 = temp_f28;
    phi_f31 = temp_f31;
    phi_f0_6 = (arg_spE8 * temp_f7) + temp_f0;
    phi_f1_4 = (arg_spEC * temp_f7) + temp_f1;
    phi_f2_3 = (arg_spF0 * temp_f7) + temp_f2;
    phi_f3_3 = (arg_spF4 * temp_f7) + temp_f3;
    phi_f4_3 = (arg_spF8 * temp_f7) + temp_f4;
    phi_f5_2 = (arg_spFC * temp_f7) + temp_f5;
    if (((temp_f27 * temp_f27) + ((temp_f28 * temp_f28) + (temp_f31 * temp_f31))) != lbl_8038850C) {
        goto block_9;
    }
    temp_f6 = arg_sp20 + temp_f7;
    phi_f27 = arg_sp38 * temp_f6;
    phi_f28 = arg_sp30 * temp_f6;
    phi_f31 = arg_sp34 * temp_f6;
block_9:
    temp_f6_2 = (phi_f27 * phi_f27) + ((phi_f28 * phi_f28) + (phi_f31 * phi_f31));
    ((s32)0);
    if (temp_f6_2 != lbl_8038850C) {
        goto block_11;
    }
    M2C_FIELD(arg2, f32 *, 0) = (f32) lbl_8038850C;
    M2C_FIELD(arg2, f32 *, 4) = (f32) lbl_80388508;
    M2C_FIELD(arg2, f32 *, 8) = (f32) lbl_8038850C;
    goto block_15;
block_11:
    temp_f6_3 = (f32) __frsqrte(temp_f6_2);
    M2C_FIELD(arg2, f32 *, 0) = (f32) (phi_f28 * temp_f6_3);
    M2C_FIELD(arg2, f32 *, 4) = (f32) (phi_f31 * temp_f6_3);
    M2C_FIELD(arg2, f32 *, 8) = (f32) (phi_f27 * temp_f6_3);
    goto block_15;
block_12:
    temp_f6_4 = (arg_sp38 * arg_sp38) + ((arg_sp30 * arg_sp30) + (arg_sp34 * arg_sp34));
    ((s32)0);
    if (temp_f6_4 != lbl_8038850C) {
        goto block_14;
    }
    M2C_FIELD(arg2, f32 *, 0) = (f32) lbl_8038850C;
    M2C_FIELD(arg2, f32 *, 4) = (f32) lbl_80388508;
    M2C_FIELD(arg2, f32 *, 8) = (f32) lbl_8038850C;
    goto block_15;
block_14:
    temp_f7_2 = (f32) __frsqrte(temp_f6_4);
    M2C_FIELD(arg2, f32 *, 0) = (f32) (arg_sp30 * temp_f7_2);
    M2C_FIELD(arg2, f32 *, 4) = (f32) (arg_sp34 * temp_f7_2);
    M2C_FIELD(arg2, f32 *, 8) = (f32) (arg_sp38 * temp_f7_2);
block_15:
    phi_f6_7 = lbl_8038850C;
    if (!(phi_f0_6 < lbl_8038850C)) {
        goto block_17;
    }
    goto block_20;
block_17:
    phi_f6_7 = lbl_80388508;
    if (!(phi_f0_6 > lbl_80388508)) {
        goto block_19;
    }
    goto block_20;
block_19:
    phi_f6_7 = phi_f0_6;
block_20:
    M2C_FIELD(arg1, f32 *, 0) = phi_f6_7;
    phi_f0_7 = lbl_8038850C;
    if (!(phi_f1_4 < lbl_8038850C)) {
        goto block_22;
    }
    goto block_25;
block_22:
    phi_f0_7 = lbl_80388508;
    if (!(phi_f1_4 > lbl_80388508)) {
        goto block_24;
    }
    goto block_25;
block_24:
    phi_f0_7 = phi_f1_4;
block_25:
    M2C_FIELD(arg1, f32 *, 4) = phi_f0_7;
    phi_f1_5 = lbl_8038850C;
    if (!(phi_f2_3 < lbl_8038850C)) {
        goto block_27;
    }
    goto block_30;
block_27:
    phi_f1_5 = lbl_80388508;
    if (!(phi_f2_3 > lbl_80388508)) {
        goto block_29;
    }
    goto block_30;
block_29:
    phi_f1_5 = phi_f2_3;
block_30:
    M2C_FIELD(arg1, f32 *, 8) = phi_f1_5;
    phi_f0_8 = lbl_8038850C;
    if (!(phi_f3_3 < lbl_8038850C)) {
        goto block_32;
    }
    goto block_35;
block_32:
    phi_f0_8 = lbl_80388508;
    if (!(phi_f3_3 > lbl_80388508)) {
        goto block_34;
    }
    goto block_35;
block_34:
    phi_f0_8 = phi_f3_3;
block_35:
    M2C_FIELD(arg1, f32 *, 0xC) = phi_f0_8;
    phi_f1_6 = lbl_8038850C;
    if (!(phi_f4_3 < lbl_8038850C)) {
        goto block_37;
    }
    goto block_40;
block_37:
    phi_f1_6 = lbl_80388508;
    if (!(phi_f4_3 > lbl_80388508)) {
        goto block_39;
    }
    goto block_40;
block_39:
    phi_f1_6 = phi_f4_3;
block_40:
    M2C_FIELD(arg1, f32 *, 0x10) = phi_f1_6;
    phi_f0_9 = lbl_8038850C;
    if (!(phi_f5_2 < lbl_8038850C)) {
        goto block_42;
    }
    goto block_45;
block_42:
    phi_f0_9 = lbl_80388508;
    if (!(phi_f5_2 > lbl_80388508)) {
        goto block_44;
    }
    goto block_45;
block_44:
    phi_f0_9 = phi_f5_2;
block_45:
    M2C_FIELD(arg1, f32 *, 0x14) = phi_f0_9;
    temp_f5_2 = lbl_80388508 - arg_sp10;
    temp_f3_2 = arg_sp60 * arg_sp10;
    temp_f6_5 = arg_sp64 * arg_sp10;
    temp_f4_2 = arg_sp68 * arg_sp10;
    phi_f3_4 = temp_f3_2;
    phi_f6_8 = temp_f6_5;
    phi_f4_4 = temp_f4_2;
    if (!(temp_f5_2 > lbl_8038850C)) {
        goto block_47;
    }
    phi_f3_4 = (arg_sp90 * temp_f5_2) + temp_f3_2;
    phi_f6_8 = (arg_sp94 * temp_f5_2) + temp_f6_5;
    phi_f4_4 = (arg_sp98 * temp_f5_2) + temp_f4_2;
block_47:
    phi_f0_10 = lbl_8038850C;
    if (!(phi_f3_4 < lbl_8038850C)) {
        goto block_49;
    }
    goto block_52;
block_49:
    phi_f0_10 = lbl_80388508;
    if (!(phi_f3_4 > lbl_80388508)) {
        goto block_51;
    }
    goto block_52;
block_51:
    phi_f0_10 = phi_f3_4;
block_52:
    M2C_FIELD(arg3, f32 *, 0) = phi_f0_10;
    phi_f1_7 = lbl_8038850C;
    if (!(phi_f6_8 < lbl_8038850C)) {
        goto block_54;
    }
    goto block_57;
block_54:
    phi_f1_7 = lbl_80388508;
    if (!(phi_f6_8 > lbl_80388508)) {
        goto block_56;
    }
    goto block_57;
block_56:
    phi_f1_7 = phi_f6_8;
block_57:
    M2C_FIELD(arg3, f32 *, 4) = phi_f1_7;
    phi_f0_11 = lbl_8038850C;
    if (!(phi_f4_4 < lbl_8038850C)) {
        goto block_59;
    }
    goto block_62;
block_59:
    phi_f0_11 = lbl_80388508;
    if (!(phi_f4_4 > lbl_80388508)) {
        goto block_61;
    }
    goto block_62;
block_61:
    phi_f0_11 = phi_f4_4;
block_62:
    M2C_FIELD(arg3, f32 *, 8) = phi_f0_11;
    goto block_153;
block_63:
    arg_sp8 = 1;
    temp_r3_2 = fn_8008B92C(arg0, (u32) &arg_spB8, (u32) &arg_sp3C, (u32) &arg_sp70, (u32) &arg_sp24, (u32) &arg_sp14, arg4, arg5, lbl_8038850C, farg1, farg2, farg3, farg4, farg5, farg6, ((s32)0));
    M2C_FIELD(arg1, f32 *, 0) = (f32) (arg_spB8 * arg_sp24);
    M2C_FIELD(arg1, f32 *, 4) = (f32) (arg_spBC * arg_sp24);
    M2C_FIELD(arg1, f32 *, 8) = (f32) (arg_spC0 * arg_sp24);
    M2C_FIELD(arg1, f32 *, 0xC) = (f32) (arg_spC4 * arg_sp24);
    M2C_FIELD(arg1, f32 *, 0x10) = (f32) (arg_spC8 * arg_sp24);
    M2C_FIELD(arg1, f32 *, 0x14) = (f32) (arg_spCC * arg_sp24);
    M2C_FIELD(arg3, f32 *, 0) = (f32) (arg_sp70 * arg_sp14);
    M2C_FIELD(arg3, f32 *, 4) = (f32) (arg_sp74 * arg_sp14);
    M2C_FIELD(arg3, f32 *, 8) = (f32) (arg_sp78 * arg_sp14);
    temp_f0_2 = (arg_sp44 * arg_sp44) + ((arg_sp3C * arg_sp3C) + (arg_sp40 * arg_sp40));
    ((s32)0);
    phi_r3 = temp_r3_2;
    if (temp_f0_2 != lbl_8038850C) {
        goto block_65;
    }
    M2C_FIELD(arg2, f32 *, 0) = (f32) lbl_8038850C;
    M2C_FIELD(arg2, f32 *, 4) = (f32) lbl_80388508;
    M2C_FIELD(arg2, f32 *, 8) = (f32) lbl_8038850C;
    goto block_153;
block_65:
    temp_f1_2 = (f32) __frsqrte(temp_f0_2);
    M2C_FIELD(arg2, f32 *, 0) = (f32) (arg_sp3C * temp_f1_2);
    M2C_FIELD(arg2, f32 *, 4) = (f32) (arg_sp40 * temp_f1_2);
    M2C_FIELD(arg2, f32 *, 8) = (f32) (arg_sp44 * temp_f1_2);
    goto block_153;
block_66:
    arg_sp8 = 0;
    __m2c_bw1 = (fn_8008B92C(arg0, (u32) &arg_spA0, (u32) &arg_sp30, (u32) &arg_sp60, (u32) &arg_sp20, (u32) &arg_sp10, arg4, arg5, lbl_8038850C, farg1, farg2, farg3, farg4, farg5, farg6, ((s32)0)));
    temp_f1_3 = (*( f32 *)(void *)&__m2c_bw1);
    arg_sp8 = 1;
    temp_r3_3 = fn_8008B92C(arg0, (u32) &arg_spB8, (u32) &arg_sp3C, (u32) &arg_sp70, (u32) &arg_sp24, (u32) &arg_sp14, arg4, arg5, temp_f1_3, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r8_2 = (u8 *)&lbl_802C0370 + 0x260;
    temp_r4_2 = (u8 *)&lbl_802C0370 + 0x290;
    temp_r5_2 = (u8 *)&lbl_802C0370 + 0x278;
    temp_f0_3 = arg_spA0 + arg_spB8;
    temp_f1_4 = arg_spA4 + arg_spBC;
    temp_f2_2 = arg_spA8 + arg_spC0;
    temp_f3_3 = arg_spAC + arg_spC4;
    temp_f4_3 = arg_spB0 + arg_spC8;
    arg_sp14 = lbl_8038850C;
    temp_f5_3 = arg_spB4 + arg_spCC;
    arg_sp70 = lbl_8038850C;
    arg_sp74 = lbl_8038850C;
    arg_sp78 = lbl_8038850C;
    arg_spE8 = M2C_FIELD(&lbl_802C0370, f32 *, 0x260);
    arg_spEC = M2C_FIELD(&lbl_802C0370, f32 *, 0x264);
    arg_spF0 = M2C_FIELD(&lbl_802C0370, f32 *, 0x268);
    arg_spF4 = M2C_FIELD(temp_r8_2, f32 *, 0xC);
    arg_spF8 = M2C_FIELD(temp_r8_2, f32 *, 0x10);
    arg_spFC = M2C_FIELD(temp_r8_2, f32 *, 0x14);
    arg_sp54 = M2C_FIELD(&lbl_802C0370, f32 *, 0x278);
    arg_sp58 = M2C_FIELD(temp_r5_2, f32 *, 4);
    arg_sp5C = M2C_FIELD(temp_r5_2, f32 *, 8);
    arg_sp90 = M2C_FIELD(&lbl_802C0370, f32 *, 0x290);
    arg_sp94 = M2C_FIELD(temp_r4_2, f32 *, 4);
    arg_sp98 = M2C_FIELD(temp_r4_2, f32 *, 8);
    arg_sp9C = M2C_FIELD(temp_r4_2, f32 *, 0xC);
    phi_f30 = lbl_8038850C;
    phi_f0 = temp_f0_3;
    phi_f1 = temp_f1_4;
    phi_f2 = temp_f2_2;
    phi_f3 = temp_f3_3;
    phi_f4 = temp_f4_3;
    phi_f5 = temp_f5_3;
    phi_r3 = temp_r3_3;
    if (!(temp_f0_3 < lbl_8038850C)) {
        goto block_68;
    }
    goto block_71;
block_68:
    phi_f30 = lbl_80388508;
    if (!(temp_f0_3 > lbl_80388508)) {
        goto block_70;
    }
    goto block_71;
block_70:
    phi_f30 = temp_f0_3;
block_71:
    M2C_FIELD(arg1, f32 *, 0) = phi_f30;
    phi_f6 = lbl_8038850C;
    if (!(temp_f1_4 < lbl_8038850C)) {
        goto block_73;
    }
    goto block_76;
block_73:
    phi_f6 = lbl_80388508;
    if (!(temp_f1_4 > lbl_80388508)) {
        goto block_75;
    }
    goto block_76;
block_75:
    phi_f6 = temp_f1_4;
block_76:
    M2C_FIELD(arg1, f32 *, 4) = phi_f6;
    phi_f7 = lbl_8038850C;
    if (!(temp_f2_2 < lbl_8038850C)) {
        goto block_78;
    }
    goto block_81;
block_78:
    phi_f7 = lbl_80388508;
    if (!(temp_f2_2 > lbl_80388508)) {
        goto block_80;
    }
    goto block_81;
block_80:
    phi_f7 = temp_f2_2;
block_81:
    M2C_FIELD(arg1, f32 *, 8) = phi_f7;
    phi_f6_2 = lbl_8038850C;
    if (!(temp_f3_3 < lbl_8038850C)) {
        goto block_83;
    }
    goto block_86;
block_83:
    phi_f6_2 = lbl_80388508;
    if (!(temp_f3_3 > lbl_80388508)) {
        goto block_85;
    }
    goto block_86;
block_85:
    phi_f6_2 = temp_f3_3;
block_86:
    M2C_FIELD(arg1, f32 *, 0xC) = phi_f6_2;
    phi_f7_2 = lbl_8038850C;
    if (!(temp_f4_3 < lbl_8038850C)) {
        goto block_88;
    }
    goto block_91;
block_88:
    phi_f7_2 = lbl_80388508;
    if (!(temp_f4_3 > lbl_80388508)) {
        goto block_90;
    }
    goto block_91;
block_90:
    phi_f7_2 = temp_f4_3;
block_91:
    M2C_FIELD(arg1, f32 *, 0x10) = phi_f7_2;
    phi_f6_3 = lbl_8038850C;
    if (!(temp_f5_3 < lbl_8038850C)) {
        goto block_93;
    }
    goto block_96;
block_93:
    phi_f6_3 = lbl_80388508;
    if (!(temp_f5_3 > lbl_80388508)) {
        goto block_95;
    }
    goto block_96;
block_95:
    phi_f6_3 = temp_f5_3;
block_96:
    M2C_FIELD(arg1, f32 *, 0x14) = phi_f6_3;
    temp_f7_3 = (arg_sp34 * arg_sp20) + (arg_sp40 * arg_sp24);
    temp_f6_6 = (arg_sp30 * arg_sp20) + (arg_sp3C * arg_sp24);
    temp_f8 = (arg_sp38 * arg_sp20) + (arg_sp44 * arg_sp24);
    ((s32)0);
    phi_f8 = temp_f8;
    phi_f6_4 = temp_f6_6;
    phi_f7_3 = temp_f7_3;
    phi_f8_2 = temp_f8;
    phi_f6_5 = temp_f6_6;
    phi_f7_4 = temp_f7_3;
    if (((temp_f8 * temp_f8) + ((temp_f6_6 * temp_f6_6) + (temp_f7_3 * temp_f7_3))) != lbl_8038850C) {
        goto block_98;
    }
    temp_f8_2 = arg_sp20 + arg_sp24;
    temp_f6_7 = arg_sp30 * temp_f8_2;
    temp_f7_4 = arg_sp34 * temp_f8_2;
    temp_f8_3 = arg_sp38 * temp_f8_2;
    phi_f8 = temp_f8_3;
    phi_f6_4 = temp_f6_7;
    phi_f7_3 = temp_f7_4;
    phi_f8_2 = temp_f8_3;
    phi_f6_5 = temp_f6_7;
    phi_f7_4 = temp_f7_4;
block_98:
    temp_f24 = lbl_80388508 - (arg_sp20 + arg_sp24);
    if (!(temp_f24 > lbl_8038850C)) {
        goto block_102;
    }
    temp_f28_2 = lbl_80388508 - temp_f24;
    temp_f26 = (phi_f7_3 * temp_f28_2) + (arg_sp58 * temp_f24);
    temp_f27_2 = (phi_f6_4 * temp_f28_2) + (arg_sp54 * temp_f24);
    temp_f25 = (phi_f8 * temp_f28_2) + (arg_sp5C * temp_f24);
    ((s32)0);
    phi_f0 = (arg_spE8 * temp_f24) + temp_f0_3;
    phi_f1 = (arg_spEC * temp_f24) + temp_f1_4;
    phi_f2 = (arg_spF0 * temp_f24) + temp_f2_2;
    phi_f3 = (arg_spF4 * temp_f24) + temp_f3_3;
    phi_f4 = (arg_spF8 * temp_f24) + temp_f4_3;
    phi_f5 = (arg_spFC * temp_f24) + temp_f5_3;
    if (((temp_f25 * temp_f25) + ((temp_f27_2 * temp_f27_2) + (temp_f26 * temp_f26))) != lbl_8038850C) {
        goto block_101;
    }
    temp_f28_3 = temp_f28_2 + temp_f24;
    phi_f8_2 = phi_f8 * temp_f28_3;
    phi_f6_5 = phi_f6_4 * temp_f28_3;
    phi_f7_4 = phi_f7_3 * temp_f28_3;
    goto block_102;
block_101:
    phi_f8_2 = temp_f25;
    phi_f6_5 = temp_f27_2;
    phi_f7_4 = temp_f26;
block_102:
    phi_f10 = lbl_8038850C;
    if (!(phi_f0 < lbl_8038850C)) {
        goto block_104;
    }
    goto block_107;
block_104:
    phi_f10 = lbl_80388508;
    if (!(phi_f0 > lbl_80388508)) {
        goto block_106;
    }
    goto block_107;
block_106:
    phi_f10 = phi_f0;
block_107:
    M2C_FIELD(arg1, f32 *, 0) = phi_f10;
    phi_f9 = lbl_8038850C;
    if (!(phi_f1 < lbl_8038850C)) {
        goto block_109;
    }
    goto block_112;
block_109:
    phi_f9 = lbl_80388508;
    if (!(phi_f1 > lbl_80388508)) {
        goto block_111;
    }
    goto block_112;
block_111:
    phi_f9 = phi_f1;
block_112:
    M2C_FIELD(arg1, f32 *, 4) = phi_f9;
    phi_f0_2 = lbl_8038850C;
    if (!(phi_f2 < lbl_8038850C)) {
        goto block_114;
    }
    goto block_117;
block_114:
    phi_f0_2 = lbl_80388508;
    if (!(phi_f2 > lbl_80388508)) {
        goto block_116;
    }
    goto block_117;
block_116:
    phi_f0_2 = phi_f2;
block_117:
    M2C_FIELD(arg1, f32 *, 8) = phi_f0_2;
    phi_f1_2 = lbl_8038850C;
    if (!(phi_f3 < lbl_8038850C)) {
        goto block_119;
    }
    goto block_122;
block_119:
    phi_f1_2 = lbl_80388508;
    if (!(phi_f3 > lbl_80388508)) {
        goto block_121;
    }
    goto block_122;
block_121:
    phi_f1_2 = phi_f3;
block_122:
    M2C_FIELD(arg1, f32 *, 0xC) = phi_f1_2;
    phi_f0_3 = lbl_8038850C;
    if (!(phi_f4 < lbl_8038850C)) {
        goto block_124;
    }
    goto block_127;
block_124:
    phi_f0_3 = lbl_80388508;
    if (!(phi_f4 > lbl_80388508)) {
        goto block_126;
    }
    goto block_127;
block_126:
    phi_f0_3 = phi_f4;
block_127:
    M2C_FIELD(arg1, f32 *, 0x10) = phi_f0_3;
    phi_f2_2 = lbl_8038850C;
    if (!(phi_f5 < lbl_8038850C)) {
        goto block_129;
    }
    goto block_132;
block_129:
    phi_f2_2 = lbl_80388508;
    if (!(phi_f5 > lbl_80388508)) {
        goto block_131;
    }
    goto block_132;
block_131:
    phi_f2_2 = phi_f5;
block_132:
    M2C_FIELD(arg1, f32 *, 0x14) = phi_f2_2;
    temp_f0_4 = (phi_f8_2 * phi_f8_2) + ((phi_f6_5 * phi_f6_5) + (phi_f7_4 * phi_f7_4));
    ((s32)0);
    if (temp_f0_4 != lbl_8038850C) {
        goto block_134;
    }
    M2C_FIELD(arg2, f32 *, 0) = (f32) lbl_8038850C;
    M2C_FIELD(arg2, f32 *, 4) = (f32) lbl_80388508;
    M2C_FIELD(arg2, f32 *, 8) = (f32) lbl_8038850C;
    goto block_135;
block_134:
    temp_f0_5 = (f32) __frsqrte(temp_f0_4);
    M2C_FIELD(arg2, f32 *, 0) = (f32) (phi_f6_5 * temp_f0_5);
    M2C_FIELD(arg2, f32 *, 4) = (f32) (phi_f7_4 * temp_f0_5);
    M2C_FIELD(arg2, f32 *, 8) = (f32) (phi_f8_2 * temp_f0_5);
block_135:
    temp_f5_4 = lbl_80388508 - arg_sp10;
    temp_f3_4 = arg_sp60 * arg_sp10;
    temp_f6_8 = arg_sp64 * arg_sp10;
    temp_f4_4 = arg_sp68 * arg_sp10;
    phi_f3_2 = temp_f3_4;
    phi_f6_6 = temp_f6_8;
    phi_f4_2 = temp_f4_4;
    if (!(temp_f5_4 > lbl_8038850C)) {
        goto block_137;
    }
    phi_f3_2 = (arg_sp90 * temp_f5_4) + temp_f3_4;
    phi_f6_6 = (arg_sp94 * temp_f5_4) + temp_f6_8;
    phi_f4_2 = (arg_sp98 * temp_f5_4) + temp_f4_4;
block_137:
    phi_f0_4 = lbl_8038850C;
    if (!(phi_f3_2 < lbl_8038850C)) {
        goto block_139;
    }
    goto block_142;
block_139:
    phi_f0_4 = lbl_80388508;
    if (!(phi_f3_2 > lbl_80388508)) {
        goto block_141;
    }
    goto block_142;
block_141:
    phi_f0_4 = phi_f3_2;
block_142:
    M2C_FIELD(arg3, f32 *, 0) = phi_f0_4;
    phi_f1_3 = lbl_8038850C;
    if (!(phi_f6_6 < lbl_8038850C)) {
        goto block_144;
    }
    goto block_147;
block_144:
    phi_f1_3 = lbl_80388508;
    if (!(phi_f6_6 > lbl_80388508)) {
        goto block_146;
    }
    goto block_147;
block_146:
    phi_f1_3 = phi_f6_6;
block_147:
    M2C_FIELD(arg3, f32 *, 4) = phi_f1_3;
    phi_f0_5 = lbl_8038850C;
    if (!(phi_f4_2 < lbl_8038850C)) {
        goto block_149;
    }
    goto block_152;
block_149:
    phi_f0_5 = lbl_80388508;
    if (!(phi_f4_2 > lbl_80388508)) {
        goto block_151;
    }
    goto block_152;
block_151:
    phi_f0_5 = phi_f4_2;
block_152:
    M2C_FIELD(arg3, f32 *, 8) = phi_f0_5;
block_153:
    M2C_FIELD(arg3, f32 *, 0xC) = (f32) lbl_80388508;
    return phi_r3;
}
