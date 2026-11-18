#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A5D4;
extern const f32 lbl_8038A5D8;
extern const f32 lbl_8038A5F4;
extern const f32 lbl_8038A5F8;
extern const f32 lbl_8038A5FC;
extern f32 lbl_8038A600;
extern const f32 lbl_8038A608;
extern const f32 lbl_8038A664;
extern f32 lbl_8038A674;
extern const f32 lbl_8038A678;
extern const f32 lbl_8038A67C;
extern const f32 lbl_8038A680;
extern const f32 lbl_8038A684;
extern const f32 lbl_8038A688;
extern f32 lbl_8038A68C;
extern const f32 lbl_8038A690;
extern const f32 lbl_8038A694;

extern f32 fn_80063274();
extern f32 fn_8015ECE4();
u32 fn_801196B0(u32 arg0) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    u8 sp_frame[176] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(u32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp70 (*(u8 *)(sp_frame + 0x50))
#define arg_sp74 (*(s32 *)(sp_frame + 0x54))
#define arg_sp78 (*(u16 *)(sp_frame + 0x58))
#define arg_sp7C (*(s16 *)(sp_frame + 0x5C))
#define arg_sp80 (*(s16 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))
#define arg_sp8C (*(f32 *)(sp_frame + 0x6C))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))
#define arg_sp94 (*(f32 *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spAC (*(u32 *)(sp_frame + 0x8C))
#define arg_spB0 (*(u32 *)(sp_frame + 0x90))
#define arg_spB4 (*(f32 *)(sp_frame + 0x94))
#define arg_spB8 (*(f32 *)(sp_frame + 0x98))
#define arg_spBC (*(f32 *)(sp_frame + 0x9C))
#define arg_spC0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spC8 (*(f32 *)(sp_frame + 0xA8))
#define arg_spCC (*(f32 *)(sp_frame + 0xAC))
#define arg_spD0 (*(u8 *)(sp_frame + 0xB0))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f31;
    f32 var_f3;
    s32 temp_cr0_eq;
    s32 temp_r3;
    u8 temp_r30;
    u32 *temp_r4;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    f32 *pv;
    u8 *temp_r3_2;
    u8 *temp_r4_2;

    temp_r4 = M2C_FIELD(arg0, u32 **, 0x10);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x220) != (u32) temp_r4) {
        goto block_2;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x224) == (u32) *temp_r4) {
        goto block_3;
    }
block_2:
    return fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_3:
    fn_8011591C(arg0 + 0x100, arg0 + 0x90);
    temp_r0 = M2C_FIELD(arg0, u8 *, 0xE1);
    if (temp_r0 == 0) {
        goto block_6;
    }
    if (temp_r0 == 5) {
        goto block_6;
    }
    goto block_7;
block_6:
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x10), f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x10), f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x10), f32 *, 0x88);
    goto block_8;
block_7:
    temp_f2 = M2C_FIELD(arg0, f32 *, 0xF0) * lbl_80385B08;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x100) * temp_f2;
  arg_sp40 = temp_f1;
   arg_sp44 = M2C_FIELD(arg0, f32 *, 0x104) * temp_f2;
    arg_sp48 = M2C_FIELD(arg0, f32 *, 0x108) * temp_f2;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + temp_f1);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp44);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp48);
block_8:
    if ((u8) M2C_FIELD(arg0, u8 *, 0xE0) == 3) {
        goto block_18;
    }
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0xE1);
    if (temp_r0_2 == 1) {
        goto block_11;
    }
    if (temp_r0_2 != 2) {
        goto block_17;
    }
block_11:
    if (!(M2C_FIELD(arg0, u8 *, 0x17C) & 1)) {
        goto block_17;
    }
    arg_sp40 = M2C_FIELD(arg0, f32 *, 0x80) - M2C_FIELD(arg0, f32 *, 0x170);
    arg_sp44 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(arg0, f32 *, 0x174);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp48 = temp_f1_2 - M2C_FIELD(arg0, f32 *, 0x178);
    __m2c_bw1 = (fn_8015ECE4(temp_f1_2));
    var_f31 = (*( f32 *)(void *)&__m2c_bw1);
    fn_8015E904(&arg_sp40, &arg_sp40);
    if (!(var_f31 < lbl_8038A608)) {
        goto block_14;
    }
    var_f31 = lbl_8038A608;
block_14:
    __m2c_bw2 = (fn_80063274(arg0 + 0x170, (u32) &arg_sp40, arg0 + 0x180, arg0, 0xFU, lbl_8038A5D4, var_f31));
    if (!((*( f32 *)(void *)&__m2c_bw2) > lbl_8038A5D8)) {
        goto block_16;
    }
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x194);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x198);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x19C);
    M2C_FIELD(arg0, u8 *, 0xE0) = 2U;
    M2C_FIELD(arg0, u8 *, 0xE1) = 4U;
