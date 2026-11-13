#include "types.h"

extern const f32 lbl_80387088;

    extern M2C_UNK arg_sp7C;
    extern M2C_UNK arg_sp78;
    extern M2C_UNK arg_sp74;
    extern M2C_UNK arg_sp70;
    extern M2C_UNK arg_sp54;
u32 fn_80024560(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, void *arg_sp0, M2C_UNK arg_sp10, M2C_UNK arg_sp20, s16 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp4C, void *arg_sp50, f32 arg_sp58, f32 arg_sp5C, f32 arg_sp60, f32 arg_sp64, f32 arg_sp68, f32 arg_sp6C) {
    u8 *sp;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    M2C_UNK (*temp_r12)(u32, u32);
    void *temp_r3;
    f32 temp_f1_2;
    u16 temp_r5;
    f32 temp_f1;

    *(sp + (-0xC0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    fn_8015E8A8(&arg_sp10, arg0 + 0x10, arg0 + 4);
    temp_f1 = M2C_BITWISE(f32, fn_80020510(((s32)0), ((s32)0)));
    temp_f1_2 = M2C_BITWISE(f32, fn_80061F84(arg0 + 4, (u32) &arg_sp10, (u32) &arg_sp20, M2C_FIELD(arg0, u32 *, 0), 0x2810U, M2C_FIELD(arg0, f32 *, 0x1C), temp_f1, ((s32)0), ((s32)0), ((s32)0)));
    ((s32)0);
    if (!(temp_f1_2 == lbl_80387088)) {
                return 1U;
            }
                temp_r5 = M2C_FIELD(arg0, u16 *, 0x28);
                arg_sp54 = M2C_FIELD(arg0, u32 *, 0);
                arg_sp58 = M2C_FIELD(arg0, f32 *, 4);
                arg_sp5C = M2C_FIELD(arg0, f32 *, 8);
                arg_sp60 = M2C_FIELD(arg0, f32 *, 0xC);
                arg_sp64 = M2C_FIELD(arg0, f32 *, 0x10);
                arg_sp68 = M2C_FIELD(arg0, f32 *, 0x14);
                arg_sp6C = M2C_FIELD(arg0, f32 *, 0x18);
                arg_sp70 = M2C_FIELD(arg0, f32 *, 0x1C);
                arg_sp74 = M2C_FIELD(arg0, s32 *, 0x20);
                arg_sp78 = M2C_FIELD(arg0, s32 *, 0x24);
                arg_sp7C = temp_r5;
                arg_sp7C = M2C_FIELD(arg0, u8 *, 0x2A);
                fn_8015E8DC(&arg_sp64, &arg_sp10, (s32) temp_r5);
                arg_sp64 += arg_sp58;
                arg_sp68 += arg_sp5C;
                arg_sp6C += arg_sp60;
                }
                if (fn_8002478C(arg0, arg1) == 0) {
                ((s32)0);
                if (temp_f1_2 == lbl_80387088) {
                M2C_FIELD(arg1, void **, 0) = arg_sp50;
                M2C_FIELD(arg1, f32 *, 8) = arg_sp34;
                M2C_FIELD(arg1, f32 *, 0xC) = arg_sp38;
                M2C_FIELD(arg1, f32 *, 0x10) = arg_sp3C;
                M2C_FIELD(arg1, f32 *, 0x14) = arg_sp28;
                M2C_FIELD(arg1, f32 *, 0x18) = arg_sp2C;
                M2C_FIELD(arg1, f32 *, 0x1C) = arg_sp30;
                M2C_FIELD(arg1, f32 *, 4) = (f32) ((temp_f1 - arg_sp4C) / temp_f1);
                M2C_FIELD(arg1, s8 *, 0x20) = (s8) arg_sp24;
                temp_r3 = M2C_FIELD(arg1, void **, 0);
                if ((temp_r3 != NULL) && (M2C_FIELD(temp_r3, u8 *, 5) & 2) && ((u32) (M2C_FIELD(temp_r3, s32 *, 0) + 0x10000) != -1U)) {
                temp_r12 = M2C_FIELD(temp_r3, M2C_UNK (**)(u32, u32), 0xC4);
                if ((temp_r12 != NULL) && ((u16) M2C_FIELD(arg0, u16 *, 0x28) < 0xA8U)) {
                temp_r12(arg0, arg1);
                }
        }
        return 0U;
    }
    return 1U;
}
