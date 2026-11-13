#pragma ppc_unroll_factor_limit 1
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
    void *__restrict temp_r3;
    void *__restrict temp_r3_3;

    var_r31 = &lbl_80328460;
    var_r29 = 0;
    var_r30 = &lbl_80328D00;
    goto loop_33;
block_1:
    temp_r0 = M2C_FIELD(var_r31, u16 *, 0x10);
    if ((s32) temp_r0 == 4) {
        goto block_32;
    }
    if ((s32) temp_r0 >= 4) {
        goto block_5;
    }
    if ((s32) temp_r0 >= 3) {
        goto block_7;
    }
    goto block_32;
block_5:
    if ((s32) temp_r0 >= 6) {
        goto block_32;
    }
    goto block_24;
block_7:
    temp_r3 = M2C_FIELD(var_r31, void **, 0x4C);
    if (!temp_r3) {
        goto block_24;
    }
    temp_r28 = M2C_FIELD(temp_r3, u32 *, 0x1B2);
    if ((s8) M2C_FIELD(var_r31, u8 *, 0x48) != 0) {
        goto block_17;
    }
    temp_r4 = M2C_FIELD(var_r31, u32 *, 0xBC);
    if (temp_r28 >= temp_r4) {
        goto block_11;
    }
    M2C_FIELD(var_r31, s32 *, 0xB8) = (s32) (M2C_FIELD(var_r31, s32 *, 0xB8) + ((temp_r28 + (M2C_FIELD(var_r31, s32 *, 0xAC) - temp_r4)) - M2C_FIELD(var_r31, s32 *, 0xA4)));
    goto block_12;
block_11:
    M2C_FIELD(var_r31, s32 *, 0xB8) = (s32) (M2C_FIELD(var_r31, s32 *, 0xB8) + (temp_r28 - temp_r4));
block_12:
    temp_r4_2 = M2C_FIELD(var_r31, s32 *, 0xB8);
    temp_r0_2 = (u32) (M2C_FIELD(var_r31, s32 *, 0) * 2) / (u32) (s8) M2C_FIELD(var_r31, u8 *, 0x47);
    if (temp_r4_2 < (s32) temp_r0_2) {
        goto block_17;
    }
    M2C_FIELD(var_r31, s32 *, 0xB8) = (s32) (temp_r4_2 - temp_r0_2);
    M2C_FIELD(var_r31, s32 *, 0xB8) = (s32) (M2C_FIELD(var_r31, s32 *, 0xB8) + (M2C_FIELD(var_r31, s32 *, 0xC) * 2));
    if (((M2C_UNK (*)(s32, M2C_UNK)) lbl_80386B2C) == NULL) {
        goto block_15;
    }
    lbl_80386B2C(var_r29, 0);
block_15:
    if ((u32) (M2C_FIELD(var_r31, s32 *, 0xC) + 0x10000) != -1U) {
        goto block_17;
    }
    M2C_FIELD(var_r31, u16 *, 0x10) = 5U;
block_17:
    if ((u16) M2C_FIELD(var_r31, u16 *, 0x10) == 5) {
        goto block_24;
    }
    temp_r3_2 = M2C_FIELD(var_r31, u32 *, 0xBC);
    if (temp_r28 >= temp_r3_2) {
        goto block_20;
    }
    M2C_FIELD(var_r31, s32 *, 0xB0) = 1;
    goto block_23;
block_20:
    temp_r0_3 = M2C_FIELD(var_r31, u32 *, 0xC0);
    if (temp_r28 < temp_r0_3) {
        goto block_23;
    }
    if (temp_r3_2 >= temp_r0_3) {
        goto block_23;
    }
    M2C_FIELD(var_r31, s32 *, 0xB0) = 0;
block_23:
    M2C_FIELD(var_r31, u32 *, 0xBC) = temp_r28;
    goto block_32;
block_24:
    temp_ret = fn_80135E18(var_r30);
    if (temp_ret != 1) {
        goto block_30;
    }
    fn_80194930(M2C_FIELD(var_r31, u32 *, 0x94), (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */));
    var_r27 = var_r31;
    M2C_FIELD(var_r31, u32 *, 0x94) = -1U;
    var_r26 = 0;
loop_26:
    temp_r3_3 = M2C_FIELD(var_r27, void **, 0x4C);
    if (temp_r3_3 == NULL) {
        goto block_28;
    }
    fn_80192BD4(temp_r3_3);
    fn_801461C4((s32) M2C_FIELD(var_r27, void **, 0x4C));
    M2C_FIELD(var_r27, void **, 0x4C) = NULL;
block_28:
    var_r26 += 1;
    var_r27 += 4;
    if (var_r26 < 2) {
        goto loop_26;
    }
    goto block_31;
block_30:
    fn_8018CE8C(M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_32;
block_31:
    M2C_FIELD(var_r31, u16 *, 0x10) = 0U;
block_32:
    var_r31 += 0x114;
    var_r30 += 0x318;
    var_r29 += 1;
loop_33:
    if (var_r29 < (s32) lbl_80386B30) {
        goto block_1;
    }
    return;
}
