#include "types.h"

extern f32 memset();                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80328460;

u32 fn_8018F520(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r4;
    u32 temp_r27;
    u32 temp_r31;
    u32 temp_r31_2;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    void *temp_r29;
    u32 phi_r30;
    f32 phi_f1;

    temp_r29 = (u8 *)&lbl_80328460 + (arg0 * 0x114);
    M2C_FIELD(temp_r29, s32 *, 0xB4) = (s32) (M2C_FIELD(temp_r29, s32 *, 0xB4) == 0);
    if ((s32) M2C_FIELD(temp_r29, s32 *, 0xB4) != 1) {
        goto block_2;
    }
    temp_r3 = M2C_FIELD(temp_r29, u32 *, 0x98);
    phi_r30 = M2C_FIELD(temp_r29, u32 *, 0xA0) + ((s32) ((temp_r3 >> 0x1FU) + temp_r3) >> 1);
    goto block_3;
block_2:
    phi_r30 = M2C_FIELD(temp_r29, u32 *, 0xA0);
block_3:
    temp_r4 = M2C_FIELD(temp_r29, s32 *, 0x20);
    if (temp_r4 != -1) {
        goto block_5;
    }
    phi_f1 = memset(phi_r30, 0, (u32) M2C_FIELD(temp_r29, u32 *, 0x98) >> 1U);
    goto block_34;
block_5:
    temp_r31 = ((M2C_FIELD(temp_r29, u32 *, 0) - temp_r4) + 0x1F) & 0xFFFFFFE0;
    if (temp_r31 < (u32) ((u32) M2C_FIELD(temp_r29, u32 *, 0x98) >> 1U)) {
        goto block_8;
    }
loop_6:
    temp_ret = fn_801949DC(M2C_FIELD(temp_r29, u32 *, 0x94), phi_r30, (u32) M2C_FIELD(temp_r29, u32 *, 0x98) >> 1U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    temp_r3_2 = temp_ret;
    phi_f1 = (*( f32 *)(void *)&(temp_ret));
    if ((temp_r3_2 < 0) != 0) {
        goto loop_6;
    }
    M2C_FIELD(temp_r29, s32 *, 0x20) = (s32) (M2C_FIELD(temp_r29, s32 *, 0x20) + temp_r3_2);
    goto block_34;
block_8:
    temp_r27 = M2C_FIELD(temp_r29, u16 *, 0x32) * 2;
    if ((u32) (M2C_FIELD(temp_r29, s32 *, 0xC) + 0x10000) == 0xFFFF) {
        goto block_27;
    }
    if ((s32) M2C_FIELD(temp_r29, u8 *, 0x47) != 2) {
        goto loop_19;
    }
    temp_r31_2 = temp_r27 * ((u32) (temp_r31 + (temp_r27 - 1)) / temp_r27);
loop_11:
    temp_ret_2 = fn_801949DC(M2C_FIELD(temp_r29, u32 *, 0x94), phi_r30, temp_r31_2, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    if (temp_ret_2 < 0) {
        goto loop_11;
    }
    M2C_FIELD(temp_r29, s32 *, 0x100) = (s32) (((M2C_FIELD(temp_r29, u32 *, 0) % ((s32) ((temp_r27 >> 0x1FU) + temp_r27) >> 1)) + (((u32) (temp_r31_2 - temp_r27) >> 1U) + 0x1F)) & 0xFFFFFFE0);
    M2C_FIELD(temp_r29, s32 *, 0xFC) = (s32) M2C_FIELD(temp_r29, s32 *, 0x100);
    fn_8018CE8C((*( f32 *)(void *)&(temp_ret_2)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    if ((s8) M2C_FIELD(temp_r29, u8 *, 0x48) != 0) {
        goto loop_15;
    }
loop_13:
    if (fn_80194BD4(M2C_FIELD(temp_r29, u32 *, 0x94), M2C_FIELD(temp_r29, s32 *, 0xEC) + (M2C_FIELD(temp_r29, s32 *, 0xC) * 2) + 0xE0, 0U) < 0) {
        goto loop_13;
    }
    goto block_16;
loop_15:
    if (fn_80194BD4(M2C_FIELD(temp_r29, u32 *, 0x94), M2C_FIELD(temp_r29, s32 *, 0xEC) + (M2C_FIELD(temp_r29, s32 *, 0xC) * 2) + 0x20, 0U) < 0) {
        goto loop_15;
    }
block_16:
loop_17:
    temp_ret_3 = fn_801949DC(M2C_FIELD(temp_r29, u32 *, 0x94), phi_r30 + temp_r31_2, ((u32) M2C_FIELD(temp_r29, u32 *, 0x98) >> 1U) - temp_r31_2, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    temp_r3_3 = temp_ret_3;
    phi_f1 = (*( f32 *)(void *)&(temp_ret_3));
    if (temp_r3_3 < 0) {
        goto loop_17;
    }
    M2C_FIELD(temp_r29, s32 *, 0x20) = (s32) (temp_r3_3 + (M2C_FIELD(temp_r29, s32 *, 0xC) * 2));
    goto block_34;
loop_19:
    if (fn_801949DC(M2C_FIELD(temp_r29, u32 *, 0x94), phi_r30, temp_r31, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */)) < 0) {
        goto loop_19;
    }
    if ((s8) M2C_FIELD(temp_r29, u8 *, 0x48) != 0) {
        goto loop_23;
    }
loop_21:
    if (fn_80194BD4(M2C_FIELD(temp_r29, u32 *, 0x94), M2C_FIELD(temp_r29, s32 *, 0xEC) + M2C_FIELD(temp_r29, s32 *, 0xC) + 0x80, 0U) < 0) {
        goto loop_21;
    }
    goto block_24;
loop_23:
    if (fn_80194BD4(M2C_FIELD(temp_r29, u32 *, 0x94), M2C_FIELD(temp_r29, s32 *, 0xEC) + M2C_FIELD(temp_r29, s32 *, 0xC) + 0x20, 0U) < 0) {
        goto loop_23;
    }
block_24:
loop_25:
    temp_ret_4 = fn_801949DC(M2C_FIELD(temp_r29, u32 *, 0x94), phi_r30 + temp_r31, ((u32) M2C_FIELD(temp_r29, u32 *, 0x98) >> 1U) - temp_r31, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    temp_r3_4 = temp_ret_4;
    phi_f1 = (*( f32 *)(void *)&(temp_ret_4));
    if (temp_r3_4 < 0) {
        goto loop_25;
    }
    M2C_FIELD(temp_r29, s32 *, 0x20) = (s32) (temp_r3_4 + M2C_FIELD(temp_r29, s32 *, 0xC));
    goto block_34;
block_27:
    if ((s32) M2C_FIELD(temp_r29, u8 *, 0x47) != 2) {
        goto block_31;
    }
    memset(phi_r30, 0);
loop_29:
    temp_ret_5 = fn_801949DC(M2C_FIELD(temp_r29, u32 *, 0x94), phi_r30, temp_r27 * ((u32) (temp_r31 + (temp_r27 - 1)) / temp_r27), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    phi_f1 = (*( f32 *)(void *)&(temp_ret_5));
    if (temp_ret_5 < 0) {
        goto loop_29;
    }
    goto block_33;
block_31:
    memset(phi_r30, 0);
loop_32:
    temp_ret_6 = fn_801949DC(M2C_FIELD(temp_r29, u32 *, 0x94), phi_r30, temp_r31, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    phi_f1 = (*( f32 *)(void *)&(temp_ret_6));
    if (temp_ret_6 < 0) {
        goto loop_32;
    }
block_33:
    M2C_FIELD(temp_r29, s32 *, 0x20) = -1;
block_34:
    return fn_8018CE8C(phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
}
