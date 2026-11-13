#include "types.h"

f32 memcpy(u32, M2C_UNK *, u32);                    /* extern */
u32 memset(M2C_UNK, s32);                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80215B78;
__declspec(section ".data") extern M2C_UNK lbl_80260490;
__declspec(section ".data") extern M2C_UNK lbl_80261350;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK *lbl_80385770;
extern M2C_UNK lbl_80385B2C;
extern s32 lbl_80386470;
extern M2C_UNK *lbl_80386474;
extern M2C_UNK *lbl_80386478;
extern const f32 lbl_8038A928;

extern M2C_UNK fn_8012A7F4;
extern M2C_UNK fn_8012A79C;
u32 fn_8012A2DC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 sp28;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_r28;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_4;
    s32 var_r19_3;
    s32 var_r22;
    u16 var_r3;
    u16 var_r3_2;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r17;
    u32 temp_r18;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r18;
    u32 var_r19;
    u32 var_r19_2;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r6_3;
    void *temp_r6_4;
    u8 *var_r30;

    temp_r3_2 = fn_8015FFD4(0xA000);
    if (temp_r3_2 == 0) {
        return 0U;
    }
    temp_r28 = (((s32) (arg3 + 0x2027) / 8192) << 0xE) + 0x2000;
    temp_r3_3 = fn_8015FFD4(temp_r28);
    if (temp_r3_3 == 0) {
        return 0U;
    }
    temp_ret = memset(0, temp_r28);
    temp_ret_2 = OSGetTime(temp_ret, (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */));
    fn_801371C8(temp_ret_2, (u32) (u64) temp_ret_2, (u32) &sp28);
    fn_801F7320((u32) &sp8, (u32) ((u8 *)&lbl_80215B78 + 0x14), memcpy(temp_r3_3, lbl_80385770, 0x20U), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_f1 = memcpy(temp_r3_3 + 0x20, &sp8, 0x20U);
    var_r19 = temp_r3_3 + 0x40;
    if ((M2C_UNK *) lbl_80386478 == NULL) {
        lbl_80386478 = &lbl_80261350;
        if ((u32) (M2C_FIELD(&lbl_80261350, s32 *, 0) + 0xFFE00000) != -0x50D0U) {
            fn_8012FE48((u32) ((u8 *)&lbl_80215B78 + 0x30), 0xC6U, (u32) ((u8 *)&lbl_80215B78 + 0x40), temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        }
        var_r3 = 0;
        M2C_FIELD(&lbl_80261350, void **, 8) = (void *) (M2C_FIELD(&lbl_80261350, void **, 8) + &lbl_80261350);
loop_15:
        if (var_r3 < (u32) M2C_FIELD(&lbl_80261350, u32 *, 4)) {
            temp_r5 = (var_r3 * 8) & 0x7FFF8;
            temp_r0 = *(M2C_FIELD(&lbl_80261350, u8 **, 8) + temp_r5);
            if (temp_r0 != 0U) {
                *(M2C_FIELD(&lbl_80261350, u8 **, 8) + temp_r5) = (unsigned char) ((u8 *)&lbl_80261350 + temp_r0);
                temp_r6 = (void *) (*(M2C_FIELD(&lbl_80261350, u8 **, 8) + temp_r5));
                if ((u8) (void *) M2C_FIELD(temp_r6, u8 *, 0x23) == 0) {
                    M2C_FIELD(temp_r6, void **, 8) = (void *) ((u8 *)&lbl_80261350 + M2C_FIELD(temp_r6, void **, 8));
                    M2C_FIELD(*(M2C_FIELD(&lbl_80261350, u8 **, 8) + temp_r5), s8 *, 0x23) = 1;
                }
            }
            temp_r5_2 = temp_r5 + 4;
            temp_r0_2 = *(M2C_FIELD(&lbl_80261350, u8 **, 8) + temp_r5_2);
            if (temp_r0_2 != 0U) {
                *(M2C_FIELD(&lbl_80261350, u8 **, 8) + temp_r5_2) = (unsigned char) ((u8 *)&lbl_80261350 + temp_r0_2);
                temp_r6_2 = (void *) (*(M2C_FIELD(&lbl_80261350, u8 **, 8) + temp_r5_2));
                if ((u8) (void *) M2C_FIELD(temp_r6_2, u8 *, 2) == 0) {
                    M2C_FIELD(temp_r6_2, void **, 8) = (void *) ((u8 *)&lbl_80261350 + M2C_FIELD(temp_r6_2, void **, 8));
                    M2C_FIELD(*(M2C_FIELD(&lbl_80261350, u8 **, 8) + temp_r5_2), s8 *, 2) = 1;
                }
            }
            var_r3 += 1;
            goto loop_15;
        }
    }
    temp_r4 = *M2C_FIELD(lbl_80386478, void ***, 8);
    if ((u32) M2C_FIELD(temp_r4, u32 *, 4) == 9U) {
        temp_r18 = M2C_FIELD(temp_r4, u16 *, 2) * M2C_FIELD(temp_r4, u16 *, 0);
        memcpy(temp_r3_3 + 0x40, M2C_FIELD(temp_r4, M2C_UNK **, 8), temp_r18);
        var_r19 += temp_r18;
    }
    temp_f1_2 = memcpy(var_r19, M2C_FIELD(M2C_FIELD(M2C_FIELD(lbl_80386478, void ***, 8), void **, 4), M2C_UNK **, 8), 0x200U);
    var_r18 = var_r19 + 0x200;
    if ((M2C_UNK *) lbl_80386474 == NULL) {
        lbl_80386474 = &lbl_80260490;
        if ((u32) (M2C_FIELD(&lbl_80260490, s32 *, 0) + 0xFFE00000) != -0x50D0U) {
            fn_8012FE48((u32) ((u8 *)&lbl_80215B78 + 0x30), 0xC6U, (u32) ((u8 *)&lbl_80215B78 + 0x40), temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        }
        var_r3_2 = 0;
        M2C_FIELD(&lbl_80260490, void **, 8) = (void *) (M2C_FIELD(&lbl_80260490, void **, 8) + &lbl_80260490);
loop_29:
        if (var_r3_2 < (u32) M2C_FIELD(&lbl_80260490, u32 *, 4)) {
            temp_r5_3 = (var_r3_2 * 8) & 0x7FFF8;
            temp_r0_3 = *(M2C_FIELD(&lbl_80260490, u8 **, 8) + temp_r5_3);
            if (temp_r0_3 != 0U) {
                *(M2C_FIELD(&lbl_80260490, u8 **, 8) + temp_r5_3) = (unsigned char) ((u8 *)&lbl_80260490 + temp_r0_3);
                temp_r6_3 = (void *) (*(M2C_FIELD(&lbl_80260490, u8 **, 8) + temp_r5_3));
                if ((u8) (void *) M2C_FIELD(temp_r6_3, u8 *, 0x23) == 0) {
                    M2C_FIELD(temp_r6_3, void **, 8) = (void *) ((u8 *)&lbl_80260490 + M2C_FIELD(temp_r6_3, void **, 8));
                    M2C_FIELD(*(M2C_FIELD(&lbl_80260490, u8 **, 8) + temp_r5_3), s8 *, 0x23) = 1;
                }
            }
            temp_r5_4 = temp_r5_3 + 4;
            temp_r0_4 = *(M2C_FIELD(&lbl_80260490, u8 **, 8) + temp_r5_4);
            if (temp_r0_4 != 0U) {
                *(M2C_FIELD(&lbl_80260490, u8 **, 8) + temp_r5_4) = (unsigned char) ((u8 *)&lbl_80260490 + temp_r0_4);
                temp_r6_4 = (void *) (*(M2C_FIELD(&lbl_80260490, u8 **, 8) + temp_r5_4));
                if ((u8) (void *) M2C_FIELD(temp_r6_4, u8 *, 2) == 0) {
                    M2C_FIELD(temp_r6_4, void **, 8) = (void *) ((u8 *)&lbl_80260490 + M2C_FIELD(temp_r6_4, void **, 8));
                    M2C_FIELD(*(M2C_FIELD(&lbl_80260490, u8 **, 8) + temp_r5_4), s8 *, 2) = 1;
                }
            }
            var_r3_2 += 1;
            goto loop_29;
        }
    }
    var_r19_2 = 0U;
    var_r22 = 0;
loop_34:
    if (var_r19_2 < (u32) (M2C_UNK *) M2C_FIELD(lbl_80386474, u32 *, (void *) 4)) {
        temp_r4_2 = (void *) (*(M2C_FIELD(lbl_80386474, u8 **, 8) + var_r22));
        if ((u32) M2C_FIELD(temp_r4_2, u32 *, 4) == 9U) {
            temp_r17 = M2C_FIELD(temp_r4_2, u16 *, 2) * M2C_FIELD(temp_r4_2, u16 *, 0);
            memcpy(var_r18, M2C_FIELD(temp_r4_2, M2C_UNK **, 8), temp_r17);
            var_r18 += temp_r17;
        }
        var_r19_2 += 1;
        var_r22 += 8;
        goto loop_34;
    }
    memcpy(var_r18, M2C_FIELD(M2C_FIELD(M2C_FIELD(lbl_80386474, void **, 8), void **, 4), M2C_UNK **, 8), 0x200U);
    M2C_FIELD(temp_r3_3, u32 *, 0x1C40) = fn_8001EBF4(0x1C40U);
    var_r19_3 = 0;
    var_r30 = (unsigned char *) (temp_r3_3 + 0x2000);
    do {
        M2C_FIELD(var_r30, s32 *, 0xC) = 0;
        lbl_80386470 = 0;
        memcpy((u32) (var_r30 + 4), (u8 *)&lbl_80215B78 + (int *) 0x6C, 8U);
        memcpy((u32) (var_r30 + 0x14), (M2C_UNK *) arg2, arg3);
        M2C_FIELD(var_r30, u32 *, 0x10) = arg3;
        var_r19_3 += 1;
        M2C_FIELD(var_r30, u32 *, 0) = fn_8001EBF4(arg3 + 0x10);
        var_r30 += ((s32) (arg3 + 0x2013) / 8192) << 0xD;
    } while (var_r19_3 < 2);
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_8012A7F4);
        M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *)) (fn_8012A79C);
        fn_801FA8A0(temp_r3 + 0x38, arg1, 0x20U, M2C_ERROR(/* Read from unset register $r6 */));
        M2C_FIELD(temp_r3, u32 *, 0x58) = temp_r3_3;
        M2C_FIELD(temp_r3, s32 *, 0x5C) = temp_r28;
        M2C_FIELD(temp_r3, u32 *, 0x68) = arg4;
        M2C_FIELD(temp_r3, u32 *, 0x108) = temp_r3_2;
        M2C_FIELD(temp_r3, s32 *, 0x10C) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x114) = 0xE00;
        M2C_FIELD(temp_r3, u32 *, 0x60) = arg2;
        M2C_FIELD(temp_r3, u32 *, 0x64) = arg3;
        M2C_FIELD(temp_r3, s32 *, 0x34) = 0;
        M2C_FIELD(&lbl_80385B2C, u8 *, 1) = (u8) (M2C_FIELD(&lbl_80385B2C, u8 *, 1) | 2);
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) lbl_8038A928;
    }
    return temp_r3;
}
