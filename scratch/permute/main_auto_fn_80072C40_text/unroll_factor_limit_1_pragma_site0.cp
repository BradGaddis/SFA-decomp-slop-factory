#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003CE84(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" M2C_UNK lbl_803853A0;

extern "C" void fn_80072C40(void) {
    s16 temp_r0;
    s16 temp_r0_2;
    s32 var_r27;
    s32 var_r28;
    s32 var_r29;
    u16 temp_r28;
    u16 temp_r29;
    u32 temp_r27;
    u32 var_r30_2;
    void *temp_r31;
    void *var_r30;

    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 0x15) {
        if ((void *) M2C_FIELD(&lbl_803853A0, void **, 0) != NULL) {
            var_r30 = M2C_FIELD(M2C_FIELD(&lbl_803853A0, void **, 0), void **, 0x18);
            var_r27 = 0;
            temp_r28 = M2C_FIELD(M2C_FIELD(&lbl_803853A0, void **, 0), u16 *, 8);
loop_23:
            if (var_r27 < (s32) temp_r28) {
                temp_r31 = var_r30;
                var_r29 = 0;
                if ((u8) M2C_FIELD(var_r30, u8 *, 4) == 0xC) {
                    temp_r0 = M2C_FIELD(var_r30, s16 *, 0x38);
                    if (temp_r0 != 2) {
                        if (temp_r0 < 2) {

                        } else if (temp_r0 < 4) {
                            temp_r0_2 = M2C_FIELD(var_r30, s16 *, 0x3A);
                            if (temp_r0_2 != 1) {
                                if (temp_r0_2 < 1) {
                                    if (temp_r0_2 < 0) {

                                    } else {
                                        goto block_17;
                                    }
                                } else if (temp_r0_2 < 3) {
block_17:
                                    var_r29 = 1;
                                }
                            }
                        }
                    } else if ((s16) M2C_FIELD(var_r30, s16 *, 0x3A) != 0) {

                    } else {
                        var_r29 = 1;
                    }
                }
                if (var_r29 == 0) {
                    fn_8003CE84((u32) &lbl_802B2900, (u32) temp_r31);
                }
                var_r30 = M2C_FIELD(var_r30, void **, 0x18);
                if (var_r29 == 0) {
                    fn_8003CFD0((u32) &lbl_802B2900, (u32) temp_r31);
                }
                var_r27 += 1;
                goto loop_23;
            }
        }
        if ((void *) M2C_FIELD(&lbl_803853A0, void **, 4) != NULL) {
            var_r30_2 = M2C_FIELD(M2C_FIELD(&lbl_803853A0, void **, 4), u32 *, 0x18);
            temp_r29 = M2C_FIELD(M2C_FIELD(&lbl_803853A0, void **, 4), u16 *, 8);
            var_r28 = 0;
loop_27:
            if (var_r28 < (s32) temp_r29) {
                temp_r27 = var_r30_2;
                fn_8003CE84((u32) &lbl_802B2900, var_r30_2);
                var_r30_2 = M2C_FIELD(var_r30_2, u32 *, 0x18);
                fn_8003CFD0((u32) &lbl_802B2900, temp_r27);
                var_r28 += 1;
                goto loop_27;
            }
        }
    }
}
