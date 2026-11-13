#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801A4ADC(void *);

extern "C" u32 fn_80199A20(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s32 temp_r0;
    s32 temp_r10;
    s32 temp_r30;
    s32 temp_r4;
    s32 temp_r6;
    s32 var_ctr_2;
    s32 var_ctr_4;
    s32 var_r3_2;
    s32 var_r4;
    s32 var_r8;
    u32 temp_r31;
    u32 var_ctr;
    u32 var_ctr_3;
    u32 var_r3;

    var_r3 = arg0;
    *((s32 *) &temp_r31) = var_r3;
    temp_r30 = M2C_FIELD(var_r3, s32 *, 0x48);
    if ((s32) M2C_FIELD(var_r3, s32 *, 4) == 1) {
        var_r3 = fn_801A4ADC(M2C_FIELD(temp_r31, void **, 8));
        if ((s32) var_r3 == 0) {
            M2C_FIELD(temp_r31, M2C_UNK (**)(s32, s32, s32, s32), 0x78)(M2C_FIELD(temp_r31, s32 *, 0x7C), temp_r31 + 0x68, temp_r31 + 0x6C, temp_r31 + 0x70);
            temp_r4 = M2C_FIELD(temp_r31, s32 *, 0x6C);
            var_r3_2 = M2C_FIELD(temp_r31, s32 *, 0x60) - M2C_FIELD(temp_r31, s32 *, 0x68);
            if (var_r3_2 > temp_r4) {
                var_r3_2 = temp_r4;
            }
            temp_r0 = M2C_FIELD(temp_r31, s32 *, 0x4C);
            if (var_r3_2 > temp_r0) {
                var_r3_2 = temp_r0;
            }
            if ((s8) M2C_FIELD(temp_r31, u8 *, 0xE) == 2) {
                var_r8 = 0;
                if (var_r3_2 > 0) {
                    temp_r10 = var_r3_2 - 8;
                    if (var_r3_2 > 8) {
                        var_ctr = (u32) (temp_r10 + 7) >> 3U;
                        if (temp_r10 > 0) {
                            do {
                                var_r8 += 8;
                                M2C_ERROR(/* unknown instruction: sthbrx $r10, $zero, $r5 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r10, $zero, $r6 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r10, $zero, $r9 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r10, $zero, $r9 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r10, $zero, $r9 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r10, $zero, $r9 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r10, $zero, $r9 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r10, $zero, $r9 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r10, $zero, $r9 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r10, $zero, $r9 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r10, $zero, $r9 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r10, $zero, $r9 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r10, $zero, $r9 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r10, $zero, $r9 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r10, $zero, $r9 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r10, $zero, $r9 */);
                                var_ctr -= 1;
                            } while (var_ctr != 0);
                        }
                    }
                    var_ctr_2 = var_r3_2 - var_r8;
                    if (var_r8 < var_r3_2) {
                        do {
                            M2C_ERROR(/* unknown instruction: sthbrx $r4, $zero, $r6 */);
                            M2C_ERROR(/* unknown instruction: sthbrx $r4, $zero, $r7 */);
                            var_ctr_2 -= 1;
                        } while (var_ctr_2 != 0);
                    }
                }
            } else {
                var_r4 = 0;
                if (var_r3_2 > 0) {
                    temp_r6 = var_r3_2 - 8;
                    if (var_r3_2 > 8) {
                        var_ctr_3 = (u32) (temp_r6 + 7) >> 3U;
                        if (temp_r6 > 0) {
                            do {
                                var_r4 += 8;
                                M2C_ERROR(/* unknown instruction: sthbrx $r6, $zero, $r8 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r6, $zero, $r5 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r6, $zero, $r5 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r6, $zero, $r5 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r6, $zero, $r5 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r6, $zero, $r5 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r6, $zero, $r5 */);
                                M2C_ERROR(/* unknown instruction: sthbrx $r6, $zero, $r5 */);
                                var_ctr_3 -= 1;
                            } while (var_ctr_3 != 0);
                        }
                    }
                    var_ctr_4 = var_r3_2 - var_r4;
                    if (var_r4 < var_r3_2) {
                        do {
                            M2C_ERROR(/* unknown instruction: sthbrx $r4, $zero, $r7 */);
                            var_ctr_4 -= 1;
                        } while (var_ctr_4 != 0);
                    }
                }
            }
            M2C_FIELD(temp_r31, s32 *, 0x90) = var_r3_2;
            var_r3 = (s8) M2C_FIELD(temp_r31, u8 *, 0xE) * (var_r3_2 * 2);
            M2C_FIELD(temp_r31, u32 *, 0x94) = var_r3;
            M2C_FIELD(temp_r31, s32 *, 4) = 2;
        }
    }
    if ((s32) M2C_FIELD(temp_r31, s32 *, 4) == 2) {
        var_r3 = M2C_FIELD(temp_r31, u32 (**)(s32, u32, s32), 0x80)(M2C_FIELD(temp_r31, s32 *, 0x84), M2C_FIELD(temp_r31, u32 *, 0x94), M2C_FIELD(temp_r31, s32 *, 0x90));
        M2C_FIELD(temp_r31, s32 *, 4) = 3;
    }
    return var_r3;
}
