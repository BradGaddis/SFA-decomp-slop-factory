#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80217A74;
extern extern u32();

u32 fn_801A3D24(u32 arg0) {
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    s32 (*temp_r12)(u32, s32, M2C_UNK, M2C_UNK);
    s32 temp_r28;
    s32 temp_r29;
    s32 temp_r30;
    s32 temp_r30_2;
    s32 temp_r4_2;
    s32 temp_r4_4;
    s32 var_r3;
    u32 temp_r0_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r4_3;
    u32 temp_r5;
    u8 temp_r0;
    u8 temp_r3;
    void **temp_r3_2;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r4;

    temp_r29 = M2C_FIELD(arg0, s32 *, 4);
    spC = 0;
    sp8 = 0;
    temp_r3 = M2C_FIELD(arg0, u8 *, 2);
    if ((s8) temp_r3 == 0) {
        goto block_2;
    }
    if ((s8) temp_r3 != 1) {
        goto block_7;
    }
block_2:
    if ((s32) M2C_FIELD(arg0, u8 *, 0xA8) != 1) {
        goto block_7;
    }
    var_r3 = fn_801A18F8(M2C_FIELD(arg0, void **, 8));
    if (var_r3 == 2) {
        goto block_31;
    }
    temp_r3_2 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_r3_2 == NULL) {
        goto block_6;
    }
    temp_r4 = *temp_r3_2;
    M2C_FIELD(temp_r4, M2C_UNK (**)(void *), 0x14)(temp_r4);
block_6:
    fn_801A3164((s32) arg0, M2C_FIELD(arg0, s32 *, 0xB0), M2C_FIELD(arg0, s32 *, 0xB4), M2C_FIELD(arg0, s32 *, 0xB8), M2C_FIELD(arg0, s32 *, 0xBC));
    M2C_FIELD(arg0, u8 *, 0xA8) = 0U;
block_7:
    var_r3 = fn_80198EB4(temp_r29);
    if (var_r3 != 2) {
        goto block_31;
    }
    fn_8019815C((void *) temp_r29);
    temp_r0 = M2C_FIELD(arg0, u8 *, 3);
    if ((s32) M2C_ERROR(/* Read from unset register $r3 */) <= (s8) temp_r0) {
        goto block_10;
    }
    fn_8019E4AC(M2C_ERROR(/* Read from unset register $r3 */), (u32) (s8) temp_r0, (u32) &sp10, 0x10U);
    fn_8019E988((u32) &lbl_80217A74, (u32) &sp10);
    return fn_801A2E68((s32) arg0);
block_10:
    fn_80198180((void *) temp_r29);
    temp_r28 = M2C_ERROR(/* Read from unset register $r3 */);
    fn_801980CC((void *) temp_r29);
    temp_r30 = M2C_ERROR(/* Read from unset register $r3 */);
    if (temp_r30 <= 0) {
        goto block_12;
    }
    M2C_FIELD(arg0, s32 *, 0x48) = (s32) ((temp_r28 / (s32) M2C_FIELD(arg0, s32 *, 0x38)) * 3);
    goto block_13;
block_12:
    temp_r3_3 = (temp_r28 / (s32) M2C_FIELD(arg0, s32 *, 0x38)) * 3;
    M2C_FIELD(arg0, s32 *, 0x48) = (s32) ((s32) ((temp_r3_3 >> 0x1FU) + temp_r3_3) >> 1);
block_13:
    fn_80198114((void *) temp_r29);
    temp_r4_2 = M2C_ERROR(/* Read from unset register $r3 */) * 2;
    M2C_FIELD(arg0, s32 *, 0x48) = (s32) (temp_r4_2 * ((s32) (M2C_FIELD(arg0, s32 *, 0x48) + temp_r4_2) / temp_r4_2));
    fn_80198E64((void *) temp_r29, M2C_FIELD(arg0, s32 *, 0x48));
    if (temp_r30 <= 0) {
        goto block_18;
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 2) != 2) {
        goto block_16;
    }
    M2C_FIELD(arg0, u32 *, 0x50) = 0U;
    goto block_17;
