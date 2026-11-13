#include "types.h"

__declspec(section ".data") extern f32 lbl_12_rodata_B04;

void fn_12_1B714(u8 * __restrict arg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, void * __restrict arg_sp0, s32 arg_sp10, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48) {
    u8 *self = arg0;
    f32 temp_f1;
    f32 temp_f2;
    u8 *temp_r4;

    u8 *sp;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0x60 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    arg_sp10 = (s32) M2C_FIELD(self, u8 *, 0x25B);
    if ((s32) M2C_FIELD(self, u8 *, 0xFE) == 1) {
        fn_800F9FC0((u32) M2C_FIELD(self, u8 *, 0x259), (u32) &arg_sp10, (u32) (self + 0x25C), 2U, 1U, M2C_FIELD(self, f32 *, 0x254), farg1, farg2, farg3, farg4);
        M2C_FIELD(self, u8 *, 0x25B) = (u8) arg_sp10;
        temp_r4 = (unsigned char *) (M2C_FIELD(self, s32 *, 0x260) + (M2C_FIELD(self, u8 *, 0x25B) * 0x44));
        fn_800FA944(&arg_sp40, temp_r4, temp_r4 + 0xC, temp_r4 + 0x18, temp_r4 + 0x24, ((s32)0));
        arg_sp30 = arg_sp40;
        arg_sp34 = arg_sp44;
        arg_sp38 = arg_sp48;
        fn_800131C4(&arg_sp30, &arg_sp30, self + 0x120);
        arg_sp40 = arg_sp30;
        arg_sp44 = arg_sp34;
        arg_sp48 = arg_sp38;
        arg_sp20 = M2C_FIELD(self, f32 *, 0x80);
        arg_sp24 = M2C_FIELD(self, f32 *, 0x84);
        arg_sp28 = M2C_FIELD(self, f32 *, 0x88);
        fn_8015E874(self + 0x80, self + 0x150, &arg_sp40);
        arg_sp20 = M2C_FIELD(self, f32 *, 0x80) - arg_sp20;
        temp_f2 = M2C_FIELD(self, f32 *, 0x84);
        arg_sp24 = temp_f2 - arg_sp24;
        temp_f1 = M2C_FIELD(self, f32 *, 0x88);
        arg_sp28 = temp_f1 - arg_sp28;
        if (M2C_BITWISE(f32, fn_8015ECE4(temp_f1, temp_f2, ((s32)0), ((s32)0))) != lbl_12_rodata_B04) {
            fn_8015E904(&arg_sp20, &arg_sp20);
            fn_80123F20((s32) (self + 0x90), (s32) &arg_sp20);
        }
    }
    fn_8008C92C((u32) (self + 0x80), (u32) (self + 0x230), (u32) (self + 0x248), (u32) (self + 0x220), 0U, 6U, 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
}
