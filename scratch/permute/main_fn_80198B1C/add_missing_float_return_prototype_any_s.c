#include "types.h"

M2C_UNK memcpy(s32, u8 *, s32);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80216960;
__declspec(section ".data") extern M2C_UNK lbl_80216980;
extern u32 (*lbl_8034BAB8)(s32, s32);

u32 fn_80198B1C(u32 arg0, u32 arg1, u32 arg2) {
    u16 s0;
    u8 *sp10;
    u8 *sp8;
    s16 temp_r3_2;
    s32 temp_r31;
    s32 temp_ret;
    s32 var_ctr;
    s32 var_r28;
    s32 var_r4;
    s32 var_r5;
    u32 b0;
    u8 *sp14;
    u32 (**var_r3)(s32, s32);
    u32 temp_r3;
    u8 *var_r3_2;
    void **temp_r30;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r6_3;
    void *temp_r6_4;
    void *temp_r6_5;
    void *temp_r6_6;
    void *temp_r6_7;
    void *temp_r7;

    temp_r30 = M2C_FIELD(arg0, void ***, 8);
    temp_r31 = M2C_FIELD(arg0, s32 *, 4);
    temp_r7 = *temp_r30;
    M2C_FIELD(temp_r7, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, u8 **, void *), 0x18)(temp_r30, 1, 0xC800, &sp10, temp_r7);
    var_r4 = 0;
    var_r3_2 = sp10;
    var_ctr = (int) (sp14);
    if ((int) (u32) sp14 > 0) {
loop_1:
        if ((s8) *var_r3_2 == 0) {
            var_r3_2 += 1;
            var_r4 += 1;
            var_ctr -= 1;
            if (var_ctr != 0) {
                goto loop_1;
            }
        }
    }
    fn_801AA83C(&sp10, var_r4, &sp8, &sp10);
    temp_r6_3 = *temp_r30;
    M2C_FIELD(temp_r6_3, M2C_UNK (**)(void **, M2C_UNK, u8 **, void *), 0x20)(temp_r30, 0, &sp8, temp_r6_3);
    if ((u32) sp14 < (int) 0x10) {
        temp_r6_2 = *temp_r30;
        return (unsigned int) (M2C_FIELD(temp_r6_2, u32 (**(**)(void **, M2C_UNK, u8 **, void *))(s32, s32), 0x1C)(temp_r30, 1, &sp10, temp_r6_2));
    }
    temp_ret = fn_8019C4CC(temp_r31, sp10, sp14);
    *((s32 *) &var_r28) = temp_ret;
    if (((unsigned char *) (unsigned char *) (unsigned char *) var_r28 == 0) || ((unsigned char *) var_r28 > (unsigned char *) (u32) (unsigned char *) (u32) sp14)) {
        temp_r6 = *temp_r30;
        return (unsigned int) (M2C_FIELD(temp_r6, u32 (**(**)(void **, M2C_UNK, u8 **, void *))(s32, s32), 0x1C)(temp_r30, 1, &sp10, temp_r6));
    }
    if ((var_r28 < 0) != 0) {
        if (M2C_FIELD(temp_r31, s16 *, 0x9A) != 0) {
            fn_8019C5B4(temp_r31, (s32) (u32) (u64) temp_ret, ((s32)0), ((s32)0));
            var_r28 = 0;
            goto block_12;
        }
        temp_r6_4 = *temp_r30;
        M2C_FIELD(temp_r6_4, u32 (**(**)(void **, M2C_UNK, u8 **, void *))(s32, s32), 0x1C)(temp_r30, 1, &sp10, temp_r6_4);
        /* add `extern f32 fn_8019E988(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3 = fn_8019E988((u32) &lbl_80216960, (u32) &lbl_80216980);
        M2C_FIELD(arg0, s8 *, 1) = 4;
        return temp_r3;
    }
block_12:
    M2C_FIELD(arg0, s32 *, 0x98) = var_r28;
    if (fn_8019C4B0((void *) temp_r31) == 4) {
        M2C_FIELD(arg0, s8 *, 3) = 1;
    }
    if (fn_8019C4B0((void *) temp_r31) == 2) {
        var_r5 = (int) (sp14);
        if ((var_r5 < 0x40) != 0) {

        } else {
            var_r5 = 0x40;
        }
        memcpy(arg0 + 0x58, sp10, var_r5);
    }
    temp_r3_2 = fn_8019C4B0((void *) temp_r31);
    if (((u32) (temp_r3_2 - 0xA) <= 2U) || (temp_r3_2 == 0x14) || (temp_r3_2 == 0xF)) {
        temp_r6_5 = *temp_r30;
        var_r3 = M2C_FIELD(temp_r6_5, u32 (**(**)(void **, M2C_UNK, u8 **, void *))(s32, s32), 0x1C)(temp_r30, 1, &sp10, temp_r6_5);
    } else {
        fn_801AA83C(&sp10, var_r28, &sp10, &sp8);
        temp_r6_6 = *temp_r30;
        M2C_FIELD(temp_r6_6, M2C_UNK (**)(void **, M2C_UNK, u8 **, void *), 0x20)(temp_r30, 0, &sp10, temp_r6_6);
        temp_r6_7 = *temp_r30;
        var_r3 = M2C_FIELD(temp_r6_7, u32 (**(**)(void **, M2C_UNK, u8 **, void *))(s32, s32), 0x1C)(temp_r30, 1, &sp8, temp_r6_7);
    }
    if ((u32) M2C_FIELD(temp_r31, u32 *, 0xDC) != 0U) {
        var_r3 = &lbl_8034BAB8;
        if (((u32 (*)(s32, s32)) lbl_8034BAB8) != NULL) {
            var_r3 = (unsigned int (**)(int, int)) (lbl_8034BAB8(temp_r31, M2C_FIELD(temp_r31, s32 *, 0x14)));
        }
    }
    M2C_FIELD(arg0, s8 *, 1) = 2;
    return (u32) var_r3;
}
