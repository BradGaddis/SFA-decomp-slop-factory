#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA330;
__declspec(section ".data") extern M2C_UNK lbl_802FA358;
extern u32 lbl_8038593C;
extern u32 lbl_80386974;
extern const f32 lbl_8038ACC8;
extern const f32 lbl_8038ACCC;
extern const f64 lbl_8038ACD0;
extern const f32 lbl_8038ACE4;
extern const f32 lbl_8038ACE8;
extern f32 lbl_8038ACEC;
extern const f32 lbl_8038ACF0;
extern const f32 lbl_8038ACF4;

    extern M2C_UNK fn_8016BC80;
void fn_8016CB8C(u32 arg0, f32 farg0, f32 farg1) {
    u8 sp_frame[368] __attribute__((aligned(16)));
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
#define arg_sp34 (*(M2C_UNK *)(sp_frame + 0x14))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp4C (*(M2C_UNK *)(sp_frame + 0x2C))
#define arg_sp58 (*(M2C_UNK *)(sp_frame + 0x38))
#define arg_sp88 (*(M2C_UNK *)(sp_frame + 0x68))
#define arg_spB8 (*(M2C_UNK *)(sp_frame + 0x98))
#define arg_spF0 (*(M2C_UNK *)(sp_frame + 0xD0))
#define arg_sp120 (*(M2C_UNK *)(sp_frame + 0x100))
#define arg_sp130 (*(M2C_UNK *)(sp_frame + 0x110))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 var_f31;
    s32 var_r26;
    s32 var_r26_2;
    u32 *var_r28;
    u32 *var_r3;
    u32 *var_r5;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r0;
    u32 var_r4;
    u8 *temp_r28;
    u8 *temp_r29;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_5;
    u8 *var_r24;
    u8 *var_r25;
    u8 *var_r25_2;
    u8 *var_r30;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    temp_r29 = M2C_FIELD(arg0, void **, 0x8C);
    temp_r28 = (unsigned char *) (M2C_FIELD(temp_r29, s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), u8 *, 0x19) * 8));
    fn_8015D25C(&arg_sp130);
    if (!((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * (M2C_FIELD(&lbl_802FA0B0, f32 *, 0) * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14))) < lbl_8038ACE8)) {
        goto block_2;
    }
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) = (f32) lbl_8038ACE4;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) = (f32) lbl_8038ACE4;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0) = (f32) lbl_8038ACE4;
block_2:
    fn_8015D214((s32) &lbl_802FA2B0);
    fn_8015DE64(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D25C(&arg_spF0);
    fn_8015D214((s32) &arg_sp130);
    temp_r3 = M2C_FIELD(arg0, void **, 0x88);
    var_r30 = M2C_FIELD(temp_r28, void **, 0);
    if (M2C_FIELD(temp_r3, u32 *, 0x10) & 4) {
        goto block_4;
    }
    var_r3 = NULL;
    goto block_17;
block_4:
    var_r3 = M2C_FIELD(temp_r3, u32 **, 0x14);
    goto loop_16;
block_5:
    if ((s32) temp_r0 == 2) {
        goto block_14;
    }
    if ((s32) temp_r0 >= 2) {
        goto block_10;
    }
    if ((s32) temp_r0 == 0) {
        goto block_12;
    }
    if ((s32) temp_r0 >= 0) {
        goto block_13;
    }
    goto loop_16;
block_10:
    if ((s32) temp_r0 >= 4) {
        goto loop_16;
    }
    goto block_15;
block_12:
    var_r3 += 0x18;
    goto loop_16;
block_13:
    var_r3 += 0x18;
    goto loop_16;
block_14:
    var_r3 += 8;
    goto loop_16;
block_15:
    var_r3 += 8;
loop_16:
    temp_r0 = *var_r3;
    if (temp_r0 != 2U) {
        goto block_5;
    }
block_17:
    if (var_r3 == NULL) {
        goto block_19;
    }
    var_f31 = M2C_FIELD(var_r3, f32 *, 4);
    goto block_20;
block_19:
    var_f31 = lbl_8038ACC8;
block_20:
    temp_r3_2 = M2C_FIELD(temp_r29, void **, 0x24);
    if (temp_r3_2 == NULL) {
        goto block_30;
    }
    if ((s8) M2C_FIELD(temp_r3_2, u8 *, 0xA) == 0) {
        goto block_30;
    }
    ((s32)0);
    var_r25 = M2C_FIELD(temp_r29, void **, 0x60);
    fn_8015CDF8();
    temp_f30 = lbl_8038ACEC;
    var_r26 = 0;
    temp_f29 = lbl_8038ACCC;
    goto loop_28;
block_23:
    arg_sp1C = (f32) M2C_FIELD(var_r25, f64 *, 0);
    arg_sp20 = (f32) M2C_FIELD(var_r25, f64 *, 2);
    arg_sp24 = (f32) M2C_FIELD(var_r25, f64 *, 4);
    arg_sp10 = (f32) M2C_FIELD(var_r25, f64 *, 6);
    arg_sp14 = (f32) M2C_FIELD(var_r25, f64 *, 8);
    arg_sp18 = (f32) M2C_FIELD(var_r25, f64 *, 0xA);
    fn_8015EA1C(&arg_sp4C, &arg_sp1C, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EAE8(&arg_sp40, &arg_sp10);
    __m2c_bw1 = (PSVECSubtract(&arg_sp4C, &arg_sp120, &arg_sp34));
    temp_ret = fn_8013B38C((u32) &arg_sp34, (u32) &arg_sp40, (u32) &arg_sp28, (*( f32 *)(void *)&__m2c_bw1));
    temp_r3_3 = temp_ret;
    temp_r4 = (u32) (u64) temp_ret;
    M2C_FIELD(var_r30, f32 *, 4) = arg_sp2C;
    fn_801FFCC0((s32) temp_r3_3, (s32) temp_r4, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_f0 = temp_f30 * (var_f31 + (f32) ((s32)0));
    M2C_FIELD(var_r30, f32 *, 0) = temp_f0;
    if (!(temp_f0 > temp_f29)) {
        goto block_25;
    }
    M2C_FIELD(var_r30, f32 *, 0) = (f32) (M2C_FIELD(var_r30, f32 *, 0) - lbl_8038ACF0);
    goto block_27;
block_25:
    temp_f1 = M2C_FIELD(var_r30, f32 *, 0);
    if (!(temp_f1 < lbl_8038ACF4)) {
        goto block_27;
    }
    M2C_FIELD(var_r30, f32 *, 0) = (f32) (temp_f1 + lbl_8038ACF0);
block_27:
    var_r26 += 1;
    var_r25 += 0xC;
    var_r30 += 8;
loop_28:
    if (var_r26 < (s32) M2C_FIELD(temp_r29, u16 *, 0x64)) {
        goto block_23;
    }
    ((s32)0);
    goto block_37;
block_30:
    var_r25_2 = M2C_FIELD(temp_r29, void **, 0x60);
    var_r26_2 = 0;
    var_r24 = M2C_FIELD(temp_r29, void **, 0x68);
    temp_f29_2 = lbl_8038ACEC;
    temp_f30_2 = lbl_8038ACCC;
    goto loop_36;
block_31:
    fn_8015EA1C(&arg_sp4C, var_r25_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EAE8(&arg_sp40, var_r24);
    __m2c_bw2 = (PSVECSubtract(&arg_sp4C, &arg_sp120, &arg_sp34));
    /* add `extern f32 fn_8013B38C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_8013B38C((u32) &arg_sp34, (u32) &arg_sp40, (u32) &arg_sp28, (*( f32 *)(void *)&__m2c_bw2));
    temp_r3_4 = temp_ret_2;
    temp_r4_2 = (u32) (u64) temp_ret_2;
    M2C_FIELD(var_r30, f32 *, 4) = arg_sp2C;
    fn_801FFCC0((s32) temp_r3_4, (s32) temp_r4_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_f0_2 = temp_f29_2 * (var_f31 + (f32) ((s32)0));
    M2C_FIELD(var_r30, f32 *, 0) = temp_f0_2;
    if (!(temp_f0_2 > temp_f30_2)) {
        goto block_33;
    }
    M2C_FIELD(var_r30, f32 *, 0) = (f32) (M2C_FIELD(var_r30, f32 *, 0) - lbl_8038ACF0);
    goto block_35;
block_33:
    temp_f1_2 = M2C_FIELD(var_r30, f32 *, 0);
    if (!(temp_f1_2 < lbl_8038ACF4)) {
        goto block_35;
    }
    M2C_FIELD(var_r30, f32 *, 0) = (f32) (temp_f1_2 + lbl_8038ACF0);
block_35:
    var_r26_2 += 1;
    var_r25_2 += 0xC;
    var_r24 += 0xC;
    var_r30 += 8;
loop_36:
    if (var_r26_2 < (s32) M2C_FIELD(temp_r29, u16 *, 0x64)) {
        goto block_31;
    }
block_37:
    fn_8012F134((u32) M2C_FIELD(temp_r28, void **, 0), M2C_FIELD(temp_r28, u16 *, 4) * 8, ((s32)0));
    fn_80189934();
    PSMTXScale((s32) &arg_sp88, ((s32)0), ((s32)0), ((s32)0));
    PSMTXTrans(&arg_spB8, ((s32)0), ((s32)0), ((s32)0));
    fn_8013AD04(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r3_5 = M2C_FIELD(arg0, void **, 0x88);
    var_r5 = M2C_FIELD(temp_r3_5, u32 **, 0x14);
    if (var_r5 != NULL) {
        goto block_39;
    }
    var_r0 = 0U;
    goto block_81;
block_39:
    var_r4 = M2C_FIELD(temp_r3_5, u32 *, 0x10);
    if (var_r4 & 1) {
        goto loop_53;
    }
    var_r5 = NULL;
    goto block_54;
block_42:
    if ((s32) temp_r0_2 == 2) {
        goto block_51;
    }
    if ((s32) temp_r0_2 >= 2) {
        goto block_47;
    }
    if ((s32) temp_r0_2 == 0) {
        goto block_49;
    }
    if ((s32) temp_r0_2 >= 0) {
        goto block_50;
    }
    goto loop_53;
block_47:
    if ((s32) temp_r0_2 >= 4) {
        goto loop_53;
    }
    goto block_52;
block_49:
    var_r5 += 0x18;
    goto loop_53;
block_50:
    var_r5 += 0x18;
    goto loop_53;
block_51:
    var_r5 += 8;
    goto loop_53;
block_52:
    var_r5 += 8;
loop_53:
    temp_r0_2 = *var_r5;
    if (temp_r0_2 != 0U) {
        goto block_42;
    }
block_54:
    if (var_r5 == NULL) {
        goto block_56;
    }
    M2C_FIELD(var_r5, f32 *, 0xC) = (f32) (M2C_FIELD(var_r5, f32 *, 4) * *((u8 *)&lbl_802FA330 + (M2C_FIELD(var_r5, s32 *, 0x14) * 4)));
    M2C_FIELD(var_r5, f32 *, 0x10) = (f32) (M2C_FIELD(var_r5, f32 *, 8) * *((u8 *)&lbl_802FA358 + (M2C_FIELD(var_r5, s32 *, 0x14) * 4)));
    PSMTXTrans(arg0 + 0x2C, (s32) &lbl_802FA358, (s32) var_r5, ((s32)0));
    goto block_80;
block_56:
    if (var_r4 & 2) {
        goto block_58;
    }
    var_r28 = NULL;
    goto block_71;
block_58:
    var_r28 = M2C_FIELD(temp_r3_5, u32 **, 0x14);
    goto loop_70;
block_59:
    if ((s32) temp_r0_3 == 2) {
        goto block_68;
    }
    if ((s32) temp_r0_3 >= 2) {
        goto block_64;
    }
    if ((s32) temp_r0_3 == 0) {
        goto block_66;
    }
    if ((s32) temp_r0_3 >= 0) {
        goto block_67;
    }
    goto loop_70;
block_64:
    if ((s32) temp_r0_3 >= 4) {
        goto loop_70;
    }
    goto block_69;
block_66:
    var_r28 += 0x18;
    goto loop_70;
block_67:
    var_r28 += 0x18;
    goto loop_70;
block_68:
    var_r28 += 8;
    goto loop_70;
block_69:
    var_r28 += 8;
loop_70:
    temp_r0_3 = *var_r28;
    if (temp_r0_3 != 1U) {
        goto block_59;
    }
block_71:
    if (var_r28 == NULL) {
        goto block_79;
    }
    if ((u32) lbl_8038593C == 0U) {
        goto block_78;
    }
    if ((u32) M2C_FIELD(var_r28, u32 *, 0x14) == (u32) lbl_80386974) {
        goto block_78;
    }
    M2C_FIELD(var_r28, u32 *, 0x14) = (u32) lbl_80386974;
    temp_f29_3 = M2C_FIELD(var_r28, f32 *, 4);
    M2C_FIELD(var_r28, f32 *, 0xC) = (f32) ((f32) (lbl_80386974 % fn_801EFB1C(temp_f29_3, ((s32)0))) / temp_f29_3);
    if (!(M2C_FIELD(var_r28, f32 *, 4) < lbl_8038ACC8)) {
        goto block_76;
    }
    M2C_FIELD(var_r28, f32 *, 0xC) = (f32) (lbl_8038ACCC + M2C_FIELD(var_r28, f32 *, 0xC));
block_76:
    var_r4 = lbl_80386974;
    M2C_FIELD(var_r28, f32 *, 0x10) = (f32) ((f32) (lbl_80386974 % fn_801EFB1C(fabs(M2C_FIELD(var_r28, f32 *, 8)), (f32) lbl_8038ACD0)) / M2C_FIELD(var_r28, f32 *, 8));
    if (!(M2C_FIELD(var_r28, f32 *, 8) < lbl_8038ACC8)) {
        goto block_78;
    }
    M2C_FIELD(var_r28, f32 *, 0x10) = (f32) (lbl_8038ACCC + M2C_FIELD(var_r28, f32 *, 0x10));
block_78:
    PSMTXTrans(arg0 + 0x2C, (s32) var_r4, ((s32)0), ((s32)0));
    goto block_80;
block_79:
    var_r0 = 0U;
    goto block_81;
block_80:
    var_r0 = 1U;
block_81:
    if (var_r0 == 0U) {
        goto block_83;
    }
    fn_8013AD04(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_83:
    fn_80187990((u32) &arg_sp58, M2C_FIELD(arg0, s32 *, 0x24) + 0x40, 0U, ((s32)0));
    if ((s32) *(M2C_FIELD(arg0, u8 ***, 0x80) + (M2C_FIELD(arg0, s32 *, 0) * 4)) == 0xD) {
        goto block_85;
    }
    goto block_86;
block_85:
    fn_8016B5B0((s32) arg0, fn_8016BC80);
    return;
block_86:
    fn_8016B1E8(arg0, (u32) fn_8016BC80);
    return;
}
