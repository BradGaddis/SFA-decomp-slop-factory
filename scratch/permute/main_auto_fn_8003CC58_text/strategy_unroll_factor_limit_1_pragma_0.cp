#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801752A4();
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, f32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

s32 fn_801752A4();                                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020A448;
extern "C" u32 lbl_80385B1C;
extern "C" u32 lbl_80385B20;
extern "C" u32 lbl_80385B24;
extern "C" s32 lbl_80385B28;
extern "C" s32 lbl_80385D28;
extern "C" u32 lbl_80385D2C;
extern "C" u32 lbl_80385D30;

extern "C" u32 fn_8003CC58(u32 arg0, u32 arg1) {
    M2C_UNK (*temp_r12_3)(u32);
    M2C_UNK (*temp_r12_4)(void *);
    s32 temp_ret;
    u32 (*temp_r12)(u32);
    u32 (*temp_r12_2)(u32);
    u8 temp_r31;
    u32 var_r29;
    u32 var_r3;
    u8 temp_r28_2;
    u32 temp_r28;
    void *__restrict var_r29_2;

    var_r3 = arg0;
    var_r29 = var_r3;
    if (var_r29 != 0) {
        temp_r31 = M2C_FIELD(var_r29, u8 *, 0xD);
loop_2:
        temp_r12 = M2C_FIELD(var_r29, u32 (**)(u32), 0x20);
        if ((temp_r12 != NULL) && !(M2C_FIELD(var_r29, u16 *, 6) & 0x8000) && (arg1 == 0)) {
            var_r3 = temp_r12(var_r29);
        }
        temp_r12_2 = M2C_FIELD(var_r29, u32 (**)(u32), 0x24);
        if (temp_r12_2 != NULL) {
            var_r3 = temp_r12_2(var_r29);
        }
        temp_r12_3 = M2C_FIELD(var_r29, M2C_UNK (**)(u32), 0x2C);
        if ((temp_r12_3 != NULL) && (M2C_FIELD(var_r29, u16 *, 6) & 1)) {
            temp_r12_3(var_r29);
            temp_ret = fn_801752A4();
            var_r3 = temp_ret;
            temp_r28 = var_r3;
            if ((s32) temp_r28 > (s32) lbl_80385D28) {
                lbl_80385B28 = lbl_80385D28;
                lbl_80385D28 = (s32) temp_r28;
                if ((u32) lbl_80385B1C != 0U) {
                    if ((u32) lbl_80385D2C != 0U) {
                        lbl_80385D2C = 0U;
                    } else {
                        var_r3 = lbl_80385D30 + 1;
                        lbl_80385D30 = var_r3;
                        if (var_r3 >= (u32) lbl_80385B20) {
                            lbl_80385B1C = 0U;
                            lbl_80385D30 = 0;
                        }
                    }
                }
            }
            if (temp_r28 < (u32) lbl_80385B24) {
                lbl_80385B1C = 1U;
                lbl_80385D2C = 1U;
                if ((s32) temp_r28 < 0) {

                }
                var_r3 = fn_801F75F0((u32) &lbl_8020A448, M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            }
            lbl_80385D28 = (s32) temp_r28;
        }
        if (M2C_FIELD(var_r29, u16 *, 6) & 0x4000) {
            var_r3 = var_r29;
            if ((var_r29 != 0) && ((u16) M2C_FIELD(var_r29, u16 *, 8) != 0)) {
                temp_r28_2 = M2C_FIELD(var_r29, u8 *, 0xD);
                var_r29_2 = M2C_FIELD(var_r29, void **, 0x18);
loop_28:
                if ((var_r29_2 != NULL) && ((s32) temp_r28_2 < (s32) M2C_FIELD(var_r29_2, u8 *, 0xD))) {
                    temp_r12_4 = M2C_FIELD(var_r29_2, M2C_UNK (**)(void *), 0x24);
                    if (temp_r12_4 != NULL) {
                        temp_r12_4(var_r29_2);
                    }
                    var_r3 = (u32) var_r29_2;
                    var_r29_2 = M2C_FIELD(var_r29_2, void **, 0x18);
                    goto loop_28;
                }
            }
            var_r29 = var_r3;
        }
        var_r29 = M2C_FIELD(var_r29, u32 *, 0x18);
        if ((var_r29 != 0) && ((s32) temp_r31 < (s32) M2C_FIELD(var_r29, u8 *, 0xD))) {
            goto loop_2;
        }
    }
    return var_r3;
}
