#include "types.h"

s32 fn_80135E18(M2C_UNK *);                         /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80328460;
__declspec(section ".data") extern M2C_UNK lbl_80328D00;
extern M2C_UNK (*lbl_80386B2C)(s32, M2C_UNK);
extern s32 lbl_80386B30;

void fn_8018EE74(void) {
    M2C_UNK *var_r27;
    M2C_UNK *var_r30;
    M2C_UNK *var_r31;
    s32 temp_r4_2;
    s32 temp_ret;
    s32 var_r26;
    s32 var_r29;
    u16 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r28;
    u32 temp_r3_2;
    u32 temp_r4;
    void *temp_r3;
    void *temp_r3_3;

    var_r31 = &lbl_80328460;
    var_r29 = 0;
    var_r30 = &lbl_80328D00;
loop_33:
    if (var_r29 < (s32) lbl_80386B30) {
        temp_r0 = M2C_FIELD(var_r31, u16 *, 0x10);
        switch ((s32) temp_r0) {                    /* irregular */
        case 4:
            break;
        case 3:
            temp_r3 = M2C_FIELD(var_r31, void **, 0x4C);
            if (temp_r3 != NULL) {
                temp_r28 = M2C_FIELD(temp_r3, u32 *, 0x1B2);
                if ((s8) M2C_FIELD(var_r31, u8 *, 0x48) == 0) {
                    temp_r4 = M2C_FIELD(var_r31, u32 *, 0xBC);
                    if (temp_r28 < temp_r4) {
                        M2C_FIELD(var_r31, s32 *, 0xB8) = (s32) (M2C_FIELD(var_r31, s32 *, 0xB8) + ((temp_r28 + (M2C_FIELD(var_r31, s32 *, 0xAC) - temp_r4)) - M2C_FIELD(var_r31, s32 *, 0xA4)));
                    } else {
                        M2C_FIELD(var_r31, s32 *, 0xB8) = (s32) (M2C_FIELD(var_r31, s32 *, 0xB8) + (temp_r28 - temp_r4));
                    }
                    temp_r4_2 = M2C_FIELD(var_r31, s32 *, 0xB8);
                    temp_r0_2 = (u32) (M2C_FIELD(var_r31, s32 *, 0) * 2) / (u32) (s8) M2C_FIELD(var_r31, u8 *, 0x47);
                    if (temp_r4_2 >= (s32) temp_r0_2) {
                        M2C_FIELD(var_r31, s32 *, 0xB8) = (s32) (temp_r4_2 - temp_r0_2);
                        M2C_FIELD(var_r31, s32 *, 0xB8) = (s32) (M2C_FIELD(var_r31, s32 *, 0xB8) + (M2C_FIELD(var_r31, s32 *, 0xC) * 2));
                        if (((M2C_UNK (*)(s32, M2C_UNK)) lbl_80386B2C) != NULL) {
                            lbl_80386B2C(var_r29, 0);
                        }
                        if ((u32) (M2C_FIELD(var_r31, s32 *, 0xC) + 0x10000) == -1U) {
                            M2C_FIELD(var_r31, u16 *, 0x10) = 5U;
                        }
                    }
                }
                if ((u16) M2C_FIELD(var_r31, u16 *, 0x10) != 5) {
                    temp_r3_2 = M2C_FIELD(var_r31, u32 *, 0xBC);
                    if (temp_r28 < temp_r3_2) {
                        M2C_FIELD(var_r31, s32 *, 0xB0) = 1;
                    } else {
                        temp_r0_3 = M2C_FIELD(var_r31, u32 *, 0xC0);
                        if ((temp_r28 >= temp_r0_3) && (temp_r3_2 < temp_r0_3)) {
                            M2C_FIELD(var_r31, s32 *, 0xB0) = 0;
                        }
                    }
                    M2C_FIELD(var_r31, u32 *, 0xBC) = temp_r28;
                } else {
                    goto block_24;
                }
            } else {
            case 5:
block_24:
                /* add `extern f32 fn_80135E18(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_ret = fn_80135E18(var_r30);
                if (temp_ret == 1) {
                    fn_80194930(M2C_FIELD(var_r31, u32 *, 0x94), (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */));
                    var_r27 = var_r31;
                    M2C_FIELD(var_r31, u32 *, 0x94) = -1U;
                    var_r26 = 0;
                    do {
                        temp_r3_3 = M2C_FIELD(var_r27, void **, 0x4C);
                        if (temp_r3_3 != NULL) {
                            fn_80192BD4(temp_r3_3);
                            fn_801461C4((s32) M2C_FIELD(var_r27, void **, 0x4C));
                            M2C_FIELD(var_r27, void **, 0x4C) = NULL;
                        }
                        var_r26 += 1;
                        var_r27 += 4;
                    } while (var_r26 < 2);
                    M2C_FIELD(var_r31, u16 *, 0x10) = 0U;
                } else {
                    fn_8018CE8C(M2C_BITS_F32(temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                }
            }
            break;
        }
        var_r31 += 0x114;
        var_r30 += 0x318;
        var_r29 += 1;
        goto loop_33;
    }
}