block_16:
    fn_8019802C((void *) temp_r29);
    temp_r5 = (u32) M2C_ERROR(/* Read from unset register $r3 */) >> 0x1FU;
    temp_r4_3 = (M2C_ERROR(/* Read from unset register $r3 */) << 0x15) - temp_r5;
    M2C_FIELD(arg0, u32 *, 0x50) = (u32) (0x800 - (((temp_r4_3 << 0xB) | (temp_r4_3 >> 0x15U)) + temp_r5));
    temp_r4_4 = (s32) (M2C_ERROR(/* Read from unset register $r3 */) + 0x7FF) / 2048;
    temp_r3_4 = M2C_FIELD(arg0, u32 *, 0x50);
    temp_r3_5 = temp_r3_4 >> 0x1FU;
    temp_r0_2 = (temp_r3_4 << 0x15) - temp_r3_5;
    M2C_FIELD(arg0, u32 *, 0x50) = (u32) (((temp_r0_2 << 0xB) | (temp_r0_2 >> 0x15U)) + temp_r3_5);
    M2C_FIELD(arg0, s32 *, 0x8C) = temp_r4_4;
    fn_801A1654((s32) M2C_FIELD(arg0, void **, 8), temp_r4_4);
    fn_801A1670(M2C_FIELD(arg0, void **, 8), (s32) fn_801A4614, (s32) arg0);
block_17:
    fn_80198050((void *) temp_r29);
    fn_801980A8((void *) temp_r29);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
    fn_801981D8((void *) temp_r29, M2C_FIELD(arg0, s32 *, 0x90));
    fn_801981C8((void *) temp_r29, 0);
    fn_801981D0((void *) temp_r29, 0);
    fn_801981E0((void *) temp_r29, (s32) fn_801A482C, (s32) arg0);
    goto block_21;
block_18:
    temp_r3_6 = M2C_FIELD(arg0, void **, 8);
    if (temp_r3_6 == NULL) {
        goto block_20;
    }
    fn_801A1654((s32) temp_r3_6, 0x7FFFFFFF);
block_20:
    fn_801980F0((void *) temp_r29);
    fn_801981D8((void *) temp_r29, M2C_ERROR(/* Read from unset register $r3 */));
    fn_801981C8((void *) temp_r29, 0);
    fn_801981D0((void *) temp_r29, 0);
    fn_801981E0((void *) temp_r29, (s32) fn_801A4100, (s32) arg0);
block_21:
    fn_80198180((void *) temp_r29);
    temp_r30_2 = M2C_ERROR(/* Read from unset register $r3 */);
    fn_8019815C((void *) temp_r29);
    fn_801980F0((void *) temp_r29);
    fn_80198138((void *) temp_r29);
    fn_801A54EC(M2C_FIELD(arg0, s32 *, 0xC));
    fn_801A554C(M2C_FIELD(arg0, s32 *, 0xC), temp_r30_2, M2C_ERROR(/* Read from unset register $r5 */));
    fn_801A556C(M2C_FIELD(arg0, s32 *, 0xC));
    fn_801A54C8();
    fn_801A552C(M2C_FIELD(arg0, s32 *, 0xC), M2C_FIELD(arg0, s16 *, 0x40) + fn_80197FCC(M2C_FIELD(arg0, s32 *, 4)));
    fn_801A2400();
    if (spC != 0) {
        goto block_23;
    }
    if (sp8 == 0) {
        goto block_24;
    }
block_23:
    fn_801A2404();
block_24:
    fn_801A43EC(arg0);
    temp_r3_7 = M2C_FIELD(arg0, void **, 0x74);
    if (temp_r3_7 == NULL) {
        goto block_26;
    }
    fn_8019D9A0(temp_r3_7, temp_r30_2);
block_26:
    fn_801981A4((void *) temp_r29);
    if ((s32) M2C_ERROR(/* Read from unset register $r3 */) != 2) {
        goto block_28;
    }
    fn_80197F54(temp_r29);
    fn_801A54A4();
block_28:
    fn_801A560C(M2C_FIELD(arg0, s32 *, 0xC), 1);
    var_r3 = (s32) &lbl_80350B70;
    temp_r12 = *(s32) &lbl_80350B70;
    if (temp_r12 == NULL) {
        goto block_30;
    }
    var_r3 = temp_r12(arg0, temp_r30_2, M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r3 */));
block_30:
    M2C_FIELD(arg0, s8 *, 1) = 2;
block_31:
    return (u32) var_r3;
}