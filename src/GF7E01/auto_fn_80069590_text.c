#include "types.h"

extern void fn_80015A30();
extern void fn_8015D214();
extern void fn_8016106C();
extern void fn_801621B0();
extern void fn_80177604();
extern void fn_801775E4();
extern void fn_8008D454();
extern void fn_8001295C();
extern void fn_80095C00();
__declspec(section ".data") extern M2C_UNK lbl_8022A2D0;
extern u8 **lbl_80385DD0;
extern u8 *lbl_80385190;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387E5C;
extern const f32 lbl_80387E70;
extern const f32 lbl_80387E74;
extern const f32 lbl_80387E78;

void fn_80069590(u32 arg0, u32 arg1) {
    u8 sp_frame[128] __attribute__((aligned(16)));
#define arg_sp10 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp18 (*(f32 *)(sp_frame + 0x8))
#define arg_sp1C (*(f32 *)(sp_frame + 0xC))
#define arg_sp20 (*(f32 *)(sp_frame + 0x10))
#define arg_sp24 (*(M2C_UNK *)(sp_frame + 0x14))
#define arg_sp3C (*(M2C_UNK *)(sp_frame + 0x2C))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp80 (*(f32 *)(sp_frame + 0x70))
#define arg_sp84 (*(f32 *)(sp_frame + 0x74))
#define arg_sp88 (*(f32 *)(sp_frame + 0x78))

    u8 *table;
    s16 temp_r0;
    u8 *temp_r30;
    u8 *temp_r3;
    u8 *temp_r4;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f4;

    table = (u8 *)&lbl_8022A2D0;
    switch ((s32) arg0) {
    case 1:
        switch ((s32) arg0) {
        case 1:
            switch ((s32) arg1) {
            case 2:
                if (lbl_80385DD0 != (u8 **) 0) {
                    temp_r30 = (u8 *)*lbl_80385DD0 + (arg1 * 8);
                    fn_80015A30(&arg_sp50);
                    temp_r3 = table + 0x200;
                    temp_f4 = M2C_FIELD(table, f32 *, 0x200);
                    temp_f3 = M2C_FIELD(temp_r3, f32 *, 4);
                    temp_f2 = M2C_FIELD(temp_r3, f32 *, 8);
                    arg_sp80 = temp_f4;
                    arg_sp84 = temp_f3;
                    arg_sp88 = temp_f2;
                    temp_r0 = M2C_FIELD(temp_r30, s16 *, 4);
                    if (temp_r0 != 1) {
                        if (temp_r0 < 1) {
                            if (temp_r0 >= 0) {
                                arg_sp80 = (M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387DE8) + M2C_FIELD(table, f32 *, 0x200);
                                arg_sp88 = (M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387DE8) + temp_f2;
                            }
                        }
                    } else {
                        arg_sp80 = (M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387DE8) + M2C_FIELD(table, f32 *, 0x200);
                        arg_sp84 = (M2C_FIELD(lbl_80385190, f32 *, 4) * lbl_80387DE8) + temp_f3;
                        arg_sp88 = (M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387DE8) + temp_f2;
                    }
                    fn_8015D214(&arg_sp50);
                    fn_8016106C(M2C_FIELD(temp_r30, s16 *, 0), 3);
                    fn_801621B0(M2C_FIELD(temp_r30, s16 *, 0), lbl_80387E5C);
                    if (!(M2C_FIELD(temp_r30, s16 *, 6) & 0x10)) {
                        fn_80177604();
                        fn_801775E4();
                    }
                }
                break;
            case 4:
                if (lbl_80385DD0 != (u8 **) 0) {
                    temp_r4 = table + 0x240;
                    arg_sp18 = (M2C_FIELD(table, f32 *, 0x240) + (M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387DE8));
                    temp_f2_2 = M2C_FIELD(lbl_80385190, f32 *, 4);
                    arg_sp1C = (M2C_FIELD(temp_r4, f32 *, 4) + (temp_f2_2 * lbl_80387DE8));
                    temp_f1 = M2C_FIELD(lbl_80385190, f32 *, 8);
                    arg_sp20 = (M2C_FIELD(temp_r4, f32 *, 8) + (temp_f1 * lbl_80387DE8));
                    fn_8008D454(&arg_sp10);
                    fn_8001295C(&arg_sp24, &arg_sp10, 0);
                    fn_80095C00(&arg_sp18, table + 0x220, &arg_sp3C, table + 0x230, lbl_80387E70, lbl_80387E74, lbl_80387E78, lbl_80387DE8);
                }
                break;
            }
            break;
        }
        break;
    case 0:
        break;
    }
}
