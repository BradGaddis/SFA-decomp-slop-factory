#include "types.h"

extern M2C_UNK fn_801818A4();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80295490;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA1B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA640;
__declspec(section ".data") extern M2C_UNK lbl_802FA700;
extern s32 lbl_80386978;
extern s32 lbl_8038697C;
extern void *lbl_80386AF0;
extern const f32 lbl_8038AD20;
extern const f32 lbl_8038AD24;
extern const f32 lbl_8038AD34;

u32 fn_80170198(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    u32 saved_reg_f30;
    u8 sp_frame[288] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp6C (*(f32 *)(sp_frame + 0x4C))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(s32 *)(sp_frame + 0x54))
#define arg_sp78 (*(s32 *)(sp_frame + 0x58))
#define arg_sp7C (*(s32 *)(sp_frame + 0x5C))
#define arg_sp80 (*(u32 *)(sp_frame + 0x60))
#define arg_sp84 (*(u32 *)(sp_frame + 0x64))
#define arg_sp88 (*(u32 *)(sp_frame + 0x68))
#define arg_sp8C (*(u32 *)(sp_frame + 0x6C))
#define arg_sp90 (*(M2C_UNK* *)(sp_frame + 0x70))
#define arg_sp94 (*(s32 *)(sp_frame + 0x74))
#define arg_sp98 (*(s32 *)(sp_frame + 0x78))
#define arg_sp9C (*(s32 *)(sp_frame + 0x7C))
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

    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 var_f26;
    f32 var_f27;
    f32 var_f28;
    f32 var_f29;
    f64 var_f30;
    s32 temp_r3;
    s32 temp_r3_31;
    s32 temp_r4;
    s32 var_r0;
    s8 *temp_r3_10;
    s8 *temp_r3_11;
    s8 *temp_r3_12;
    s8 *temp_r3_13;
    s8 *temp_r3_14;
    s8 *temp_r3_15;
    s8 *temp_r3_16;
    s8 *temp_r3_17;
    s8 *temp_r3_18;
    s8 *temp_r3_19;
    s8 *temp_r3_20;
    s8 *temp_r3_21;
    s8 *temp_r3_22;
    s8 *temp_r3_23;
    s8 *temp_r3_24;
    s8 *temp_r3_25;
    s8 *temp_r3_26;
    s8 *temp_r3_27;
    s8 *temp_r3_28;
    s8 *temp_r3_29;
    s8 *temp_r3_2;
    s8 *temp_r3_30;
    s8 *temp_r3_3;
    s8 *temp_r3_4;
    s8 *temp_r3_5;
    s8 *temp_r3_6;
    s8 *temp_r3_7;
    s8 *temp_r3_8;
    s8 *temp_r3_9;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r31;
    u32 temp_ret;
    u32 var_r25;
    u32 var_r27;

    var_f30 = saved_reg_f30;
    var_r25 = arg1;
    temp_ret = fn_8015D660(M2C_FIELD(arg0, u32 *, 0x28), arg1, arg2, farg0, farg1, farg2, farg3, farg4, farg5, farg6, ((s32)0));
    fn_8015D8DC(temp_ret, (s32) (u32) (u64) temp_ret, ((s32)0));
    temp_r0 = M2C_FIELD(arg0, u32 *, 0x2C);
    if (temp_r0 <= 8U) {
        goto block_2;
    }
    var_r0 = -1;
    goto block_3;
block_2:
    temp_r4 = temp_r0 * 8;
    fn_8015D840((s32) ((u8 *)&lbl_80295490 + temp_r4), temp_r4, ((s32)0));
    var_r0 = 0;
block_3:
    if (var_r0 >= 0) {
        goto block_5;
    }
    return 0U;
