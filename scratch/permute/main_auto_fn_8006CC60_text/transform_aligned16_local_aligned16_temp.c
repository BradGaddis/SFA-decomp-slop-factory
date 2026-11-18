#include "types.h"
extern f64 lbl_8022A498[3];
extern u32 lbl_802A2B60[107];
extern u8 *lbl_80385190;
extern u32 lbl_80385DCC;
extern u8 *lbl_80385DD0;
extern u32 lbl_80385DE4;
extern u32 lbl_80385E40;
extern u16 lbl_80385E6C;
extern u16 lbl_80385E6E;
extern u32 lbl_80385E70;
extern u32 lbl_80385E74;
extern u32 lbl_80385E78;
extern u32 lbl_80387DE8;
extern u32 lbl_80387DEC;
extern u32 lbl_80387E0C;
extern u32 lbl_80387EE4;


void fn_8006CC60(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
extern u32 fn_8006DFFC();
    u8 sp_frame[208] __attribute__((aligned(16)));
#define arg_sp0 (*(u8* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))
#define arg_sp94 (*(f32 *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_spA0 (*(M2C_UNK *)(sp_frame + 0x80))
#define arg_spE0 (*(M2C_UNK *)(sp_frame + 0xC0))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 __attribute__((aligned(16))) temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f2;
    f32 temp_f2_2;
    s16 temp_r0;
    s16 temp_r0_2;
    s32 temp_r5;
    u8 *temp_r31;
    u8 *temp_r31_2;

    if ((s32) arg0 == 2) {
        goto block_28;
    }
    if ((s32) arg0 >= 2) {
        goto block_4;
    }
    if ((s32) arg0 >= 1) {
        goto block_6;
    }
    return;
block_4:
    if ((s32) arg0 >= 4) {
        goto block_57;
    }
    goto block_47;
block_6:
    if ((s32) arg1 == 7) {
        goto block_10;
    }
    if ((s32) arg1 >= 7) {
        goto block_57;
    }
    if ((s32) arg1 >= 5) {
        goto block_19;
    }
    return;
block_10:
    temp_r5 = ((u32) lbl_80385DE4 >> 0xDU) & 3;
    fn_80160D18(1, temp_r5 ^ 0x80000000, temp_r5);
    if ((u32) lbl_80385DD0 == 0) {
        goto block_57;
    }
    temp_r31 = (unsigned char *)(*lbl_80385DD0 + (arg1 * 8));
    fn_80015A30(&arg_sp60);
    arg_sp90 = M2C_FIELD(lbl_8022A498, f32 *, 0);
    arg_sp94 = M2C_FIELD(lbl_8022A498, f32 *, 4);
    arg_sp98 = M2C_FIELD(lbl_8022A498, f32 *, 8);
    temp_r0 = M2C_FIELD(temp_r31, s16 *, 4);
    if (temp_r0 == 1) {
        goto block_16;
    }
    if (temp_r0 >= 1) {
        goto block_17;
    }
    if (temp_r0 >= 0) {
        goto block_15;
    }
    goto block_17;
block_15:
    temp_f1 = (*( f32 *)(u8 *)&(lbl_80387DE8));
    arg_sp90 = (M2C_FIELD(lbl_80385190, f32 *, 0) * temp_f1) + M2C_FIELD(lbl_8022A498, f32 *, 0);
    arg_sp98 = (M2C_FIELD(lbl_80385190, f32 *, 8) * temp_f1) + M2C_FIELD(lbl_8022A498, f32 *, 8);
    goto block_17;
block_16:
    temp_f1_2 = (*( f32 *)(u8 *)&(lbl_80387DE8));
    arg_sp90 = (M2C_FIELD(lbl_80385190, f32 *, 0) * temp_f1_2) + M2C_FIELD(lbl_8022A498, f32 *, 0);
    arg_sp94 = (M2C_FIELD(lbl_80385190, f32 *, 4) * temp_f1_2) + M2C_FIELD(lbl_8022A498, f32 *, 4);
    arg_sp98 = (M2C_FIELD(lbl_80385190, f32 *, 8) * temp_f1_2) + M2C_FIELD(lbl_8022A498, f32 *, 8);
block_17:
    fn_8015D214((s32) &arg_sp60);
    fn_8016106C((s32) M2C_FIELD(temp_r31, s16 *, 0), 3);
    fn_801621B0((s32) M2C_FIELD(temp_r31, s16 *, 0));
    if (M2C_FIELD(temp_r31, s16 *, 6) & 0x10) {
        goto block_57;
    }
    fn_80177604();
    fn_801775E4();
    return;
block_19:
    if ((u32) lbl_80385DD0 == 0) {
        goto block_57;
    }
    temp_r31_2 = (unsigned char *)(*lbl_80385DD0 + (arg1 * 8));
    fn_80015A30(&arg_sp20);
    arg_sp50 = M2C_FIELD(lbl_8022A498, f32 *, 0xC);
    arg_sp54 = M2C_FIELD(lbl_8022A498, f32 *, 0x10);
    arg_sp58 = M2C_FIELD(lbl_8022A498, f32 *, 0x14);
    temp_r0_2 = M2C_FIELD(temp_r31_2, s16 *, 4);
    if (temp_r0_2 == 1) {
        goto block_25;
    }
    if (temp_r0_2 >= 1) {
        goto block_26;
    }
    if (temp_r0_2 >= 0) {
        goto block_24;
    }
    goto block_26;
block_24:
    temp_f1_3 = (*( f32 *)(u8 *)&(lbl_80387DE8));
    arg_sp50 = (M2C_FIELD(lbl_80385190, f32 *, 0) * temp_f1_3) + M2C_FIELD(lbl_8022A498, f32 *, 0xC);
    arg_sp58 = (M2C_FIELD(lbl_80385190, f32 *, 8) * temp_f1_3) + M2C_FIELD(lbl_8022A498, f32 *, 0x14);
    goto block_26;
block_25:
    temp_f1_4 = (*( f32 *)(u8 *)&(lbl_80387DE8));
    arg_sp50 = (M2C_FIELD(lbl_80385190, f32 *, 0) * temp_f1_4) + M2C_FIELD(lbl_8022A498, f32 *, 0xC);
    arg_sp54 = (M2C_FIELD(lbl_80385190, f32 *, 4) * temp_f1_4) + M2C_FIELD(lbl_8022A498, f32 *, 0x10);
    arg_sp58 = (M2C_FIELD(lbl_80385190, f32 *, 8) * temp_f1_4) + M2C_FIELD(lbl_8022A498, f32 *, 0x14);
block_26:
    fn_8015D214((s32) &arg_sp20);
    fn_8016106C((s32) M2C_FIELD(temp_r31_2, s16 *, 0), 3);
    fn_801621B0((s32) M2C_FIELD(temp_r31_2, s16 *, 0));
    if (M2C_FIELD(temp_r31_2, s16 *, 6) & 0x10) {
        goto block_57;
    }
    fn_80177604();
    fn_801775E4();
    return;
block_28:
    if ((s32) arg1 >= 0x1B) {
        goto block_37;
    }
    if ((s32) arg1 == 0xD) {
        goto block_57;
    }
    if ((s32) arg1 >= 0xD) {
        goto block_35;
    }
    if ((s32) arg1 == 7) {
        goto block_44;
    }
    if ((s32) arg1 < 7) {
        goto block_57;
    }
    if ((s32) arg1 >= 0xB) {
        goto block_46;
    }
    return;
block_35:
    if ((s32) arg1 >= 0x12) {
        goto block_57;
    }
    goto block_46;
block_37:
    if ((s32) arg1 >= 0x27) {
        goto block_41;
    }
    if ((s32) arg1 >= 0x24) {
        goto block_46;
    }
    if ((s32) arg1 >= 0x1D) {
        goto block_57;
    }
    goto block_46;
block_41:
    if ((s32) arg1 >= 0x36) {
        goto block_57;
    }
    if ((s32) arg1 >= 0x34) {
        goto block_46;
    }
    return;
block_44:
    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x153) < 3U) {
        goto block_57;
    }
    fn_8007017C(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)));
    return;
