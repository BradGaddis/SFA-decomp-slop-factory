#include "types.h"

extern M2C_UNK fn_8008D454(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022A2D0;
extern void *lbl_80385190;
extern s32 *lbl_80385DD0;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387E14;
extern f32 lbl_80387E60;
extern f32 lbl_80387E64;
extern const f32 lbl_80387E68;
extern const f32 lbl_80387E6C;

void fn_8006900C(u32 arg0, u32 arg1) {
    u8 sp_frame[208] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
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

    f32 temp_f1;
    f32 temp_f2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    u8 *temp_r30;
    u8 *temp_r30_2;
    u8 *temp_r30_3;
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
        goto block_48;
    }
    return;
block_3:
    if ((s32) arg1 == 4) {
        goto block_10;
    }
    if ((s32) arg1 >= 4) {
        goto block_8;
    }
    if ((s32) arg1 == 2) {
        goto block_36;
    }
    if ((s32) arg1 >= 2) {
    goto block_46;
    }
    return;
block_8:
    if ((s32) arg1 >= 6) {
        goto block_48;
    }
    goto block_22;
block_10:
    if ((s32 *) lbl_80385DD0 == NULL) {
        goto block_48;
    }
    temp_r30 = (unsigned char *) (*lbl_80385DD0 + (arg1 * 8));
    if (((u8 *)&lbl_8022A2D0 + 0x2D0) == NULL) {
        goto block_13;
    }
    fn_80014E84((u32) &arg_spE0, (u32) ((u8 *)&lbl_8022A2D0 + 0x2D0), 0U, (u32) ((u8 *)&lbl_8022A2D0 + 0x2AC));
    goto block_14;
block_13:
    fn_80015A30(&arg_spE0);
    temp_r3 = (u8 *)&lbl_8022A2D0 + 0x2AC;
    arg_sp110 = M2C_FIELD(&lbl_8022A2D0, f32 *, 0x2AC);
    arg_sp114 = M2C_FIELD(temp_r3, f32 *, 4);
    arg_sp118 = M2C_FIELD(temp_r3, f32 *, 8);
block_14:
    temp_r0 = M2C_FIELD(temp_r30, s16 *, 4);
    if (temp_r0 == 1) {
        goto block_19;
    }
    if (temp_r0 >= 1) {
        goto block_20;
    }
    keep the source, add -opt nocse so 0 is reloaded per chain {
        goto block_18;
    }
    goto block_20;
block_18:
    arg_sp110 += M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387E14;
    arg_sp118 += M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387E14;
    goto block_20;
block_19:
    arg_sp110 += M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387E14;
    arg_sp114 += M2C_FIELD(lbl_80385190, f32 *, 4) * lbl_80387E14;
    arg_sp118 += M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387E14;
block_20:
    fn_8015D214((s32) &arg_spE0);
    fn_8016106C((s32) M2C_FIELD(temp_r30, s16 *, 0), 3);
    fn_801621B0((s32) M2C_FIELD(temp_r30, s16 *, 0), ((s32)0));
    if (M2C_FIELD(temp_r30, s16 *, 6) & 0x10) {
        goto block_48;
    }
    fn_80177604();
    fn_801775E4();
    return;
block_22:
    if ((s32 *) ((lbl_80385DD0 == 0))) {
        goto block_48;
    }
    temp_r4 = (u8 *)&lbl_8022A2D0 + 0x2AC;
    arg_sp18 = (M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387E14) + M2C_FIELD(&lbl_8022A2D0, f32 *, 0x2AC);
    temp_f2 = M2C_FIELD(lbl_80385190, f32 *, 4);
    arg_sp1C = (temp_f2 * lbl_80387E14) + M2C_FIELD(temp_r4, f32 *, 4);
  arg_sp20 = (temp_f1 * lbl_80387E14) + M2C_FIELD(temp_r4, f32 *, 8);
     temp_f1 = M2C_FIELD(lbl_80385190, f32 *, 8);
    fn_8008D454(&arg_sp10, temp_r4, lbl_80385190, temp_f1, temp_f2, lbl_80387E14);
    fn_8001295C((s32) &arg_spB0, (s32) &arg_sp10, 0);
    fn_80095C00((u32) &arg_sp18, (u32) ((u8 *)&lbl_8022A2D0 + 0x2F0), (u32) &arg_spC8, (u32) ((u8 *)&lbl_8022A2D0 + 0x300), lbl_80387E60, lbl_80387E64, lbl_80387E68, lbl_80387E14, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return;
block_24:
    if ((s32 *) !lbl_80385DD0) {
        goto block_48;
    }
    temp_r5 = (u8 *)&lbl_8022A2D0 + 0x2D0 + 6;
    temp_r30_2 = (unsigned char *) (*lbl_80385DD0 + (arg1 * 8));
    if ((temp_r5 == 0)) {
        goto block_27;
    }
    fn_80014E84((u32) &arg_sp70, (u32) temp_r5, 0U, (u32) ((u8 *)&lbl_8022A2D0 + 0x2AC + 0xC));
    goto block_28;
block_27:
    fn_80015A30(&arg_sp70);
    temp_r3_2 = (u8 *)&lbl_8022A2D0 + 0x2AC;
    arg_spA0 = M2C_FIELD(temp_r3_2, f32 *, 0xC);
    arg_spA4 = M2C_FIELD(temp_r3_2, f32 *, 0x10);
    arg_spA8 = M2C_FIELD(temp_r3_2, f32 *, 0x14);
block_28:
    temp_r0_2 = M2C_FIELD(temp_r30_2, s16 *, 4);
    if (temp_r0_2 == 1) {
        goto block_33;
    }
    if ((temp_r0_2 >= 1) != 0) {
        goto block_34;
    }
    if (temp_r0_2 >= 0) {
        goto block_32;
    }
    goto block_34;
block_32:
    arg_spA0 += M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387E6C;
    arg_spA8 += M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387E6C;
    goto block_34;
block_33:
    arg_spA0 += M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387E6C;
    arg_spA4 += M2C_FIELD(lbl_80385190, f32 *, 4) * lbl_80387E6C;
    arg_spA8 += M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387E6C;
block_34:
    fn_8015D214((s32) &arg_sp70);
    fn_8016106C((s32) M2C_FIELD(temp_r30_2, s16 *, 0), 3);
    fn_801621B0((s32) M2C_FIELD(temp_r30_2, s16 *, 0), ((s32)0));
    if (M2C_FIELD(temp_r30_2, s16 *, 6) & 0x10) {
        goto block_48;
    }
    fn_80177604();
    fn_801775E4();
    return;
block_36:
    if ((s32 *) !lbl_80385DD0) {
        goto block_48;
    }
    temp_r5_2 = (u8 *)&lbl_8022A2D0 + 0x2D0 + 0xC;
    temp_r30_3 = (unsigned char *) (lbl_80385DD0[0] + (arg1 * 8));
    if (!temp_r5_2) {
        goto block_39;
    }
    fn_80014E84((u32) &arg_sp30, (u32) temp_r5_2, 0U, (u32) ((u8 *)&lbl_8022A2D0 + 0x2AC + 0x18));
    goto block_40;
block_39:
    fn_80015A30(&arg_sp30);
    temp_r3_3 = (u8 *)&lbl_8022A2D0 + 0x2AC;
    arg_sp60 = M2C_FIELD(temp_r3_3, f32 *, 0x18);
    arg_sp64 = M2C_FIELD(temp_r3_3, f32 *, 0x1C);
    arg_sp68 = M2C_FIELD(temp_r3_3, f32 *, 0x20);
block_40:
    temp_r0_3 = M2C_FIELD(temp_r30_3, s16 *, 4);
    if (temp_r0_3 == 1) {
        goto block_45;
    }
    if (temp_r0_3 >= 1) {
        goto block_46;
    }
    if (temp_r0_3 >= 0) {
        goto block_44;
    }
        goto block_24;
block_44:
    arg_sp60 += M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387DE8;
    arg_sp68 += M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387DE8;
    goto block_46;
block_45:
    arg_sp60 += M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387DE8;
    arg_sp64 += M2C_FIELD(lbl_80385190, f32 *, 4) * lbl_80387DE8;
    arg_sp68 += M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387DE8;
block_46:
    fn_8015D214((s32) &arg_sp30);
    fn_8016106C((s32) M2C_FIELD(temp_r30_3, s16 *, 0), 3);
    fn_801621B0((s32) M2C_FIELD(temp_r30_3, s16 *, 0), ((s32)0));
    if (M2C_FIELD(temp_r30_3, s16 *, 6) & 0x10) {
        goto block_48;
    }
    fn_80177604();
    fn_801775E4();
block_48:
    return;
}
