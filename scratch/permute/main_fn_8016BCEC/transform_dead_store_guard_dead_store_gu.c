#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA330;
__declspec(section ".data") extern M2C_UNK lbl_802FA358;
extern u32 lbl_8038593C;
extern u32 lbl_80386974;
extern const f32 lbl_8038ACC8;
extern const f32 lbl_8038ACCC;
extern const f64 lbl_8038ACD0;

    extern M2C_UNK fn_8016ADFC;
void fn_8016BCEC(u32 arg0) {
    u8 sp_frame[336] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x50))
#define arg_spA0 (*(M2C_UNK *)(sp_frame + 0x80))
#define arg_spE0 (*(M2C_UNK *)(sp_frame + 0xC0))
#define arg_sp120 (*(M2C_UNK *)(sp_frame + 0x100))

    f32 temp_f31;
    u32 *var_r30;
    u32 *var_r5;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 var_r0;
    u32 var_r4;
    u8 *temp_r3;

    fn_8015CE60(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D25C(&arg_spA0);
    fn_8015D214((s32) &arg_spE0);
    fn_8015DD34(((s32)0), ((s32)0), ((s32)0));
    fn_8015DCC8();
    fn_8015D25C(&arg_sp120);
    fn_8015D214((s32) &arg_spA0);
    PSMTXScale((s32) &arg_sp40, ((s32)0), ((s32)0), ((s32)0));
    PSMTXTrans(&arg_sp70, ((s32)0), ((s32)0), ((s32)0));
    fn_8013AD04(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r3 = M2C_FIELD(arg0, void **, 0x88);
    var_r5 = M2C_FIELD(temp_r3, u32 **, 0x14);
    if (var_r5 != NULL) {
        goto block_2;
    }
    var_r0 = 0U;
    goto block_44;
block_2:
    var_r4 = M2C_FIELD(temp_r3, u32 *, 0x10);
    if (var_r4 & 1) {
        goto loop_16;
    }
    var_r5 = NULL;
    goto block_17;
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
    var_r5 += 0x18;
    goto loop_16;
block_13:
    var_r5 += 0x18;
    goto loop_16;
block_14:
    var_r5 += 8;
    goto loop_16;
block_15:
    var_r5 += 8;
loop_16:
    temp_r0 = *var_r5;
    if (temp_r0 != 0U) {
        goto block_5;
    }
block_17:
    if (var_r5 == NULL) {
        goto block_19;
    }
    M2C_FIELD(var_r5, f32 *, 0xC) = (f32) (M2C_FIELD(var_r5, f32 *, 4) * *((u8 *)&lbl_802FA330 + (M2C_FIELD(var_r5, s32 *, 0x14) * 4)));
    if (M2C_FIELD(var_r5, f32 *, 0xC)) M2C_FIELD(var_r5, f32 *, 0x10) = (f32) (M2C_FIELD(var_r5, f32 *, 8) * *((u8 *)&lbl_802FA358 + (M2C_FIELD(var_r5, s32 *, 0x14) * 4)));
    PSMTXTrans(arg0 + 0x2C, (s32) &lbl_802FA358, (s32) var_r5, ((s32)0));
    goto block_43;
block_19:
    if (var_r4 & 2) {
        goto block_21;
    }
    var_r30 = NULL;
    goto block_34;
block_21:
    var_r30 = M2C_FIELD(temp_r3, u32 **, 0x14);
    goto loop_33;
block_22:
    if ((s32) temp_r0_2 == 2) {
        goto block_31;
    }
    if ((s32) temp_r0_2 >= 2) {
        goto block_27;
    }
    if ((s32) temp_r0_2 == 0) {
        goto block_29;
    }
    if ((s32) temp_r0_2 >= 0) {
        goto block_30;
    }
    goto loop_33;
block_27:
    if ((s32) temp_r0_2 >= 4) {
        goto loop_33;
    }
    goto block_32;
block_29:
    var_r30 += 0x18;
    goto loop_33;
block_30:
    var_r30 += 0x18;
    goto loop_33;
block_31:
    var_r30 += 8;
    goto loop_33;
block_32:
    var_r30 += 8;
loop_33:
    temp_r0_2 = *var_r30;
    if (temp_r0_2 != 1U) {
        goto block_22;
    }
block_34:
    if (var_r30 == NULL) {
        goto block_42;
    }
    if ((u32) lbl_8038593C == 0U) {
        goto block_41;
    }
    if ((u32) M2C_FIELD(var_r30, u32 *, 0x14) == (u32) lbl_80386974) {
        goto block_41;
    }
    M2C_FIELD(var_r30, u32 *, 0x14) = (u32) lbl_80386974;
    temp_f31 = M2C_FIELD(var_r30, f32 *, 4);
    M2C_FIELD(var_r30, f32 *, 0xC) = (f32) ((f32) (lbl_80386974 % fn_801EFB1C(temp_f31, ((s32)0))) / temp_f31);
    if (!(M2C_FIELD(var_r30, f32 *, 4) < lbl_8038ACC8)) {
        goto block_39;
    }
    M2C_FIELD(var_r30, f32 *, 0xC) = (f32) (lbl_8038ACCC + M2C_FIELD(var_r30, f32 *, 0xC));
block_39:
    *((s32 *) &var_r4) = lbl_80386974;
    M2C_FIELD(var_r30, f32 *, 0x10) = (f32) ((f32) (lbl_80386974 % fn_801EFB1C(fabs(M2C_FIELD(var_r30, f32 *, 8)), (f32) lbl_8038ACD0)) / M2C_FIELD(var_r30, f32 *, 8));
    if (!(M2C_FIELD(var_r30, f32 *, 8) < lbl_8038ACC8)) {
        goto block_41;
    }
    M2C_FIELD(var_r30, f32 *, 0x10) = (f32) (lbl_8038ACCC + M2C_FIELD(var_r30, f32 *, 0x10));
block_41:
    PSMTXTrans(arg0 + 0x2C, (s32) var_r4, ((s32)0), ((s32)0));
    goto block_43;
block_42:
    var_r0 = 0U;
    goto block_44;
block_43:
    var_r0 = 1U;
block_44:
    if (var_r0 == 0U) {
        goto block_46;
    }
    fn_8013AD04(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_46:
    fn_80187990((u32) &arg_sp10, M2C_FIELD(arg0, s32 *, 0x24) + 0x40, 0U, ((s32)0));
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0) * 4)), s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0x1E);
    fn_8018964C((s32) &arg_sp120, M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0) * 4)), s32 *, 0x94), 0);
    if ((s32) *(M2C_FIELD(arg0, u8 ***, 0x80) + (M2C_FIELD(arg0, s32 *, 0) * 4)) == 0xD) {
        goto block_48;
    }
    goto block_49;
block_48:
    fn_8016B5B0((s32) arg0, fn_8016ADFC);
    return;
block_49:
    fn_8016B1E8(arg0, (u32) fn_8016ADFC);
    return;
}
