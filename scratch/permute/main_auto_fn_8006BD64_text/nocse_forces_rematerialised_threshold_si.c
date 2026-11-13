#include "types.h"

extern M2C_UNK fn_8008D454(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022A2D0;
extern void *lbl_80385190;
extern u32 lbl_80385DCC;
extern s32 *lbl_80385DD0;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387E58;
extern f32 lbl_80387E70;
extern f32 lbl_80387E74;
extern const f32 lbl_80387E78;

void fn_8006BD64(u32 arg0, u32 arg1) {
    u8 sp_frame[192] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp18 (*(s16 *)(sp_frame - 0x8))
#define arg_sp20 (*(s16 *)(sp_frame + 0x0))
#define arg_sp24 (*(u16 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(M2C_UNK *)(sp_frame + 0x14))
#define arg_sp4C (*(M2C_UNK *)(sp_frame + 0x2C))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))
#define arg_sp94 (*(f32 *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_spA0 (*(M2C_UNK *)(sp_frame + 0x80))
#define arg_spB8 (*(f32 *)(sp_frame + 0x98))
#define arg_spBC (*(f32 *)(sp_frame + 0x9C))
#define arg_spC0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spC8 (*(f32 *)(sp_frame + 0xA8))
#define arg_spCC (*(f32 *)(sp_frame + 0xAC))
#define arg_spD0 (*(M2C_UNK *)(sp_frame + 0xB0))

    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    s32 temp_r0;
    s32 temp_r30;
    s32 temp_r31;
    u8 *temp_r31_2;
    u8 *temp_r3;
    u8 *temp_r4;

    if ((s32) arg0 == 2) {
        goto block_25;
    }
    if ((s32) arg0 >= 2) {
        goto block_30;
    }
    if ((s32) arg0 >= 1) {
        goto block_5;
    }
    return;
block_5:
    if ((s32) arg1 == 5) {
        goto block_30;
    }
    if ((s32) arg1 >= 5) {
        goto block_10;
    }
    if ((s32) arg1 == 3) {
        goto block_12;
    }
    if ((s32) arg1 >= 3) {
        goto block_14;
    }
    return;
block_10:
    if ((s32) arg1 >= 7) {
        goto block_30;
    }
    goto block_23;
block_12:
    if ((s32 *) lbl_80385DD0 == NULL) {
        goto block_30;
    }
    temp_r30 = *lbl_80385DD0;
    temp_r31 = arg1 * 8;
    fn_8008D454(&arg_sp18);
    arg_sp18 += 0x8000;
    fn_800139B8((s32) &arg_spA0, (s32) &arg_sp18, 0, 0);
    arg_spC4 = -((lbl_80387E58 * arg_spB8) - M2C_FIELD(lbl_80385190, f32 *, 0));
    arg_spC8 = -((lbl_80387E58 * arg_spBC) - M2C_FIELD(lbl_80385190, f32 *, 4));
    arg_spCC = -((lbl_80387E58 * arg_spC0) - M2C_FIELD(lbl_80385190, f32 *, 8));
    fn_8016106C((s32) M2C_FIELD(temp_r31 + temp_r30, M2C_UNK *, 0), 3);
    fn_80016E6C((s32) M2C_FIELD(temp_r30 + temp_r31, M2C_UNK *, 0), (s32) &arg_spA0);
    return;
block_14:
    if ((s32 *) lbl_80385DD0 == NULL) {
        goto block_30;
    }
    temp_r31_2 = (unsigned char *) (*lbl_80385DD0 + (arg1 * 8));
    fn_80015A30(&arg_sp60);
    temp_r3 = (u8 *)&lbl_8022A2D0 + 0x200;
    temp_f3 = M2C_FIELD(temp_r3, f32 *, 4);
    temp_f2 = M2C_FIELD(temp_r3, f32 *, 8);
    arg_sp90 = M2C_FIELD(&lbl_8022A2D0, f32 *, 0x200);
    arg_sp94 = temp_f3;
    arg_sp98 = temp_f2;
    temp_r0 = M2C_FIELD(temp_r31_2, s16 *, 4);
    if (temp_r0 == 1) {
        goto block_20;
    }
    keep the source, add -opt nocse so 1 is reloaded per chain {
        goto block_21;
    }
    if (0 <= temp_r0) {
        goto block_19;
    }
    goto block_21;
block_19:
    arg_sp90 = (M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387DE8) + M2C_FIELD(&lbl_8022A2D0, f32 *, 0x200);
    arg_sp98 = (M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387DE8) + temp_f2;
    goto block_21;
block_20:
    arg_sp90 = (M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387DE8) + M2C_FIELD(&lbl_8022A2D0, f32 *, 0x200);
    arg_sp94 = (M2C_FIELD(lbl_80385190, f32 *, 4) * lbl_80387DE8) + temp_f3;
    arg_sp98 = (M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387DE8) + temp_f2;
block_21:
    fn_8015D214((s32) &arg_sp60);
    fn_8016106C((s32) M2C_FIELD(temp_r31_2, s16 *, 0), 3);
    fn_801621B0((s32) M2C_FIELD(temp_r31_2, s16 *, 0), ((s32)0));
    if (M2C_FIELD(temp_r31_2, s16 *, 6) & 0x10) {
        goto block_30;
    }
    fn_80177604();
    fn_801775E4();
    return;
block_23:
    if ((s32 *) lbl_80385DD0 == NULL) {
        goto block_30;
    }
    temp_r4 = (u8 *)&lbl_8022A2D0 + 0x240;
    arg_sp28 = (M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387DE8) + M2C_FIELD(&lbl_8022A2D0, f32 *, 0x240);
    temp_f2_2 = M2C_FIELD(lbl_80385190, f32 *, 4);
    arg_sp2C = (temp_f2_2 * lbl_80387DE8) + M2C_FIELD(temp_r4, f32 *, 4);
    temp_f1 = M2C_FIELD(lbl_80385190, f32 *, 8);
    arg_sp30 = (temp_f1 * lbl_80387DE8) + M2C_FIELD(temp_r4, f32 *, 8);
    fn_8008D454(&arg_sp10, temp_r4, lbl_80385190, temp_f1, temp_f2_2, lbl_80387DE8);
    fn_8001295C((s32) &arg_sp34, (s32) &arg_sp10, 0);
    fn_80095C00((u32) &arg_sp28, (u32) ((u8 *)&lbl_8022A2D0 + 0x220), (u32) &arg_sp4C, (u32) ((u8 *)&lbl_8022A2D0 + 0x230), lbl_80387E70, lbl_80387E74, lbl_80387E78, lbl_80387DE8, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return;
block_25:
    if ((s32) arg1 >= 0x1B) {
        goto block_28;
    }
    if ((s32) arg1 == 0x18) {
        goto block_29;
    }
    return;
block_28:
    if ((s32) arg1 >= 0x1E) {
        goto block_30;
    }
block_29:
    fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
    arg_sp20 = 0;
    arg_sp20 = -0x8000;
    arg_sp24 = 0;
    fn_80014E84((u32) &arg_spD0, (u32) &arg_sp20, 0U, 0U);
    fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_spD0, lbl_80387DE8);
block_30:
    return;
}
