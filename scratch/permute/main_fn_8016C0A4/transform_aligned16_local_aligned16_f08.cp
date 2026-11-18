#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"






extern "C" M2C_UNK fabs(f32);

extern "C" M2C_UNK PSMTXTrans(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" M2C_UNK PSMTXScale(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8012F134(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8013AD04(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8013B38C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015CDF8();
extern "C" M2C_UNK fn_8015D214(M2C_UNK);
extern "C" M2C_UNK fn_8015D25C(void *);
extern "C" M2C_UNK fn_8015EA1C(void *, void *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015EAE8(void *, void *);
extern "C" M2C_UNK fn_8016B1E8(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8016B5B0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80187990(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80189934();
extern "C" M2C_UNK fn_801EFB1C(M2C_UNK, f32);

typedef struct {
    u8 pad_00[0x4];
    f32 f04;
    f32 __attribute__((aligned(16))) f08;
    f32 f0C;
    f32 f10;
    u32 f14;
} CObj;

__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA330;
__declspec(section ".data") extern M2C_UNK lbl_802FA358;
extern "C" u32 lbl_8038593C;
extern "C" u32 lbl_80386974;
extern "C" const f32 lbl_8038ACC8;
extern "C" const f32 lbl_8038ACCC;
extern "C" const f64 lbl_8038ACD0;
extern "C" const f32 lbl_8038ACE4;
extern "C" f32 lbl_8038ACE8;

    extern M2C_UNK fn_8016BC80;
extern "C" void fn_8016C0A4(u32 arg0, f32 farg0, f32 farg1) {
    u8 sp_frame[256] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp34 (*(M2C_UNK *)(sp_frame + 0x14))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp4C (*(M2C_UNK *)(sp_frame + 0x2C))
#define arg_sp7C (*(M2C_UNK *)(sp_frame + 0x5C))
#define arg_spAC (*(M2C_UNK *)(sp_frame + 0x8C))
#define arg_spE0 (*(M2C_UNK *)(sp_frame + 0xC0))

    f32 temp_f31;
    s32 var_r28;
    s32 var_r28_2;
    u32 *var_r30;
    u32 *var_r5;
    u32 temp_r0;
    u8 *var_r26;
    u32 var_r0;
    u32 var_r4;
    u8 *temp_r30;
    u8 *temp_r31;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *var_r25;
    u32 temp_r0_2;
    u8 *var_r27;

    temp_r31 = (unsigned char *) (M2C_FIELD(arg0, void **, 0x8C));
    temp_r30 = (unsigned char *) (M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), u8 *, 0x19) * 8));
    var_r27 = (unsigned char *) (M2C_FIELD(temp_r30, void **, 0));
    fn_8015D25C(&arg_spE0);
    if (!((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * (M2C_FIELD(&lbl_802FA0B0, f32 *, 0) * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14))) < lbl_8038ACE8)) {
        goto block_2;
    }
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) = (f32) lbl_8038ACE4;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) = (f32) lbl_8038ACE4;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0) = (f32) lbl_8038ACE4;
block_2:
    temp_r3 = (unsigned char *) (M2C_FIELD(temp_r31, void **, 0x24));
    if (temp_r3 == NULL) {
        goto block_8;
    }
    if ((s8) M2C_FIELD(temp_r3, u8 *, 0xA) == 0) {
        goto block_8;
    }
    ((s32)0);
    fn_8015CDF8();
    var_r28 = 0;
    goto loop_6;
