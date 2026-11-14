#include "types.h"
extern u32 saved_reg_lr;

f32 fn_801B305C();                                  /* extern */
M2C_UNK fn_801B72E4();                              /* extern */
s32 fn_801BBB6C();                                  /* extern */
M2C_UNK fn_801BD060();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021A188;
__declspec(section ".data") extern M2C_UNK lbl_8036A698;

u32 fn_801B7AB8(u32 arg0, u32 arg1) {
    s32 sp8;
    f32 var_f1;
    s32 temp_r0;
    s32 temp_r27;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_ctr_6;
    s32 var_r4;
    s32 var_r4_3;
    s8 temp_r4_2;
    s8 temp_r4_3;
    s8 temp_r4_4;
    s8 temp_r4_5;
    s8 temp_r4_6;
    s8 temp_r4_7;
    s8 temp_r4_8;
    s8 var_r4_2;
    u32 temp_r26;
    u32 temp_r29;
    u32 temp_r3_3;
    u32 var_ctr_5;
    u32 var_r3;
    u32 var_r6;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r4;
    u8 *temp_r4_9;
    u8 *temp_r6;
    u8 *var_r5;
    u8 *var_r6_2;

    M2C_FIELD(&lbl_8036A698, M2C_UNK **, 0x470) = &lbl_8021A188;
    if (0 != 0) {
        var_r3 = fn_801B4FC4(0, -0xFC00FA);
        goto block_13;
    }
    if (fn_801BBB6C() != 0) {
        var_r3 = fn_801B4FC4(0, -0xFC00FD);
        goto block_13;
    }
    if (0x1380U > 0x2000U) {
        var_r3 = fn_801B4FC4(0, -0xFC00FF);
        goto block_13;
    }
    if ((u32) (M2C_FIELD(((u8 *)&lbl_8021A188 + 0x54), s32 *, 0x40) + 0xA5A60000) != 0x5A5AU) {
        var_r3 = fn_801B4FC4(0, -0xFC00FE);
        goto block_13;
    }
    if (fn_801B4644((s32) ((u8 *)&lbl_8021A188 + 0xA8), 0x1378, 0x80) != 0) {
        var_r3 = fn_801B4FC4(0, -0xFC00F9);
        goto block_13;
    }
    if ((u8) M2C_FIELD(&lbl_8021A188, u8 *, 0xA4) != 1) {
loop_11:
        (M2C_UNK (*)())-1();
        goto loop_11;
    }
    var_r3 = 0;
block_13:
    if ((s32) var_r3 != 0) {
        if ((u32) (var_r3 + 0xFD0000) == -0xFBU) {
            return var_r3;
        }
loop_16:
        goto loop_16;
    }
    temp_r0 = M2C_ERROR(/* unknown instruction: mfspr $r0, HID2 */);
    sp8 = temp_r0;
    if ((s32) M2C_FIELD(&lbl_8036A698, s32 *, 0) == 0) {
        sp8 = temp_r0 & 0xEFFFFFFF;
    }
    temp_r4 = (u8 *)&lbl_8036A698 + 0x414;
    var_r6 = arg1;
    M2C_FIELD(temp_r4, s32 *, 0x48) = sp8;
    if ((s32) M2C_FIELD(temp_r4, s32 *, 0x44) != 0) {
        var_r6 = arg1 | 0x02000000;
    }
    temp_r26 = (var_r6 + 0x1F) & 0xFFFFFFE0;
    fn_801DF584(temp_r26, 0U, (u32) ((arg0 << 0xD) + 0x2000) >> 2U, var_r6);
    temp_r27 = temp_r26 + (arg0 * 0x1380);
    temp_r29 = temp_r27 + 0x3A0;
    if (M2C_FIELD(((u8 *)&lbl_8036A698 + 0x414), s32 *, 0x48) & 0x10000000) {
        var_r4 = 0;
        var_ctr = 0xE3;
        do {
            M2C_DCACHE_INVALIDATE(temp_r29 + var_r4);
            M2C_DCACHE_BLOCK_SETZERO_LOCKED(temp_r29 + var_r4);
            var_r4 += 0x20;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    fn_801DF4C0((u32) ((u8 *)&lbl_8036A698 + 0x414), (u32) ((u8 *)&lbl_8021A188 + 0x54), 0x10U, M2C_ERROR(/* Read from unset register $r6 */));
    temp_r3 = (u8 *)&lbl_8036A698 + 0x414;
    M2C_FIELD(temp_r3, s32 *, 0x4C) = temp_r27;
    M2C_FIELD(temp_r3, u32 *, 0x50) = temp_r29;
    M2C_FIELD(temp_r3, u32 *, 0x54) = arg0;
    M2C_FIELD(temp_r3, u32 *, 0x58) = temp_r26;
    fn_801B50F4();
    fn_801B72E4();
    fn_801B532C();
    fn_801BB940(temp_r29 + 0x12B0);
    fn_801B2768(temp_r29);
    fn_801BD060();
    var_f1 = fn_801B305C();
    var_r5 = (u8 *)&lbl_8036A698 + 4;
    var_ctr_2 = 0x30;
    do {
        M2C_FIELD(var_r5, s8 *, 0) = 0;
        M2C_FIELD(var_r5, s8 *, 1) = 0;
        M2C_FIELD(var_r5, s8 *, 2) = 0;
        M2C_FIELD(var_r5, s8 *, 3) = 0;
        M2C_FIELD(var_r5, s8 *, 4) = 0;
        M2C_FIELD(var_r5, s8 *, 5) = 0;
        M2C_FIELD(var_r5, s8 *, 6) = 0;
        M2C_FIELD(var_r5, s8 *, 7) = 0;
        var_r5 += 8;
        var_ctr_2 -= 1;
    } while (var_ctr_2 != 0);
    var_r4_2 = 0;
    var_ctr_3 = 0x20;
    do {
        M2C_FIELD(var_r5, s8 *, 0) = var_r4_2;
        temp_r4_2 = var_r4_2 + 1;
        M2C_FIELD(var_r5, s8 *, 1) = temp_r4_2;
        temp_r4_3 = temp_r4_2 + 1;
        M2C_FIELD(var_r5, s8 *, 2) = temp_r4_3;
        temp_r4_4 = temp_r4_3 + 1;
        M2C_FIELD(var_r5, s8 *, 3) = temp_r4_4;
        temp_r4_5 = temp_r4_4 + 1;
        M2C_FIELD(var_r5, s8 *, 4) = temp_r4_5;
        temp_r4_6 = temp_r4_5 + 1;
        M2C_FIELD(var_r5, s8 *, 5) = temp_r4_6;
        temp_r4_7 = temp_r4_6 + 1;
        M2C_FIELD(var_r5, s8 *, 6) = temp_r4_7;
        temp_r4_8 = temp_r4_7 + 1;
        M2C_FIELD(var_r5, s8 *, 7) = temp_r4_8;
        var_r5 += 8;
        var_r4_2 = temp_r4_8 + 1;
        var_ctr_3 -= 1;
    } while (var_ctr_3 != 0);
    var_ctr_4 = 0x30;
    do {
        M2C_FIELD(var_r5, s8 *, 0) = 0xFF;
        M2C_FIELD(var_r5, s8 *, 1) = 0xFF;
        M2C_FIELD(var_r5, s8 *, 2) = 0xFF;
        M2C_FIELD(var_r5, s8 *, 3) = 0xFF;
        M2C_FIELD(var_r5, s8 *, 4) = 0xFF;
        M2C_FIELD(var_r5, s8 *, 5) = 0xFF;
        M2C_FIELD(var_r5, s8 *, 6) = 0xFF;
        M2C_FIELD(var_r5, s8 *, 7) = 0xFF;
        var_r5 += 8;
        var_ctr_4 -= 1;
    } while (var_ctr_4 != 0);
    temp_r4_9 = (u8 *)&lbl_8036A698 + 4;
    M2C_FIELD(&lbl_8036A698, void **, 0x404) = (void *) (temp_r4_9 + 0x180);
    if ((temp_r29 + 0x1860) != 0) {
        var_f1 = M2C_BITWISE(f32, fn_801DF4C0(temp_r29 + 0x1860, (u32) temp_r4_9, 0x100U, M2C_ERROR(/* Read from unset register $r6 */)));
        M2C_FIELD(&lbl_8036A698, void **, 0x404) = (void *) (temp_r29 + 0x19E0);
    }
    temp_r3_2 = (u8 *)&lbl_8036A698 + 0x414;
    var_r4_3 = M2C_FIELD(temp_r3_2, s32 *, 0x54);
    var_r6_2 = M2C_FIELD(temp_r3_2, void **, 0x58);
    if (var_r4_3 > 0) {
        temp_r3_3 = (u32) var_r4_3 >> 3U;
        var_ctr_5 = temp_r3_3;
        if (temp_r3_3 != 0) {
            do {
                M2C_FIELD(var_r6_2, s32 *, 0x188) = 1;
                M2C_FIELD(var_r6_2, s32 *, 0x1508) = 1;
                M2C_FIELD(var_r6_2, s32 *, 0x2888) = 1;
                M2C_FIELD(var_r6_2, s32 *, 0x3C08) = 1;
                M2C_FIELD(var_r6_2, s32 *, 0x4F88) = 1;
                M2C_FIELD(var_r6_2, s32 *, 0x6308) = 1;
                M2C_FIELD(var_r6_2, s32 *, 0x7688) = 1;
                temp_r6 = var_r6_2 + 0x7500;
                M2C_FIELD(temp_r6, s32 *, 0x1508) = 1;
                var_r6_2 = temp_r6 + 0x2700;
                var_ctr_5 -= 1;
            } while (var_ctr_5 != 0);
            var_r4_3 &= 7;
            if (var_r4_3 != 0) {
                goto block_36;
            }
        } else {
block_36:
            var_ctr_6 = var_r4_3;
            do {
                M2C_FIELD(var_r6_2, s32 *, 0x188) = 1;
                var_r6_2 += 0x1380;
                var_ctr_6 -= 1;
            } while (var_ctr_6 != 0);
        }
    }
    fn_801B09E8(temp_r29 + 0x1160, (u32) (u64) fn_801B0AEC(var_f1, M2C_ERROR(/* Read from unset register $f2 */)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
    fn_801BE2F8();
    return 0U;
}
