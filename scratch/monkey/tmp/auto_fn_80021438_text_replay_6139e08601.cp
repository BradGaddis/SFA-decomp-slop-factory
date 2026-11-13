#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001DA20(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80107D6C(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801094CC(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80112D24(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" f32 fn_80020650(void *, void *);              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
extern "C" s32 lbl_80385AF4;
extern "C" const f32 lbl_80386F90;
extern "C" const f32 lbl_80386F94;

extern "C" void fn_80021438(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))

    u8 temp_r31;
    f32 var_f1;
    f32 var_f31;
    u32 var_r25;
    u32 var_r30;
    M2C_UNK *var_r26;
    u8 var_r0;
    u8 var_r0_2;
    u8 var_r7;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r5_3;
    u8 *temp_r6;

    var_r30 = arg2;
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) == 5) && (arg0 < 4U)) {
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) {
            if (((arg0 == 0)) && ((s32) arg3 >= 0)) {
                M2C_FIELD(&lbl_802A2D20, u32 *, 0xBC) = arg3;
            }
        } else {
            temp_r3 = (u8 *)&lbl_802A2E54 + 0x14;
            temp_r31 = *(arg0 + temp_r3);
            if (var_r30 < 4U) {
                var_r7 = *(temp_r3 + var_r30);
            } else {
                var_r7 = 4;
            }
            if ((s32) arg1 == 1) {
                if (var_r30 == arg0) {
                    temp_r5 = (u8 *)&lbl_802A2E54 + (var_r30 * 0x74);
                    M2C_FIELD(temp_r5, u16 *, 0x96) = (u16) (M2C_FIELD(temp_r5, u16 *, 0x96) + 1);
                }
                if ((var_r30 < 4U) && ((s32) arg3 >= 0) && ((s32) arg3 < 0x27) && (var_r30 != arg0) && ((s32) var_r7 != (s32) temp_r31)) {
                    temp_r5_2 = (u8 *)&lbl_802A2E54 + (var_r30 * 0x74) + (arg3 * 2);
                    M2C_FIELD(temp_r5_2, u16 *, 0x2E) = (u16) (M2C_FIELD(temp_r5_2, u16 *, 0x2E) + 1);
                }
                if ((var_r30 >= 4U) || (var_r30 == arg0) || ((s32) var_r7 == (s32) temp_r31)) {
                    if ((arg0 < 4U) && (temp_r6 = (u8 *)&lbl_802A2B60 + (arg0 * 0x48), (((u32) (M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) - M2C_FIELD(temp_r6, s32 *, 0x2C)) > (u32) (lbl_80385AF4 * 0xA)) == 0))) {
                        var_r0 = M2C_FIELD(temp_r6, u8 *, 0x30);
                    } else {
                        var_r0 = 4;
                    }
                    var_r30 = (u32) var_r0;
                    if (var_r30 < 4U) {
                        var_r0_2 = *(var_r30 + temp_r3);
                    } else {
                        var_r0_2 = 4;
                    }
                    if ((var_r30 >= 4U) || (var_r30 == arg0) || ((s32) var_r0_2 == (s32) temp_r31)) {
                        var_f31 = lbl_80386F90;
                        var_r30 = 4;
                        fn_8001DA20(arg0, (u32) &arg_sp20);
                        var_r26 = &lbl_802A2E54;
                        var_r25 = 0;
                        do {
                            if ((var_r25 != arg0) && ((s32) temp_r31 != (s32) M2C_FIELD(var_r26, u8 *, 0x14)) && (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << var_r25))) {
                                if (fn_8001DA20(var_r25, (u32) &arg_sp10) == 0) {
                                    var_f1 = lbl_80386F94;
                                } else {
                                    /* add `extern f32 fn_80020650(s32);` at file scope if retail shows a bare `bl` with no conversion */
                                    var_f1 = fn_80020650(&arg_sp10, &arg_sp20);
                                }
                                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                if (var_f31 == var_f1) {
                                    var_f31 = var_f1;
                                    var_r30 = var_r25;
                                }
                            }
                            var_r25 += 1;
                            var_r26 += 1;
                        } while ((s32) var_r25 < 4);
                    }
                }
                if (var_r30 < 4U) {
                    if (var_r30 == arg0) {
                        return;
                    }
                    goto block_44;
                }
            } else {
block_44:
                if (var_r30 < 4U) {
                    if ((s32) arg1 != 2) {
                        if ((s32) arg1 < 2) {
                            if ((s32) arg1 < 1) {

                            } else {
                                temp_r5_3 = (u8 *)&lbl_802A2E54 + (var_r30 * 0x74);
                                temp_r4 = temp_r5_3 + (arg0 * 2);
                                M2C_FIELD(temp_r5_3, u16 *, 0x28) = (u16) (M2C_FIELD(temp_r5_3, u16 *, 0x28) + 1);
                                M2C_FIELD(temp_r4, u16 *, 0x7C) = (u16) (M2C_FIELD(temp_r4, u16 *, 0x7C) + 1);
                                M2C_FIELD(&lbl_802A2E54, s8 *, 9) = (s8) var_r30;
                                if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 7) {
                                    if (arg0 == (u8) M2C_FIELD(&lbl_802A2E54, u8 *, 8)) {
                                        M2C_FIELD(&lbl_802A2E54, u8 *, 8) = (u8) var_r30;
                                        fn_80112D24(arg0, var_r30, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                                    } else {
                                        fn_80107D6C((s32) arg0, (s32) var_r30);
                                    }
                                } else {
                                    fn_80107D6C((s32) arg0, (s32) var_r30);
                                }
                                fn_801094CC(arg0, var_r30);
                            }
                        } else if ((s32) arg1 < 4) {
                            temp_r4_2 = (u8 *)&lbl_802A2E54 + (var_r30 * 0x74);
                            M2C_FIELD(temp_r4_2, u16 *, 0x2C) = (u16) (M2C_FIELD(temp_r4_2, u16 *, 0x2C) + 1);
                        }
                    } else {
                        temp_r4_3 = (u8 *)&lbl_802A2E54 + (var_r30 * 0x74);
                        M2C_FIELD(temp_r4_3, u16 *, 0x2A) = (u16) (M2C_FIELD(temp_r4_3, u16 *, 0x2A) + 1);
                    }
                    temp_r3_2 = (u8 *)&lbl_802A2B60 + (arg0 * 0x48);
                    M2C_FIELD(temp_r3_2, s32 *, 0x2C) = (s32) M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C);
                    M2C_FIELD(temp_r3_2, s8 *, 0x30) = (s8) var_r30;
                }
            }
        }
    }
}
