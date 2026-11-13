#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_11_data_1108;

void fn_11_2BFF4(u8 * __restrict arg0, void * __restrict arg_sp0, M2C_UNK arg_sp10) {
    u8 *self = arg0;
    s32 var_r25;
    s32 var_r31;
    u8 *temp_r26;
    u8 *var_r28;
    u8 *sp;
    u8 *var_r29_2;
    u8 *var_r30;

    u8 *var_r29;
    u32 saved_reg_lr;
    *(sp + (-0x70 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    temp_r26 = M2C_FIELD(self, void **, 0x10);
    if (temp_r26 != NULL) {
        fn_800159AC(self + 0x40, temp_r26 + 0x40);
        var_r30 = (u8 *)&lbl_11_data_1108 + 0x9C;
        var_r29 = (u8 *)&lbl_11_data_1108 + 0xCC;
        M2C_FIELD(self, f32 *, 0x80) = (f32) M2C_FIELD(temp_r26, f32 *, 0x80);
        var_r25 = 0;
        M2C_FIELD(self, f32 *, 0x84) = (f32) M2C_FIELD(temp_r26, f32 *, 0x84);
        M2C_FIELD(self, f32 *, 0x88) = (f32) M2C_FIELD(temp_r26, f32 *, 0x88);
        M2C_FIELD(self, s32 *, 0x90) = (s32) M2C_FIELD(temp_r26, s32 *, 0x90);
        M2C_FIELD(self, s32 *, 0x94) = (s32) M2C_FIELD(temp_r26, s32 *, 0x94);
        M2C_FIELD(self, s32 *, 0x98) = (s32) M2C_FIELD(temp_r26, s32 *, 0x98);
        do {
            fn_800148BC(M2C_BITWISE(f32, fn_80014E84((u32) &arg_sp10, (u32) var_r29, 4U, (u32) var_r30)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            var_r25 += 1;
            var_r29 += 6;
            var_r30 += 0xC;
        } while (var_r25 < 4);
        var_r28 = (u8 *)&lbl_11_data_1108 + 0xE4;
        var_r29_2 = (u8 *)&lbl_11_data_1108 + 0x114;
        var_r31 = 0;
        do {
            fn_800148BC(M2C_BITWISE(f32, fn_80014E84((u32) &arg_sp10, (u32) var_r29_2, 4U, (u32) var_r28)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            var_r31 += 1;
            var_r29_2 += 6;
            var_r28 += 0xC;
        } while (var_r31 < 4);
    }
}
