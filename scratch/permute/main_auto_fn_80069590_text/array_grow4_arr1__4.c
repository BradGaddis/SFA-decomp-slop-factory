#include "types.h"
extern f64 lbl_8022A2D0[16];
extern u8 *lbl_80385190;
extern u8 *lbl_80385DD0;
extern u32 lbl_80387DE8;
extern u32 lbl_80387E70;
extern u32 lbl_80387E74;
extern u32 lbl_80387E78;

extern M2C_UNK fn_8008D454(); /* extern */

void fn_80069590(u32 arg0, u32 arg1) {
    u8 sp_frame[68] __attribute__((aligned(16)));
#define arg_sp0 (*(u8* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(M2C_UNK *)(sp_frame + 0x4))
#define arg_sp3C (*(M2C_UNK *)(sp_frame + 0x1C))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f64 *temp_r3;
    f64 *temp_r4;
    s16 temp_r0;
    s32 temp_cr0_eq;
    s32 temp_cr0_lt;
    u8 *temp_r30;

    temp_cr0_eq = (s32) arg0 == 1;
    temp_cr0_lt = (s32) arg0 < 1;
    if (temp_cr0_eq == 0) {
        if (temp_cr0_lt == 0) {

        }
    } else if (temp_cr0_eq == 0) {
        if (temp_cr0_lt == 0) {

        }
    } else if ((s32) arg1 != 3) {
        if ((s32) arg1 < 3) {
            if ((s32) arg1 < 2) {
                return;
            }
            if ((u32) lbl_80385DD0 != 0) {
                temp_r30 = (unsigned char *)(*lbl_80385DD0 + (arg1 * 8));
                fn_80015A30(&arg_sp50);
                temp_r3 = lbl_8022A2D0 + 0x200;
                temp_f3 = M2C_FIELD(temp_r3, f32 *, 4);
                temp_f2 = M2C_FIELD(temp_r3, f32 *, 8);
                arg_sp80 = M2C_FIELD(lbl_8022A2D0, f32 *, 0x200);
                arg_sp84 = temp_f3;
                arg_sp88 = temp_f2;
                temp_r0 = M2C_FIELD(temp_r30, s16 *, 4);
                if (temp_r0 != 1) {
                    if (temp_r0 < 1) {
                        if (temp_r0 < 0) {

                        } else {
                            temp_f1 = (*( f32 *)(u8 *)&(lbl_80387DE8));
                            arg_sp80 = (M2C_FIELD(lbl_80385190, f32 *, 0) * temp_f1) + M2C_FIELD(lbl_8022A2D0, f32 *, 0x200);
                            arg_sp88 = (M2C_FIELD(lbl_80385190, f32 *, 8) * temp_f1) + temp_f2;
                        }
                    }
                } else {
                    temp_f1_2 = (*( f32 *)(u8 *)&(lbl_80387DE8));
                    arg_sp80 = (M2C_FIELD(lbl_80385190, f32 *, 0) * temp_f1_2) + M2C_FIELD(lbl_8022A2D0, f32 *, 0x200);
                    arg_sp84 = (M2C_FIELD(lbl_80385190, f32 *, 4) * temp_f1_2) + temp_f3;
                    arg_sp88 = (M2C_FIELD(lbl_80385190, f32 *, 8) * temp_f1_2) + temp_f2;
                }
                fn_8015D214((s32) &arg_sp50);
                fn_8016106C((s32) M2C_FIELD(temp_r30, s16 *, 0), 3);
                fn_801621B0((s32) M2C_FIELD(temp_r30, s16 *, 0));
                if (!(M2C_FIELD(temp_r30, s16 *, 6) & 0x10)) {
                    fn_80177604();
                    fn_801775E4();
                }
            }
        } else if ((s32) arg1 < 5) {
            if ((u32) lbl_80385DD0 != 0) {
                temp_r4 = lbl_8022A2D0 + 0x240;
                temp_f3_2 = (*( f32 *)(u8 *)&(lbl_80387DE8));
                arg_sp18 = (M2C_FIELD(lbl_80385190, f32 *, 0) * temp_f3_2) + M2C_FIELD(lbl_8022A2D0, f32 *, 0x240);
                temp_f2_2 = M2C_FIELD(lbl_80385190, f32 *, 4);
                arg_sp1C = (temp_f2_2 * temp_f3_2) + M2C_FIELD(temp_r4, f32 *, 4);
                temp_f1_3 = M2C_FIELD(lbl_80385190, f32 *, 8);
                arg_sp20 = (temp_f1_3 * temp_f3_2) + M2C_FIELD(temp_r4, f32 *, 8);
                fn_8008D454(&arg_sp10, temp_r4, lbl_80385190, temp_f1_3, temp_f2_2, temp_f3_2);
                fn_8001295C((s32) &arg_sp24, (s32) &arg_sp10, 0);
                fn_80095C00((u32) &arg_sp18, (u32) (lbl_8022A2D0 + 0x220), (u32) &arg_sp3C, (u32) (lbl_8022A2D0 + 0x230), (*( f32 *)(u8 *)&(lbl_80387E70)), (*( f32 *)(u8 *)&(lbl_80387E74)), (*( f32 *)(u8 *)&(lbl_80387E78)), (*( f32 *)(u8 *)&(lbl_80387DE8)));
            }
        }
    }
}