block_16:
    M2C_FIELD(arg0, f32 *, 0x170) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x174) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x178) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
block_17:
    M2C_FIELD(arg0, u8 *, 0x17C) = (u8) (M2C_FIELD(arg0, u8 *, 0x17C) + 1);
block_18:
    if (!(M2C_FIELD(arg0, f32 *, 0x84) > lbl_8038A674)) {
        goto block_20;
    }
    M2C_FIELD(arg0, u8 *, 0xE0) = 3U;
block_20:
    if ((u8) M2C_FIELD(arg0, u8 *, 0xE0) != 0) {
        goto block_23;
    }
    if (fn_8002617C((s32) (s8) M2C_FIELD(arg0, u8 *, 0xEE)) == 0) {
        goto block_23;
    }
    M2C_FIELD(arg0, s16 *, 0xE2) = -1;
    M2C_FIELD(arg0, u8 *, 0xE0) = 1U;
block_23:
    temp_r0_3 = M2C_FIELD(arg0, u8 *, 0xE0);
    if ((s32) temp_r0_3 == 3) {
        goto block_77;
    }
    if ((s32) temp_r0_3 >= 3) {
        goto block_29;
    }
    if ((s32) temp_r0_3 == 1) {
        goto block_68;
    }
    if ((s32) temp_r0_3 >= 1) {
        goto block_71;
    }
    if ((s32) temp_r0_3 >= 0) {
        goto block_31;
    }
    goto block_87;
block_29:
    if ((s32) temp_r0_3 == 5) {
        goto block_78;
    }
    goto block_87;
block_31:
    temp_r0_4 = M2C_FIELD(arg0, u8 *, 0xE1);
    if ((s32) temp_r0_4 == 2) {
        goto block_54;
    }
    if ((s32) temp_r0_4 >= 2) {
        goto block_36;
    }
    if ((s32) temp_r0_4 == 0) {
        goto block_38;
    }
    if ((s32) temp_r0_4 >= 0) {
        goto block_45;
    }
    goto block_87;
block_36:
    if ((s32) temp_r0_4 == 5) {
        goto block_43;
    }
    goto block_87;
block_38:
    if ((s32) M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x10), s32 *, 0x34) == 0) {
        goto block_87;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0xED) != -1) {
        goto block_42;
    }
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) (M2C_FIELD(arg0, f32 *, 0xE8) + lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0xE8) > lbl_8038A678)) {
        goto block_87;
    }
    M2C_FIELD(arg0, u8 *, 0xE0) = 5U;
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_8038A5D8;
    goto block_87;
block_42:
    fn_800371D8(arg0, (u32) M2C_FIELD(arg0, u8 *, 0xEE));
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_8038A664;
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A5D8;
    M2C_FIELD(arg0, u8 *, 0xE1) = 5U;
    goto block_87;
block_43:
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) (M2C_FIELD(arg0, f32 *, 0xE8) - lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0xE8) > lbl_8038A5D8) {
        goto block_87;
    }
    M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_8038A5D8;
    M2C_FIELD(arg0, u8 *, 0xE1) = 1U;
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A67C;
    fn_800D335C((u32) &arg_sp18, 0U, 0U, 0x51U, arg0 + 0x80, 0U, 0U, 1U, lbl_8038A5D4);
    fn_800D12C0((s32) arg0, 0xE, arg0 + 0x40, 0, 1);
    fn_800911D4(0xB9U, arg0 + 0x80, 0U, arg0, lbl_8038A5D4, lbl_8038A5D8);
    goto block_87;
block_45:
    if (!(((M2C_FIELD(arg0, f32 *, 0x118) * M2C_FIELD(arg0, f32 *, 0x108)) + ((M2C_FIELD(arg0, f32 *, 0x110) * M2C_FIELD(arg0, f32 *, 0x100)) + (M2C_FIELD(arg0, f32 *, 0x114) * M2C_FIELD(arg0, f32 *, 0x104)))) < lbl_8038A5D8)) {
        goto block_47;
    }
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A680;
block_47:
    if (!(M2C_FIELD(arg0, f32 *, 0x84) >= lbl_8038A684)) {
        goto block_49;
    }
    M2C_FIELD(arg0, u8 *, 0xE1) = 2U;
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_8038A5D8;
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A5D8;
    M2C_FIELD(arg0, f32 *, 0xA4) = (f32) lbl_8038A664;
    M2C_FIELD(arg0, s32 *, 0x134) = 0x4000;