block_5:
    arg_sp1C = ((s32)0);
    arg_sp20 = ((s32)0);
    arg_sp24 = ((s32)0);
    arg_sp10 = ((s32)0);
    arg_sp14 = ((s32)0);
    arg_sp18 = ((s32)0);
    fn_8015EA1C(&arg_sp40, &arg_sp1C, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EAE8(&arg_sp34, &arg_sp10);
    fn_8013B38C((u32) &arg_sp40, (u32) &arg_sp34, (u32) &arg_sp28, ((s32)0));
    var_r28 += 1;
    M2C_FIELD(var_r27, f32 *, 4) = arg_sp2C;
    M2C_FIELD(var_r27, f32 *, 0) = arg_sp28;
    var_r27 += 8;
loop_6:
    if (var_r28 < (s32) M2C_FIELD(temp_r31, u16 *, 0x64)) {
        goto block_5;
    }
    ((s32)0);
    goto block_11;
block_8:
    var_r26 = (unsigned char *) (M2C_FIELD(temp_r31, void **, 0x60));
    var_r25 = (unsigned char *) (M2C_FIELD(temp_r31, void **, 0x68));
    fn_8015CDF8();
    var_r28_2 = 0;
    goto loop_10;
block_9:
    fn_8015EA1C(&arg_sp40, (void *)(M2C_UNK)(var_r26) , ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EAE8(&arg_sp34, (void *)(M2C_UNK)(var_r25) );
    fn_8013B38C((u32) &arg_sp40, (u32) &arg_sp34, (u32) &arg_sp28, ((s32)0));
    var_r28_2 += 1;
    var_r26 += 0xC;
    var_r25 += 0xC;
    M2C_FIELD(var_r27, f32 *, 4) = arg_sp2C;
    M2C_FIELD(var_r27, f32 *, 0) = arg_sp28;
    var_r27 += 8;
loop_10:
    if (var_r28_2 < (s32) M2C_FIELD(temp_r31, u16 *, 0x64)) {
        goto block_9;
    }
block_11:
    fn_8015D214((s32) &arg_spE0);
    fn_8012F134( (M2C_UNK)((u32) M2C_FIELD(temp_r30, void **, 0)) , M2C_FIELD(temp_r30, u16 *, 4) * 8, ((s32)0));
    fn_80189934();
    PSMTXScale((s32) &arg_sp7C, ((s32)0), ((s32)0), ((s32)0));
    PSMTXTrans( (M2C_UNK)(&arg_spAC) , ((s32)0), ((s32)0), ((s32)0));
    fn_8013AD04(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
  var_r5 = M2C_FIELD(temp_r3_2, u32 **, 0x14);
     temp_r3_2 = (unsigned char *) (M2C_FIELD(arg0, void **, 0x88));
    if (var_r5 != NULL) {
        goto block_13;
    }
    var_r0 = 0U;
    goto block_55;
block_13:
    var_r4 = M2C_FIELD(temp_r3_2, u32 *, 0x10);
    if (var_r4 & 1) {
        goto loop_27;
    }
    var_r5 = (u32 *) 0;
    goto block_28;
block_16:
    if ((s32) temp_r0 == 2) {
        goto block_25;
    }
    if ((s32) temp_r0 >= 2) {
        goto block_21;
    }
    if ((s32) temp_r0 == 0) {
        goto block_23;
    }
    if ((s32) temp_r0 >= 0) {
        goto block_24;
    }
    goto loop_27;
block_21:
    if ((s32) temp_r0 >= 4) {
        goto loop_27;
    }
    goto block_26;
block_23:
    var_r5 += 0x18;
    goto loop_27;
block_24:
    var_r5 += 0x18;
    goto loop_27;
block_25:
    var_r5 += 8;
    goto loop_27;
block_26:
    var_r5 += 8;
loop_27:
    temp_r0 = *var_r5;
    if (temp_r0 != 0U) {
        goto block_16;
    }
block_28:
    if (!var_r5) {
        goto block_30;
    }
    M2C_FIELD(var_r5, f32 *, 0xC) = (f32) (M2C_FIELD(var_r5, f32 *, 4) * *((u8 *)&lbl_802FA330 + (M2C_FIELD(var_r5, s32 *, 0x14) * 4)));
    M2C_FIELD(var_r5, f32 *, 0x10) = (f32) (M2C_FIELD(var_r5, f32 *, 8) * *((u8 *)&lbl_802FA358 + (M2C_FIELD(var_r5, s32 *, 0x14) * 4)));
    PSMTXTrans(arg0 + 0x2C, (s32) &lbl_802FA358, (s32) var_r5, ((s32)0));
    goto block_54;
block_30:
    if (var_r4 & 2) {
        goto block_32;
    }
    var_r30 = (u32 *) 0;
    goto block_45;
block_32:
    var_r30 = M2C_FIELD(temp_r3_2, u32 **, 0x14);
    goto loop_44;
block_33:
    if ((s32) temp_r0_2 == 2) {
        goto block_42;
    }
    if ((s32) temp_r0_2 >= 2) {
        goto block_38;
    }
    if ((s32) temp_r0_2 == 0) {
        goto block_40;
    }
    if ((s32) temp_r0_2 >= 0) {
        goto block_41;
    }
    goto loop_44;
block_38:
    if ((s32) temp_r0_2 >= 4) {
        goto loop_44;
    }
    goto block_43;
block_40:
    var_r30 += 0x18;
    goto loop_44;
block_41:
    var_r30 += 0x18;
    goto loop_44;
block_42:
    var_r30 += 8;
    goto loop_44;
block_43:
    var_r30 += 8;
loop_44:
    temp_r0_2 = *var_r30;
    if (temp_r0_2 != 1U) {
        goto block_33;
    }
block_45:
    if (!var_r30) {
        goto block_53;
    }
    if ((u32) lbl_8038593C == 0U) {
        goto block_52;
    }
    if ((u32) ((CObj *)(var_r30))->f14 == (u32) lbl_80386974) {
        goto block_52;
    }
    ((CObj *)(var_r30))->f14 = (u32) lbl_80386974;
    temp_f31 = ((CObj *)(var_r30))->f04;
    ((CObj *)(var_r30))->f0C = (f32) ((f32) (lbl_80386974 % fn_801EFB1C( (M2C_UNK)((void *)(M2C_UNK)(temp_f31)) , (f32)(((s32)0)) )) / temp_f31);
    if (!(((CObj *)(var_r30))->f04 < lbl_8038ACC8)) {
        goto block_50;
    }
    ((CObj *)(var_r30))->f0C = (f32) (lbl_8038ACCC + ((CObj *)(var_r30))->f0C);
block_50:
    var_r4 = lbl_80386974;
    ((CObj *)(var_r30))->f10 = (f32) ((f32) (lbl_80386974 % fn_801EFB1C( (M2C_UNK)(fabs( (f32)(((CObj *)(var_r30))->f08) )) , (f32) lbl_8038ACD0)) / ((CObj *)(var_r30))->f08);
    if (!(((CObj *)(var_r30))->f08 < lbl_8038ACC8)) {
        goto block_52;
    }
    ((CObj *)(var_r30))->f10 = (f32) (lbl_8038ACCC + ((CObj *)(var_r30))->f10);
block_52:
    PSMTXTrans(arg0 + 0x2C, (s32) var_r4, ((s32)0), ((s32)0));
    goto block_54;
block_53:
    var_r0 = 0U;
    goto block_55;
block_54:
    var_r0 = 1U;
block_55:
    if (var_r0 == 0U) {
        goto block_57;
    }
    fn_8013AD04(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_57:
    fn_80187990((u32) &arg_sp4C, M2C_FIELD(arg0, s32 *, 0x24) + 0x40, 0U, ((s32)0));
    if ((s32) *(M2C_FIELD(arg0, u8 ***, 0x80) + (M2C_FIELD(arg0, s32 *, 0) * 4)) == 0xD) {
        goto block_59;
    }
    goto block_60;
block_59:
    fn_8016B5B0((s32) arg0, fn_8016BC80);
    return;
block_60:
    fn_8016B1E8(arg0, (u32) fn_8016BC80);
    return;
}
