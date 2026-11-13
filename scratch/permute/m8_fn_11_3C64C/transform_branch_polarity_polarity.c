#include "types.h"

M2C_UNK fn_11_34440(u8, s16);                       /* extern */
M2C_UNK fn_11_35DFC(void *, s32);                   /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1634;

s32 fn_11_3C64C(s32 arg0, u8 * __restrict arg1, void * __restrict arg2, s32 arg3, void * __restrict arg_sp0, M2C_UNK arg_sp10) {
    u8 *self = arg1;
    s16 *temp_r30;
    s16 *var_r31;
    s16 *var_r4;
    s16 *var_r5;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r3;
    s16 var_ctr;
    s16 var_ctr_2;
    s16 var_ctr_3;
    s32 temp_r4;
    s32 var_r28;
    s32 var_r29;
    s32 var_r3;
    s32 var_r6;
    s32 var_r4_2;

    u8 *sp;
    u32 saved_reg_lr;
    *(sp + (-0x40 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    *((s32 *) &var_r28) = arg3;
    if (!(self == NULL)) {
                return var_r28;
            }
                return -1;
                }
                fn_11_34440(M2C_FIELD(self, u8 *, 0xE), M2C_FIELD(self, s16 *, 0xA));
                temp_r3 = M2C_FIELD(self, s16 *, 2);
                var_r31 = (short *) (self + 0x20);
                var_r4 = var_r31;
                var_r29 = 0;
                var_ctr = temp_r3;
                if (temp_r3 > 0) {
                do {
                temp_r0 = *var_r4;
                if (temp_r0 == 0x14) {
                var_r29 += 1;
                }
                if (temp_r0 == 0x13) {
                var_r29 += 1;
                }
                var_r4 += 0x20;
                var_ctr -= 1;
                } while (var_ctr != 0);
                }
                if (var_r29 == 0) {
                return -1;
                }
                if (var_r29 == 1) {
                var_r28 = 0;
                }
                temp_r30 = var_r31;
                var_r4_2 = 0;
                var_ctr_2 = temp_r3;
                if ((temp_r3 > 0) != 0) {
                loop_13:
                temp_r0_2 = M2C_FIELD(var_r31, s16 *, 0);
                if ((temp_r0_2 == 0x14) || (temp_r0_2 == 0x13)) {
                if (var_r4_2 != var_r28) {
                var_r4_2 += 1;
                goto block_31;
                }
                fn_11_35DFC(arg2, M2C_FIELD(var_r31, s32 *, 0x10));
                fn_8015E8A8(&arg_sp10, arg2, arg0 + 0x80);
                if (M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0))) < lbl_11_rodata_1634) {
                temp_r4 = M2C_FIELD(var_r31, s32 *, 0x1C);
                if (temp_r4 != 0) {
                temp_r0_3 = M2C_FIELD(self, s16 *, 2);
                var_r5 = temp_r30;
                var_r3 = 0;
                var_r6 = 0;
                var_ctr_3 = temp_r0_3;
                if (temp_r0_3 > 0) {
                loop_20:
                if (var_r6 != temp_r4) {
                temp_r0_4 = *var_r5;
                if (temp_r0_4 == 0x14) {
                var_r3 += 1;
                }
                if (temp_r0_4 == 0x13) {
                var_r3 += 1;
                }
                var_r6 += 1;
                var_r5 += 0x20;
                var_ctr_3 -= 1;
                if (var_ctr_3 != 0) {
                goto loop_20;
                }
                }
                }
                if (var_r3 >= var_r29) {
                return -1;
                }
                /* Duplicate return node #33. Try simplifying control flow for better match */
                return var_r3;
                }
                return -1;
        }
block_31:
        var_r31 += 0x20;
        var_ctr_2 -= 1;
        if (!var_ctr_2) {
            goto block_32;
        }
        goto loop_13;
    }
block_32:
    var_r3 = -1;
    return var_r3;
}
