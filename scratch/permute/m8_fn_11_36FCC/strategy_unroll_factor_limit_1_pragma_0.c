#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_11_3E04C(void *, s16, s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK fn_11_3E3BC();                              /* extern */
M2C_UNK fn_11_3E3D4(f32);                           /* extern */

    extern M2C_UNK arg_sp20;
    extern M2C_UNK arg_sp1C;
    extern M2C_UNK arg_sp14;
void fn_11_36FCC(u8 * __restrict arg0, void * __restrict arg_sp0, s16 arg_sp10, f32 arg_sp18, M2C_UNK arg_sp30, M2C_UNK arg_sp70) {
    u8 *self = arg0;
    s32 var_r31;
    u8 *var_r30;

    u8 *sp;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0xC0 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0xC) = (s32) saved_reg_r29;
    var_r30 = self + 0x144;
    if ((s16) M2C_FIELD(self, s16 *, 0x126) != 0) {
        arg_sp10 = (s16) M2C_FIELD(self, s32 *, 0x90);
        arg_sp10 = (s16) M2C_FIELD(self, s32 *, 0x94);
        arg_sp14 = (s16) M2C_FIELD(self, s32 *, 0x98);
        fn_80014E84((u32) &arg_sp30, (u32) &arg_sp10, (u32) M2C_FIELD(self, u8 *, 0xAC), (u32) (self + 0x80));
        var_r31 = 0;
loop_3:
        if (var_r31 < (s16) M2C_FIELD(self, s16 *, 0x126)) {
            arg_sp10 = M2C_FIELD(var_r30, s16 *, 0x10);
            arg_sp10 = M2C_FIELD(var_r30, s16 *, 0x12);
            arg_sp14 = M2C_FIELD(var_r30, s16 *, 0x14);
            arg_sp18 = M2C_FIELD(var_r30, f32 *, 4);
            arg_sp1C = M2C_FIELD(var_r30, f32 *, 8);
            arg_sp20 = M2C_FIELD(var_r30, f32 *, 0xC);
            fn_800148BC(M2C_BITWISE(f32, fn_80014E84((u32) &arg_sp70, (u32) &arg_sp10, (u32) M2C_FIELD(self, u8 *, 0xAC), (u32) &arg_sp18)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015D214((s32) &arg_sp70);
            fn_801621B0(M2C_FIELD(var_r30, s32 *, 0), ((s32)0));
            var_r31 += 1;
            var_r30 += 0x18;
            goto loop_3;
        }
    }
    if (((u16) M2C_FIELD(self, u16 *, 0x124) != 0) && ((u32) M2C_FIELD(self, u32 *, 0x140) != 0U)) {
        fn_11_3E3D4(M2C_FIELD(self, f32 *, 0x108));
        fn_11_3E3BC();
        fn_11_3E04C(self, M2C_FIELD(self, s16 *, 0x104), M2C_FIELD(self, u32 *, 0x140) + 0x64, 0, 0, 0);
    }
}
