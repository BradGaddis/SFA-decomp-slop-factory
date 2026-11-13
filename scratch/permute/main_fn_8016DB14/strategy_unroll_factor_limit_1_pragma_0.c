#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA330;
__declspec(section ".data") extern M2C_UNK lbl_802FA358;
extern u32 lbl_8038593C;
extern s32 lbl_8038696C;
extern u32 lbl_80386974;
extern const f32 lbl_8038ACC8;
extern const f32 lbl_8038ACCC;
extern const f64 lbl_8038ACD0;
extern f32 lbl_8038AD0C;

u32 fn_8016DB14(u32 arg0) {
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f31;
    u32 *var_r30;
    u32 *var_r5;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r3;
    u32 var_r0;
    u32 var_r4;
    void *temp_r3_2;

    spC = lbl_8038ACC8;
    sp8 = lbl_8038AD0C;
    sp10 = lbl_8038ACC8;
    sp14 = lbl_8038ACC8;
    sp18 = lbl_8038ACC8;
    sp1C = lbl_8038ACC8;
    fn_8016E80C(arg0, 1U, M2C_BITWISE(f32, fn_801828EC(1U, (u32) &sp8, 1U, ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0) * 4)), s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0x1E);
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 3);
    fn_80182218(M2C_FIELD(arg0, u32 *, 0), 0U, 0U, 0U, 0x7DU);
    M2C_FIELD(arg0, u8 **, 0x88) = (u8 *) (M2C_FIELD(arg0, u8 **, 0x88) + 0x20);
    M2C_FIELD(arg0, u32 *, 0) = (u32) (M2C_FIELD(arg0, u32 *, 0) + 1);
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x88);
    var_r5 = M2C_FIELD(temp_r3_2, u32 **, 0x14);
    if (var_r5 == NULL) {
        var_r0 = 0U;
    } else {
        var_r4 = M2C_FIELD(temp_r3_2, u32 *, 0x10);
        if (!(var_r4 & 1)) {
            var_r5 = NULL;
        } else {
loop_16:
            temp_r0 = *var_r5;
            if (temp_r0 != 0U) {
                if ((s32) temp_r0 != 2) {
                    if ((s32) temp_r0 < 2) {
                        if ((s32) temp_r0 != 0) {
                            if ((s32) temp_r0 < 0) {

                            } else {
                                var_r5 += 0x18;
                            }
                        } else {
                            var_r5 += 0x18;
                        }
                    } else if ((s32) temp_r0 < 4) {
                        var_r5 += 8;
                    }
                } else {
                    var_r5 += 8;
                }
                goto loop_16;
            }
        }
        if (var_r5 != NULL) {
            M2C_FIELD(var_r5, f32 *, 0xC) = (f32) (M2C_FIELD(var_r5, f32 *, 4) * *((u8 *)&lbl_802FA330 + (M2C_FIELD(var_r5, s32 *, 0x14) * 4)));
            M2C_FIELD(var_r5, f32 *, 0x10) = (f32) (M2C_FIELD(var_r5, f32 *, 8) * *((u8 *)&lbl_802FA358 + (M2C_FIELD(var_r5, s32 *, 0x14) * 4)));
            PSMTXTrans(arg0 + 0x2C, (s32) &lbl_802FA358, (s32) var_r5, ((s32)0));
            goto block_43;
        }
        if (!(var_r4 & 2)) {
            var_r30 = NULL;
        } else {
            var_r30 = M2C_FIELD(temp_r3_2, u32 **, 0x14);
loop_33:
            temp_r0_2 = *var_r30;
            if (temp_r0_2 != 1U) {
                if ((s32) temp_r0_2 != 2) {
                    if ((s32) temp_r0_2 < 2) {
                        if ((s32) temp_r0_2 != 0) {
                            if ((s32) temp_r0_2 < 0) {

                            } else {
                                var_r30 += 0x18;
                            }
                        } else {
                            var_r30 += 0x18;
                        }
                    } else if ((s32) temp_r0_2 < 4) {
                        var_r30 += 8;
                    }
                } else {
                    var_r30 += 8;
                }
                goto loop_33;
            }
        }
        if (var_r30 != NULL) {
            if (((u32) lbl_8038593C != 0U) && ((u32) M2C_FIELD(var_r30, u32 *, 0x14) != (u32) lbl_80386974)) {
                M2C_FIELD(var_r30, u32 *, 0x14) = (u32) lbl_80386974;
                temp_f31 = M2C_FIELD(var_r30, f32 *, 4);
                M2C_FIELD(var_r30, f32 *, 0xC) = (f32) ((f32) (lbl_80386974 % fn_801EFB1C(temp_f31, ((s32)0))) / temp_f31);
                if (M2C_FIELD(var_r30, f32 *, 4) < lbl_8038ACC8) {
                    M2C_FIELD(var_r30, f32 *, 0xC) = (f32) (lbl_8038ACCC + M2C_FIELD(var_r30, f32 *, 0xC));
                }
                var_r4 = lbl_80386974;
                M2C_FIELD(var_r30, f32 *, 0x10) = (f32) ((f32) (lbl_80386974 % fn_801EFB1C(fabs(M2C_FIELD(var_r30, f32 *, 8)), (f32) lbl_8038ACD0)) / M2C_FIELD(var_r30, f32 *, 8));
                if (M2C_FIELD(var_r30, f32 *, 8) < lbl_8038ACC8) {
                    M2C_FIELD(var_r30, f32 *, 0x10) = (f32) (lbl_8038ACCC + M2C_FIELD(var_r30, f32 *, 0x10));
                }
            }
            PSMTXTrans(arg0 + 0x2C, (s32) var_r4, ((s32)0), ((s32)0));
block_43:
            var_r0 = 1U;
        } else {
            var_r0 = 0U;
        }
    }
    if (var_r0 != 0U) {
        fn_80187990(arg0 + 0x2C, M2C_FIELD(arg0, s32 *, 0x24) + 0x40, 0U, ((s32)0));
        M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0) * 4)), s32 *, 0x94) = 0x3C;
        fn_80182218(M2C_FIELD(arg0, u32 *, 0), 1U, M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), u8 *, 0x19) + 4, 0U, M2C_FIELD(arg0, s32 *, 0x24) + 0x40);
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 3);
    } else {
        PSMTXTrans(arg0 + 0x2C, lbl_8038696C / 300, lbl_8038696C, ((s32)0));
        fn_80187990(arg0 + 0x2C, M2C_FIELD(arg0, s32 *, 0x24) + 0x40, 0U, ((s32)0));
        M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0) * 4)), s32 *, 0x94) = 0x3C;
        fn_80182218(M2C_FIELD(arg0, u32 *, 0), 1U, M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), u8 *, 0x19) + 4, 0U, M2C_FIELD(arg0, s32 *, 0x24) + 0x40);
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 3);
    }
    M2C_FIELD(arg0, u32 *, 0) = (u32) (M2C_FIELD(arg0, u32 *, 0) + 1);
    M2C_FIELD(arg0, s32 *, 0x70) = (s32) (M2C_FIELD(arg0, s32 *, 0x70) + 1);
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x74);
    M2C_FIELD(arg0, u32 *, 0x74) = (u32) (temp_r3 + 1);
    return temp_r3;
}