block_49:
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0xA4);
    if (!(temp_f1_3 < lbl_8038A664)) {
        goto block_51;
    }
    M2C_FIELD(arg0, f32 *, 0xA4) = (f32) (temp_f1_3 + lbl_8038A608);
block_51:
    temp_f0 = M2C_FIELD(arg0, f32 *, 0xA4);
    M2C_FIELD(arg0, f32 *, 0xA0) = temp_f0;
    M2C_FIELD(arg0, f32 *, 0x9C) = temp_f0;
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x134);
    if ((temp_r3 >= 0x4000) != 0) {
        goto block_53;
    }
    M2C_FIELD(arg0, s32 *, 0x134) = (s32) (temp_r3 + (s32) (lbl_8038A5F4 * ((lbl_8038A688 * lbl_80385B08) / lbl_8038A5FC)));
    goto block_87;
block_53:
    M2C_FIELD(arg0, s32 *, 0x134) = 0x4000;
    goto block_87;
block_54:
    fn_8001DA20((u32) (s8) M2C_FIELD(arg0, u8 *, 0xED), (u32) &arg_sp2C);
    arg_sp20 = arg_sp2C - M2C_FIELD(arg0, f32 *, 0x120);
    arg_sp24 = arg_sp30 - M2C_FIELD(arg0, f32 *, 0x124);
    arg_sp28 = arg_sp34 - M2C_FIELD(arg0, f32 *, 0x128);
    var_f3 = lbl_8038A68C;
    __m2c_bw3 = (fn_8015ECE4(arg_sp34, arg_sp30));
    temp_f0_2 = (f32) lbl_80385AF4 * (*( f32 *)(void *)&__m2c_bw3);
    if (!(temp_f0_2 < var_f3)) {
        goto block_56;
    }
    goto block_57;
block_56:
    var_f3 = temp_f0_2;
block_57:
    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0xF0);
    if (!(temp_f1_4 < var_f3)) {
        goto block_59;
    }
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) (temp_f1_4 + lbl_8038A5F8);
    goto block_60;
block_59:
    M2C_FIELD(arg0, f32 *, 0xF0) = var_f3;
block_60:
    arg_sp20 = arg_sp2C - M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp24 = arg_sp30 - M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp28 = arg_sp34 - M2C_FIELD(arg0, f32 *, 0x88);
    __m2c_bw4 = (fn_8015ECE4(arg_sp34, arg_sp30));
    var_f1 = (*( f32 *)(void *)&__m2c_bw4);
    if (!(var_f1 < lbl_8038A5D4)) {
        goto block_62;
    }
    var_f1 = lbl_8038A5D4;
    goto block_64;
block_62:
    if (!(var_f1 > lbl_8038A600)) {
        goto block_64;
    }
    var_f1 = lbl_8038A600;
block_64:
    temp_r3_2 = (unsigned char *) (arg0 + 0x100);
    temp_f3 = arg_sp2C - M2C_FIELD(arg0, f32 *, 0x80);
    temp_f4 = lbl_80385B08 / var_f1;
    arg_sp20 = temp_f3;
    arg_sp24 = arg_sp30 - M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp28 = arg_sp34 - M2C_FIELD(arg0, f32 *, 0x88);
    temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x100);
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) ((temp_f4 * (temp_f3 - temp_f1_5)) + temp_f1_5);
    temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x104);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) ((temp_f4 * (arg_sp24 - temp_f1_6)) + temp_f1_6);
    temp_f1_7 = M2C_FIELD(arg0, f32 *, 0x108);
    M2C_FIELD(arg0, f32 *, 0x108) = (f32) ((temp_f4 * (arg_sp28 - temp_f1_7)) + temp_f1_7);
    fn_8015E904(temp_r3_2, temp_r3_2);
    M2C_FIELD(arg0, f32 *, 0x120) = arg_sp2C;
    M2C_FIELD(arg0, f32 *, 0x124) = arg_sp30;
    M2C_FIELD(arg0, f32 *, 0x128) = arg_sp34;
    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) (M2C_FIELD(arg0, f32 *, 0xE4) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0xE4) <= lbl_8038A5D8)) {
        goto block_66;
    }
    M2C_FIELD(arg0, u8 *, 0xE0) = 2U;
    M2C_FIELD(arg0, u8 *, 0xE1) = 4U;
    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) lbl_8038A5D8;
block_66:
    if (fn_80115A60() == 6) {
        goto block_87;
    }
    M2C_FIELD(arg0, u8 *, 0xE0) = 2U;
    goto block_87;
