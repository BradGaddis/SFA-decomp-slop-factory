#include "types.h"

extern M2C_UNK fn_8008D454(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022A2D0;
extern void *lbl_80385190;
extern s32 *lbl_80385DD0;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387E14;
extern const f32 lbl_80387E58;
extern f32 lbl_80387E60;
extern const f32 lbl_80387E64;
extern const f32 lbl_80387E68;
extern const f32 lbl_80387E6C;

void fn_80069954(u32 arg0, u32 arg1) {
    u8 sp_frame[260] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp18 (*(s16 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x50))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spB0 (*(M2C_UNK *)(sp_frame + 0x90))
#define arg_spC8 (*(M2C_UNK *)(sp_frame + 0xA8))
#define arg_spE0 (*(M2C_UNK *)(sp_frame + 0xC0))
#define arg_sp110 (*(f32 *)(sp_frame + 0xF0))
#define arg_sp114 (*(f32 *)(sp_frame + 0xF4))
#define arg_sp118 (*(f32 *)(sp_frame + 0xF8))
#define arg_sp120 (*(M2C_UNK *)(sp_frame + 0x100))
#define arg_sp138 (*(f32 *)(sp_frame + 0x118))
#define arg_sp13C (*(f32 *)(sp_frame + 0x11C))
#define arg_sp140 (*(f32 *)(sp_frame + 0x120))
#define arg_sp144 (*(f32 *)(sp_frame + 0x124))
#define arg_sp148 (*(f32 *)(sp_frame + 0x128))
#define arg_sp14C (*(f32 *)(sp_frame + 0x12C))

    f32 temp_f1;
    f32 temp_f2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r30;
    s32 temp_r31;
    u8 *temp_r31_2;
    u8 *temp_r31_3;
    u8 *temp_r31_4;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r4;
    u8 *temp_r5;
    u8 *temp_r5_2;

    if ((s32) arg0 == 1) {
        goto block_3;
    }
    if ((s32) arg0 < 1) {
        goto block_51;
    }
    return;
block_3:
    if ((s32) arg1 == 4) {
        goto block_27;
    }
    if ((s32) arg1 >= 4) {
        goto block_8;
    }
    if ((s32) arg1 == 2) {
        goto block_11;
    }
    if ((s32) arg1 >= 2) {
        goto block_39;
    }
    return;
block_8:
    if ((s32) arg1 == 6) {
        goto block_25;
    }
    if ((s32) arg1 >= 6) {
        goto block_51;
    }
    goto block_13;
block_11:
    if ((s32 *) lbl_80385DD0 == NULL) {
        goto block_51;
    }
    temp_r30 = *lbl_80385DD0;
    temp_r31 = arg1 * 8;
    fn_8008D454(&arg_sp18);
    arg_sp18 += 0x8000;
    fn_800139B8((s32) &arg_sp120, (s32) &arg_sp18, 0, 0);
    arg_sp144 = -((lbl_80387E58 * arg_sp138) - M2C_FIELD(lbl_80385190, f32 *, 0));
    arg_sp148 = -((lbl_80387E58 * arg_sp13C) - M2C_FIELD(lbl_80385190, f32 *, 4));
    arg_sp14C = -((lbl_80387E58 * arg_sp140) - M2C_FIELD(lbl_80385190, f32 *, 8));
    fn_8016106C((s32) M2C_FIELD(temp_r31 + temp_r30, M2C_UNK *, 0), 3);
    fn_80016E6C((s32) M2C_FIELD(temp_r30 + temp_r31, M2C_UNK *, 0), (s32) &arg_sp120);
    return;
block_13:
    if ((s32 *) lbl_80385DD0 == NULL) {
        goto block_51;
    }
    temp_r31_2 = (unsigned char *) (*lbl_80385DD0 + (arg1 * 8));
    if (((u8 *)&lbl_8022A2D0 + 0x2D0) == NULL) {
        goto block_16;
    }
    fn_80014E84((u32) &arg_spE0, (u32) ((u8 *)&lbl_8022A2D0 + 0x2D0), 0U, (u32) ((u8 *)&lbl_8022A2D0 + 0x2AC));
    goto block_17;
block_16:
    fn_80015A30(&arg_spE0);
    temp_r3 = (u8 *)&lbl_8022A2D0 + 0x2AC;
    arg_sp110 = M2C_FIELD(&lbl_8022A2D0, f32 *, 0x2AC);
    arg_sp114 = M2C_FIELD(temp_r3, f32 *, 4);
    arg_sp118 = M2C_FIELD(temp_r3, f32 *, 8);
block_17:
    temp_r0 = M2C_FIELD(temp_r31_2, s16 *, 4);
    if (temp_r0 == 1) {
        goto block_22;
    }
    if (temp_r0 >= 1) {
        goto block_23;
    }
    if (temp_r0 >= 0) {
        goto block_21;
    }
    goto block_23;
block_21:
    arg_sp110 += M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387E14;
    arg_sp118 += M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387E14;
    goto block_23;
block_22:
    arg_sp110 += M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387E14;
    arg_sp114 += M2C_FIELD(lbl_80385190, f32 *, 4) * lbl_80387E14;
    arg_sp118 += M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387E14;
block_23:
    fn_8015D214((s32) &arg_spE0);
    fn_8016106C((s32) M2C_FIELD(temp_r31_2, s16 *, 0), 3);
    fn_801621B0((s32) M2C_FIELD(temp_r31_2, s16 *, 0), ((s32)0));
    if (M2C_FIELD(temp_r31_2, s16 *, 6) & 0x10) {
        goto block_51;
    }
    fn_80177604();
    fn_801775E4();
    return;
block_25:
    if ((s32 *) lbl_80385DD0 == NULL) {
        goto block_51;
    }
    temp_r4 = (u8 *)&lbl_8022A2D0 + 0x2AC;
    arg_sp20 = (M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387E14) + M2C_FIELD(&lbl_8022A2D0, f32 *, 0x2AC);
    temp_f2 = M2C_FIELD(lbl_80385190, f32 *, 4);
    arg_sp24 = (temp_f2 * lbl_80387E14) + M2C_FIELD(temp_r4, f32 *, 4);
    temp_f1 = M2C_FIELD(lbl_80385190, f32 *, 8);
    arg_sp28 = (temp_f1 * lbl_80387E14) + M2C_FIELD(temp_r4, f32 *, 8);
    fn_8008D454(&arg_sp10, temp_r4, lbl_80385190, temp_f1, temp_f2, lbl_80387E14);
    fn_8001295C((s32) &arg_spB0, (s32) &arg_sp10, 0);
    fn_80095C00((u32) &arg_sp20, (u32) ((u8 *)&lbl_8022A2D0 + 0x2F0), (u32) &arg_spC8, (u32) ((u8 *)&lbl_8022A2D0 + 0x300), lbl_80387E60, lbl_80387E64, lbl_80387E68, lbl_80387E14, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return;
block_27:
    if ((s32 *) lbl_80385DD0 == NULL) {
        goto block_51;
    }
    temp_r5 = (u8 *)&lbl_8022A2D0 + 0x2D0 + 6;
    temp_r31_3 = (unsigned char *) (*lbl_80385DD0 + (arg1 * 8));
    if (temp_r5 == NULL) {
        goto block_30;
    }
    fn_80014E84((u32) &arg_sp70, (u32) temp_r5, 0U, (u32) ((u8 *)&lbl_8022A2D0 + 0x2AC + 0xC));
    goto block_31;
block_30:
    fn_80015A30(&arg_sp70);
  arg_spA0 = M2C_FIELD(temp_r3_2, f32 *, 0xC);
     temp_r3_2 = (u8 *)&lbl_8022A2D0 + 0x2AC;
    arg_spA4 = M2C_FIELD(temp_r3_2, f32 *, 0x10);
    arg_spA8 = M2C_FIELD(temp_r3_2, f32 *, 0x14);
block_31:
    temp_r0_2 = M2C_FIELD(temp_r31_3, s16 *, 4);
    if (temp_r0_2 == 1) {
        goto block_36;
    }
    if (temp_r0_2 >= 1) {
        goto block_37;
    }
    if (temp_r0_2 >= 0) {
        goto block_35;
    }
    goto block_37;
block_35:
    arg_spA0 += M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387E6C;
    arg_spA8 += M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387E6C;
    goto block_37;
block_36:
    arg_spA0 += M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387E6C;
    arg_spA4 += M2C_FIELD(lbl_80385190, f32 *, 4) * lbl_80387E6C;
    arg_spA8 += M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387E6C;
block_37:
    fn_8015D214((s32) &arg_sp70);
    fn_8016106C((s32) M2C_FIELD(temp_r31_3, s16 *, 0), 3);
    fn_801621B0((s32) M2C_FIELD(temp_r31_3, s16 *, 0), ((s32)0));
    if (M2C_FIELD(temp_r31_3, s16 *, 6) & 0x10) {
        goto block_51;
    }
    fn_80177604();
    fn_801775E4();
    return;
block_39:
    if ((s32 *) lbl_80385DD0 == NULL) {
        goto block_51;
    }
    temp_r5_2 = (u8 *)&lbl_8022A2D0 + 0x2D0 + 0xC;
    temp_r31_4 = (unsigned char *) (*lbl_80385DD0 + (arg1 * 8));
    if (temp_r5_2 == NULL) {
        goto block_42;
    }
    fn_80014E84((u32) &arg_sp30, (u32) temp_r5_2, 0U, (u32) ((u8 *)&lbl_8022A2D0 + 0x2AC + 0x18));
    goto block_43;
block_42:
    fn_80015A30(&arg_sp30);
  arg_sp60 = M2C_FIELD(temp_r3_3, f32 *, 0x18);
     temp_r3_3 = (u8 *)&lbl_8022A2D0 + 0x2AC;
    arg_sp64 = M2C_FIELD(temp_r3_3, f32 *, 0x1C);
    arg_sp68 = M2C_FIELD(temp_r3_3, f32 *, 0x20);
block_43:
    temp_r0_3 = M2C_FIELD(temp_r31_4, s16 *, 4);
    if (temp_r0_3 == 1) {
        goto block_48;
    }
    if (temp_r0_3 >= 1) {
        goto block_49;
    }
    keep the source, add -opt nocse so 0 is reloaded per chain {
        goto block_47;
    }
    goto block_49;
block_47:
    arg_sp60 += M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387DE8;
    arg_sp68 += M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387DE8;
    goto block_49;
block_48:
    arg_sp60 += M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387DE8;
    arg_sp64 += M2C_FIELD(lbl_80385190, f32 *, 4) * lbl_80387DE8;
    arg_sp68 += M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387DE8;
block_49:
    fn_8015D214((s32) &arg_sp30);
    fn_8016106C((s32) M2C_FIELD(temp_r31_4, s16 *, 0), 3);
    fn_801621B0((s32) M2C_FIELD(temp_r31_4, s16 *, 0), ((s32)0));
    if (M2C_FIELD(temp_r31_4, s16 *, 6) & 0x10) {
        goto block_51;
    }
    fn_80177604();
    fn_801775E4();
block_51:
    return;
}