block_5:
    arg_sp98 = fn_8017528C();
    fn_801884DC((u32) &lbl_802FA1B0, 1U);
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x44);
    temp_r0_2 = temp_r3 + 0x10000;
    if (temp_r0_2 != -0xFU) {
        goto block_7;
    }
    fn_8017A97C(temp_r3);
    fn_8017AD2C(&arg_sp8C, &arg_sp88, &arg_sp84, &arg_sp80, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_f29 = (f32) arg_sp8C / (f32) arg_sp84;
    var_f28 = (f32) arg_sp88 / (f32) arg_sp80;
    arg_sp78 = 0;
    arg_sp7C = 0;
    var_f27 = var_f29 + (M2C_FIELD(arg0, f32 *, 0x18) / (f32) arg_sp84);
    var_f26 = var_f28 + (M2C_FIELD(arg0, f32 *, 0x1C) / (f32) arg_sp80);
    goto block_10;
block_7:
    if (temp_r0_2 != -0x10U) {
        goto block_9;
    }
    fn_8017A97C(temp_r3);
block_9:
    fn_8017B5CC(M2C_FIELD(arg0, s32 *, 0x44), &arg_sp84, &arg_sp80, &arg_sp7C, &arg_sp78);
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x10);
    temp_f7 = lbl_8038AD24 / (f32) arg_sp84;
    temp_f6 = M2C_FIELD(arg0, f32 *, 0x14);
    temp_f2 = lbl_8038AD24 / (f32) arg_sp80;
    var_f29 = temp_f5 * temp_f7;
    var_f28 = temp_f6 * temp_f2;
    var_f27 = temp_f7 * (temp_f5 + M2C_FIELD(arg0, f32 *, 0x18));
    var_f26 = temp_f2 * (temp_f6 + M2C_FIELD(arg0, f32 *, 0x1C));
block_10:
    fn_8016F2BC(M2C_FIELD(arg0, s32 *, 0x40), &arg_sp7C);
    temp_r31 = fn_8017F550(0, M2C_FIELD(arg0, s32 *, 0x44), arg_sp7C, arg_sp78);
    fn_8017B684(M2C_FIELD(arg0, s32 *, 0x44), NULL, NULL, &arg_sp74);
    if ((s32) temp_r31 == 0xD) {
        goto block_12;
    }
    goto block_13;
block_12:
    fn_80172EF8(2, M2C_FIELD(arg0, s32 *, 0x40), arg0 + 0x30, arg_sp74, 1);
    goto block_14;
block_13:
    fn_80172EF8(0, M2C_FIELD(arg0, s32 *, 0x40), arg0 + 0x30, arg_sp74, 1);
block_14:
    temp_f31 = lbl_8038AD20;
    var_r27 = 0U;
    goto loop_20;
block_15:
    var_f30 = (f64) M2C_FIELD(var_r25, f32 *, 8);
    if ((f32) var_f30 < temp_f31) {
        goto block_19;
    }
    if (!(M2C_FIELD(arg0, s32 *, 0x40) & 0x2000)) {
        goto block_18;
    }
    fn_80182774(0U, (u32) (s32) (M2C_FIELD(arg0, f32 *, 0x18) / lbl_8038AD34), 5U, 5U, 0U);
    temp_r3_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    arg_sp70 = lbl_8038AD20;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_2 + 1);
    *temp_r3_2 = 0xB8;
    arg_sp6C = lbl_8038AD20;
    temp_r3_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    arg_sp68 = lbl_8038AD20;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_3 + 2);
    *temp_r3_3 = 1;
    arg_sp64 = lbl_8038AD20;
    temp_r3_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    arg_sp60 = lbl_8038AD20;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_4 + 4);
    *temp_r3_4 = arg_sp70;
    temp_r3_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_5 + 4);
    *temp_r3_5 = arg_sp6C;
    temp_r3_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_6 + 4);
    *temp_r3_6 = arg_sp68;
    temp_r3_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_7 + 4);
    *temp_r3_7 = arg_sp64;
    temp_r3_8 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_8 + 4);
    *temp_r3_8 = arg_sp60;
    goto block_19;