block_68:
    if (M2C_FIELD(arg0, s16 *, 0xE2) >= 0) {
        goto block_70;
    }
    M2C_FIELD(arg0, u8 *, 0xE0) = 2U;
    M2C_FIELD(arg0, s16 *, 0xE2) = 0;
    M2C_FIELD(arg0, u8 *, 0xE1) = 4U;
    goto block_87;
block_70:
    M2C_FIELD(arg0, u8 *, 0xE0) = 0U;
    goto block_87;
block_71:
    if ((u8) M2C_FIELD(arg0, u8 *, 0xE1) != 4) {
        goto block_75;
    }
    temp_r30 = (s8) M2C_FIELD(arg0, u8 *, 0xEE);
    fn_8009145C(0x82U, arg0 + 0x80, 0U, 0U, lbl_8038A5D4, lbl_8038A5D8);
    fn_800CDEF4(0U, 0xEU, 0U, arg0 + 0x80, 0U, 1U, lbl_8038A5D4);
    arg_sp50 = arg0;
    pv = &arg_sp54;
    arg_sp74 = 0xF70;
    arg_sp78 = 0xE;
    arg_sp70 = 1;
    arg_sp78 = temp_r30;
    arg_sp54 = M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp58 = M2C_FIELD(arg0, f32 *, 0x84);
    temp_f1_8 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp5C = temp_f1_8;
    arg_sp60 = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + (0xE * 0x28)), s16 *, 6);
    if (fn_80025264((u32) &arg_sp50, temp_f1_8) != 0) {
        goto block_76;
    }
    arg_sp7C = -1;
    arg_spAC = 0U;
    fn_80065284((u32) pv, (u32) &arg_sp7C, arg0, 0x1FFU, arg_sp60);
    if (arg_spAC == 0U) {
        goto block_76;
    }
    arg_spB0 = arg_spAC;
    arg_spB8 = arg_sp90;
    arg_spBC = arg_sp94;
    arg_spC0 = arg_sp98;
    arg_spC4 = arg_sp84;
    arg_spC8 = arg_sp88;
    arg_spCC = arg_sp8C;
    arg_spB4 = arg_spA8;
    arg_spD0 = (s8) arg_sp80;
    fn_80025960((s32) &arg_sp50, (s32) &arg_spB0);
    goto block_76;
block_75:
    fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x17U, arg0 + 0x80, 0U, 0U, 1U, lbl_8038A5D4);
block_76:
    M2C_FIELD(arg0, u8 *, 0xE0) = 3U;
    goto block_87;
block_77:
    return fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_78:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) {
        goto block_80;
    }
    temp_r4_2 = (u8 *)&lbl_802A2E54 + 0x14;
    if ((u8) *(temp_r4_2 + (s8) M2C_FIELD(arg0, u8 *, 0xEE)) == (u8) *(temp_r4_2 + (s8) M2C_FIELD(arg0, u8 *, 0x17D))) {
        goto block_85;
    }
block_80:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x17D) == (s8) M2C_FIELD(arg0, u8 *, 0xEE)) {
        goto block_85;
    }
    if (fn_80115A60() != 6) {
        goto block_85;
    }
    fn_8001DA20((u32) (s8) M2C_FIELD(arg0, u8 *, 0x17D), arg0 + 0x120);
    M2C_FIELD(arg0, f32 *, 0x120) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) - M2C_FIELD(arg0, f32 *, 0x120));
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(arg0, f32 *, 0x124));
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) - M2C_FIELD(arg0, f32 *, 0x128));
    if (!(M2C_FIELD(arg0, f32 *, 0x124) <= lbl_8038A690)) {
        goto block_85;
    }
    temp_f1_9 = M2C_FIELD(arg0, f32 *, 0x120);
    temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x128);
    if (!(lbl_8038A694 >= ((temp_f1_9 * temp_f1_9) + (temp_f0_3 * temp_f0_3)))) {
        goto block_85;
    }
    M2C_FIELD(arg0, u8 *, 0xED) = (u8) M2C_FIELD(arg0, u8 *, 0x17D);
block_85:
    M2C_FIELD(arg0, u8 *, 0xE0) = 0U;
    M2C_FIELD(arg0, u8 *, 0x17D) = (u8) (M2C_FIELD(arg0, u8 *, 0x17D) + 1);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x17D) < 4) {
        goto block_87;
    }
    M2C_FIELD(arg0, u8 *, 0x17D) = 0U;
block_87:
    return fn_8008C92C(arg0 + 0x80, arg0 + 0x1F0, arg0 + 0x208, arg0 + 0x1E0, 0U, 6U, 0U);
}
