#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK fn_801F042C(...);
__declspec(section ".data") extern M2C_UNK lbl_8021C8A0;
__declspec(section ".data") extern M2C_UNK lbl_80298498;
__declspec(section ".data") extern M2C_UNK lbl_802984B4;

    extern M2C_UNK fn_801EFAB4;
extern "C" u32 fn_801EF850(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u16 s0;
    M2C_UNK *sp8;
    s32 temp_r0;
    s32 temp_r11;
    s32 temp_r12;
    s32 temp_r31;
    s32 var_ctr;
    s32 var_r4;
    s32 var_r5;
    s32 var_r8;
    s32 var_r8_3;
    u32 var_r3;
    u8 **temp_r9;
    u8 *temp_r4_2;
    u8 *var_r10;
    u8 *var_r10_2;
    u8 *var_r10_3;
    u8 *var_r11;
    u8 *var_r11_2;
    u8 *var_r8_2;
    u8 *var_r9;
    u8 *var_r9_2;
    u8 temp_r10;
    u8 temp_r12_2;
    u8 temp_r12_3;
    u8 temp_r31_2;
    void *temp_r11_2;
    void *temp_r4;
    u8 *var_r12;
    u8 *var_r5_2;

    if (arg0 == 0) {
        return 0U;
    }
    temp_r4 = (void *) (M2C_FIELD(arg0 + arg1, M2C_UNK *, 0));
    temp_r11_2 = M2C_FIELD(temp_r4, void **, 0);
    if (temp_r11_2 != NULL) {
        temp_r0 = M2C_FIELD(temp_r4, s32 *, 4);
        var_r3 = arg0 + temp_r0;
        if (arg2 != 0) {
            temp_r4_2 = (unsigned char *) (M2C_FIELD(arg2, M2C_UNK *, 0));
            var_r9 = M2C_FIELD(temp_r11_2, u8 **, 0);
            var_r10 = temp_r4_2;
loop_8:
            temp_r12_2 = *var_r9;
            if ((s8) temp_r12_2 != (s8) *var_r10) {
                var_r5 = *var_r9 - *var_r10;
            } else if ((s8) !temp_r12_2) {
                var_r5 = 0;
            } else {
                var_r9 += 1;
                var_r10 += 1;
                goto loop_8;
            }
            if (var_r5 == 0) {
                return var_r3;
            }
            var_r5_2 = (unsigned char *) (M2C_FIELD(temp_r11_2, void **, 4));
            if (var_r5_2 != NULL) {
loop_45:
                temp_r9 = M2C_FIELD(var_r5_2, u8 ***, 0);
                if (temp_r9 == NULL) {
                    goto block_46;
                }
                temp_r12 = M2C_FIELD(var_r5_2, s32 *, 4);
                if (temp_r12 & 0x80000000) {
                    temp_r31 = M2C_FIELD(var_r5_2, s32 *, 8);
                    if ((temp_r0 + (temp_r12 & 0x7FFFFFFF)) == 0) {
                        var_r10_2 = *temp_r9;
                        var_r11 = temp_r4_2;
loop_20:
                        temp_r12_3 = *var_r10_2;
                        if ((s8) temp_r12_3 != (s8) *var_r11) {
                            var_r8 = *var_r10_2 - *var_r11;
                        } else if ((s8) !temp_r12_3) {
                            var_r8 = 0;
                        } else {
                            var_r10_2 += 1;
                            var_r11 += 1;
                            goto loop_20;
                        }
                        if (var_r8 == 0) {
                            var_r12 = var_r5_2 + 0xC;
                            var_ctr = temp_r31;
                            if (temp_r31 > 0) {
loop_24:
                                temp_r11 = M2C_FIELD(var_r12, s32 *, 4);
                                if ((temp_r0 + temp_r11) == 0) {
                                    var_r9_2 = (unsigned char *) (M2C_FIELD(arg3, M2C_UNK *, 0));
                                    var_r8_2 = *M2C_FIELD(var_r12, u8 ***, 0);
loop_29:
                                    temp_r10 = *var_r8_2;
                                    if ((s8) temp_r10 != (s8) *var_r9_2) {
                                        var_r4 = *var_r8_2 - *var_r9_2;
                                    } else if ((s8) !temp_r10) {
                                        var_r4 = 0;
                                    } else {
                                        var_r8_2 += 1;
                                        var_r9_2 += 1;
                                        goto loop_29;
                                    }
                                    if (var_r4 == 0) {
                                        return var_r3 + temp_r11;
                                    }
                                    goto block_33;
                                }
block_33:
                                var_r12 += 8;
                                var_ctr -= 1;
                                if (var_ctr == 0) {
                                    goto block_46;
                                }
                                goto loop_24;
                            }
                            goto block_46;
                        }
                        goto block_35;
                    }
block_35:
                    var_r5_2 = var_r5_2 + 0xC + ((temp_r31 - 1) * 8);
                    goto block_44;
                }
                var_r10_3 = *temp_r9;
                var_r11_2 = temp_r4_2;
loop_40:
                temp_r31_2 = *var_r10_3;
                if ((s8) temp_r31_2 != (s8) *var_r11_2) {
                    var_r8_3 = *var_r10_3 - *var_r11_2;
                } else if ((s8) temp_r31_2 == 0) {
                    var_r8_3 = 0;
                } else {
                    var_r10_3 += 1;
                    var_r11_2 += 1;
                    goto loop_40;
                }
                if (var_r8_3 == 0) {
                    return var_r3 + temp_r12;
                }
block_44:
                var_r5_2 += 8;
                goto loop_45;
            }
            goto block_46;
        }
        /* Duplicate return node #49. Try simplifying control flow for better match */
        return var_r3;
    }
block_46:
    if ((s16) arg4 != 0) {
        sp8 = &lbl_80298498;
        sp8 = &lbl_802984B4;
        fn_801F042C(&lbl_8021C8A0, &sp8, fn_801EFAB4);
    }
    var_r3 = 0;
    return var_r3;
}