block_18:
    arg_spA0 = temp_f31;
    arg_spA4 = temp_f31;
    arg_spA8 = temp_f31;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x18);
    arg_spAC = temp_f1;
    arg_spB0 = temp_f31;
    arg_spB4 = temp_f31;
    arg_spB8 = temp_f31;
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x1C);
    arg_spBC = temp_f0;
    arg_spC0 = temp_f31;
    arg_spC4 = temp_f1;
    arg_spC8 = temp_f0;
    arg_spCC = temp_f31;
    fn_8015EA1C(&arg_spA0, &arg_spA0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EA1C(&arg_spAC, &arg_spAC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EA1C(&arg_spB8, &arg_spB8, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EA1C(&arg_spC4, &arg_spC4, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_f1_2 = fn_80175064(((s32)0));
    arg_sp54 = temp_f1_2;
    temp_r3_9 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    arg_sp50 = var_f29;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_9 + 1);
    *temp_r3_9 = 0x98;
    arg_sp4C = var_f28;
    temp_r3_10 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    arg_sp40 = temp_f1_2;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_10 + 2);
    *temp_r3_10 = 4;
    arg_sp3C = var_f27;
    temp_r3_11 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    arg_sp5C = M2C_FIELD(var_r25, f32 *, 0) + arg_spA0;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_11 + 4);
    *temp_r3_11 = arg_sp5C;
    arg_sp58 = M2C_FIELD(var_r25, f32 *, 4) + arg_spA4;
    temp_r3_12 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    arg_sp38 = var_f28;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_12 + 4);
    *temp_r3_12 = arg_sp58;
    temp_r3_13 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_13 + 4);
    *temp_r3_13 = arg_sp54;
    temp_r3_14 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_14 + 4);
    *temp_r3_14 = arg_sp50;
    temp_r3_15 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_15 + 4);
    *temp_r3_15 = arg_sp4C;
    temp_r3_16 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    arg_sp48 = M2C_FIELD(var_r25, f32 *, 0) + arg_spAC;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_16 + 4);
    arg_sp44 = M2C_FIELD(var_r25, f32 *, 4) + arg_spB0;
    *temp_r3_16 = arg_sp48;
    temp_r3_17 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_17 + 4);
    *temp_r3_17 = arg_sp44;
    temp_r3_18 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_18 + 4);
    *temp_r3_18 = arg_sp40;
    temp_r3_19 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_19 + 4);
    *temp_r3_19 = arg_sp3C;
    arg_sp2C = temp_f1_2;
    temp_r3_20 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    arg_sp28 = var_f29;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_20 + 4);
    *temp_r3_20 = arg_sp38;
    arg_sp24 = var_f26;
    temp_r3_21 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    arg_sp34 = M2C_FIELD(var_r25, f32 *, 0) + arg_spB8;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_21 + 4);
    *temp_r3_21 = arg_sp34;
    arg_sp30 = M2C_FIELD(var_r25, f32 *, 4) + arg_spBC;
    temp_r3_22 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    arg_sp18 = temp_f1_2;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_22 + 4);
    *temp_r3_22 = arg_sp30;
    arg_sp14 = var_f27;
    temp_r3_23 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    arg_sp10 = var_f26;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_23 + 4);
    *temp_r3_23 = arg_sp2C;
    temp_r3_24 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_24 + 4);
    *temp_r3_24 = arg_sp28;
    temp_r3_25 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_25 + 4);
    *temp_r3_25 = arg_sp24;
    temp_r3_26 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    arg_sp20 = M2C_FIELD(var_r25, f32 *, 0) + arg_spC4;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_26 + 4);
    arg_sp1C = M2C_FIELD(var_r25, f32 *, 4) + arg_spC8;
    *temp_r3_26 = arg_sp20;
    temp_r3_27 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_27 + 4);
    *temp_r3_27 = arg_sp1C;
    temp_r3_28 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_28 + 4);
    *temp_r3_28 = arg_sp18;
    temp_r3_29 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_29 + 4);
    *temp_r3_29 = arg_sp14;
    temp_r3_30 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_30 + 4);
    *temp_r3_30 = arg_sp10;
block_19:
    var_r27 += 1;
    var_r25 += 0x20;
loop_20:
    if (var_r27 < arg2) {
        goto block_15;
    }
    fn_8015D1C4();
    fn_8018898C((s32) &lbl_802FA0B0, 0);
    fn_801818A4();
    /* add `extern f32 fn_8017528C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    arg_sp9C = fn_8017528C() - arg_sp98;
    if ((s32) temp_r31 == 0xD) {
        goto block_23;
    }
    goto block_24;
block_23:
    arg_sp90 = &lbl_802FA700;
    arg_sp94 = lbl_80386978;
    goto block_25;
block_24:
    arg_sp90 = &lbl_802FA640;
    arg_sp94 = lbl_8038697C;
block_25:
    temp_r3_31 = M2C_FIELD(arg0, s32 *, 0x40);
    if (!(temp_r3_31 & 0x20000)) {
        goto block_27;
    }
    fn_80176734(&arg_sp90, 2, 2);
    goto block_32;
block_27:
    if (!(temp_r3_31 & 0x400)) {
        goto block_29;
    }
    fn_80176990(&arg_sp90, 2, 2);
    goto block_32;
block_29:
    if (!(temp_r3_31 & 0x0F000000)) {
        goto block_31;
    }
    fn_80176A14((u32) &arg_sp90, 2U, 2U, (f32) var_f30);
    goto block_32;
block_31:
    fn_80176834((u32) &arg_sp90, 2U, 2U, (f32) var_f30);
block_32:
    return 0U;
}