block_46:
    fn_8007017C(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)));
    arg_sp10 = 0;
    arg_sp10 = -0x8000;
    arg_sp14 = 0;
    fn_80014E84((u32) &arg_spA0, (u32) &arg_sp10, 0U, 0U);
    fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_spA0, (*( f32 *)(u8 *)&(lbl_80387DE8)));
    return;
block_47:
    if ((s32) arg1 == 0xB) {
        goto block_57;
    }
    if ((s32) arg1 >= 0xB) {
        goto block_53;
    }
    if ((s32) arg1 == 8) {
        goto block_57;
    }
    if ((s32) arg1 >= 8) {
        goto block_56;
    }
    if ((s32) arg1 >= 7) {
        goto block_55;
    }
    return;
block_53:
    if ((s32) arg1 >= 0xD) {
        goto block_57;
    }
    fn_8006E888(arg1, 0x415U, 0x416U, 1U);
    return;
block_55:
    fn_8006F414(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)), farg1);
    arg_sp10 = 0;
    arg_sp10 = -0x8000;
    arg_sp14 = 0;
    fn_800139B8((s32) &arg_spE0, (s32) &arg_sp10, 0, 0);
    fn_8006F414(lbl_80385DCC, arg1, (u32) &arg_spE0, (*( f32 *)(u8 *)&(lbl_80387DE8)));
    return;
block_56:
    temp_f1_5 = (*( f32 *)(u8 *)&(lbl_80387DEC));
    temp_f2 = __fres((*( f32 *)(u8 *)&(lbl_80387E0C)));
    lbl_80385E74 = temp_f1_5;
    lbl_80385E78 = temp_f1_5;
    temp_f2_2 = (f32) lbl_80385DE4 * temp_f2;
    lbl_80385E70 = (*( f32 *)(u8 *)&(lbl_80387EE4));
    lbl_80385E6E = 0;
    lbl_80385E40 = (u32) fn_8006DFFC;
    lbl_80385E6C = (u16) (s32) temp_f2_2;
    fn_8006F414(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)), temp_f2_2);
block_57:
    return;
}
