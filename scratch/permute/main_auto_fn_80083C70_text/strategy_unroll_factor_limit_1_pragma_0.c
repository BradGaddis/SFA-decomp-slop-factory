#pragma ppc_unroll_factor_limit 1
#include "types.h"

s32 fn_8001E258();                                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022BB20;
__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
__declspec(section ".data") extern M2C_UNK lbl_8022C364;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f32 lbl_803882D0;
extern const f32 lbl_803882D4;
extern const f32 lbl_80388308;
extern const f32 lbl_80388324;
extern const f32 lbl_80388338;

u32 fn_80083C70(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s16 temp_r23;
    s32 var_r25_2;
    s16 temp_r24;
    s16 temp_r24_2;
    s16 temp_r24_3;
    s16 temp_r25;
    s16 temp_r28;
    s16 temp_r3_4;
    s16 temp_r5;
    s16 var_r5;
    s32 temp_r4_2;
    s16 temp_r23_2;
    s32 var_r25_3;
    s32 var_r29;
    s32 var_r29_2;
    u32 *var_r4;
    s32 var_r5_2;
    u8 temp_r4;
    u32 var_r27;
    u32 var_r25;
    void *__restrict temp_r25_2;
    void *__restrict temp_r25_3;
    u8 *temp_r28_2;
    u8 *temp_r3;
    void *__restrict temp_r3_10;
    void *__restrict temp_r3_11;
    u8 *temp_r3_2;
    void *__restrict temp_r3_3;
    void *__restrict temp_r3_5;
    void *__restrict temp_r3_6;
    void *__restrict temp_r3_7;
    void *__restrict temp_r3_8;
    void *__restrict temp_r3_9;

    var_r25 = arg1;
    var_r27 = 0;
    temp_r3 = M2C_FIELD(arg0, void **, 0x104);
    if (temp_r3 != NULL) {
        var_r25 -= fn_8003A290(temp_r3 + 0x98, arg1);
    }
    if (((s8) M2C_FIELD(arg0, u8 *, 0x216) == 0) && (lbl_803882D4 == M2C_FIELD(arg0, f32 *, 0x254)) && ((s32) var_r25 > 0)) {
        M2C_FIELD(arg0, f32 *, 0x264) = (f32) lbl_803882D4;
        M2C_FIELD(arg0, s8 *, 0x219) = 0;
        M2C_FIELD(arg0, f32 *, 0x26C) = (f32) lbl_803882D4;
        var_r4 = M2C_FIELD(arg0, u32 **, 0x38C);
        if ((var_r4 != NULL) && ((u32) *var_r4 == (u32) M2C_FIELD(arg0, u32 *, 0x390))) {

        } else {
            var_r4 = NULL;
        }
        if (var_r4 != NULL) {
            M2C_FIELD(arg0, u32 **, 0x38C) = NULL;
        }
        fn_800213AC((s32) M2C_FIELD(arg0, u8 *, 0xE6), 0, (s32) arg3, (s32) arg2);
        temp_r3_2 = M2C_FIELD(arg0, void **, 0x104);
        if (temp_r3_2 != NULL) {
            temp_r5 = M2C_FIELD(temp_r3_2, s16 *, 0x22E);
            var_r5 = temp_r5 + 1;
            M2C_FIELD((temp_r3_2 + (temp_r5 * 2)), s16 *, 0x228) = 0x2580;
            if (var_r5 >= 3) {
                var_r5 = 0;
            }
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x104), s16 *, 0x22E) = var_r5;
        }
        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((s32) arg3 >= 0) && ((s32) arg3 <= 3) && ((s32) arg3 != (s8) M2C_FIELD(arg0, u8 *, 0x1FA))) {
            temp_r3_3 = M2C_FIELD(arg0, void **, 0x130);
            var_r5_2 = 0;
            if (temp_r3_3 != NULL) {
                M2C_FIELD(temp_r3_3, s8 *, 0x10D) = 1;
            }
        } else {
            var_r29 = 0;
            if ((s32) var_r25 > 0) {
                if (fn_8001E258() != 0) {
                    var_r29 = 1;
                    M2C_FIELD(arg0, s16 *, 0xDE) = 0;
                }
                if ((s8) M2C_FIELD(arg0, u8 *, 0x139) != 0) {
                    temp_r3_4 = M2C_FIELD(arg0, s16 *, 0xDE);
                    if (temp_r3_4 > 0) {
                        if (temp_r3_4 <= 1) {
                            var_r29 = 1;
                            M2C_FIELD(arg0, s16 *, 0xDE) = 0;
                        } else if ((s32) var_r25 < temp_r3_4) {
                            M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (temp_r3_4 - var_r25);
                        } else {
                            M2C_FIELD(arg0, s16 *, 0xDE) = 1;
                        }
                    }
                } else {
                    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) - var_r25);
                }
                if ((s32) M2C_FIELD(arg0, u8 *, 0x136) == 3) {
                    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0x40) {
                        M2C_FIELD(arg0, s16 *, 0xDE) = 0x40;
                    }
                } else if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
                    var_r29 = 1;
                    M2C_FIELD(arg0, s16 *, 0xDE) = 0;
                }
            }
            var_r5_2 = var_r29;
        }
        M2C_FIELD(arg0, u8 *, 0x216) = 1U;
        if (var_r5_2 != 0) {
            if ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) < 0x13) {
                fn_800213AC((s32) M2C_FIELD(arg0, u8 *, 0xE6), 1, (s32) arg3, (s32) arg2);
                M2C_FIELD(arg0, u8 *, 0x216) = 1U;
                M2C_FIELD(arg0, u8 *, 0x1FE) = 0x13U;
                M2C_FIELD(arg0, s8 *, 0x1FF) = 0;
                M2C_FIELD(arg0, s8 *, 0x367) = 1;
                M2C_FIELD(arg0, s16 *, 0xDE) = 0;
                M2C_FIELD(arg0, f32 *, 0x260) = (f32) lbl_80388324;
                M2C_FIELD(arg0, f32 *, 0x268) = (f32) lbl_803882D4;
                M2C_FIELD(arg0, f32 *, 0x26C) = (f32) lbl_803882D4;
                M2C_FIELD(arg0, u32 **, 0x38C) = NULL;
                temp_r3_5 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r23 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                if ((temp_r23 != 1) && ((s16) M2C_FIELD(temp_r3_5, s16 *, 6) != 0x1E)) {
                    fn_80094B80((u32) temp_r3_5, 0x1EU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
                    if (temp_r23 == 0) {
                        fn_80094B80(arg0 + 0x330, 0x1EU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
                    }
                }
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) == 0)) {
                    fn_8001D100(lbl_80388308);
                }
            }
            fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0xD1U, 0U, (u32) *((u8 *)&lbl_8022C364 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 2)), arg0, lbl_803882D0, lbl_803882D4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            fn_8012632C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
            var_r27 = 4;
        } else {
            if ((s32) var_r25 >= 0xC8) {
                M2C_FIELD(arg0, s8 *, 0x367) = 1;
                M2C_FIELD(arg0, u8 *, 0x1FE) = 0x12U;
                var_r29_2 = 2;
                M2C_FIELD(arg0, s8 *, 0x1FF) = 0;
                var_r27 = 3;
                temp_r3_6 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r25 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                if ((temp_r25 != 1) && ((s16) M2C_FIELD(temp_r3_6, s16 *, 6) != 0x1C)) {
                    fn_80094D18((u32) temp_r3_6, 0x1CU, (u32) var_r5_2, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                    if (temp_r25 == 0) {
                        fn_80094D18(arg0 + 0x330, 0x1CU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                    }
                }
            } else if ((s32) var_r25 >= 0x64) {
                M2C_FIELD(arg0, u8 *, 0x1FE) = 0x11U;
                var_r29_2 = 1;
                var_r27 = 2;
                M2C_FIELD(arg0, s8 *, 0x1FF) = 0;
                M2C_FIELD(arg0, s8 *, 0x367) = 1;
                var_r25_2 = 0x1A;
                if (fn_80015AFC(0U) & 1) {
                    var_r25_2 = 0x1B;
                }
                temp_r3_7 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r28 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                if ((temp_r28 != 1) && ((s16) M2C_FIELD(temp_r3_7, s16 *, 6) != var_r25_2)) {
                    fn_80094D18((u32) temp_r3_7, (u32) var_r25_2, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                    if (temp_r28 == 0) {
                        fn_80094D18(arg0 + 0x330, (u32) var_r25_2, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                    }
                }
            } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
                M2C_FIELD(arg0, u8 *, 0x1FE) = 0x11U;
                var_r29_2 = 0;
                var_r27 = 1;
                M2C_FIELD(arg0, s8 *, 0x1FF) = 0;
                M2C_FIELD(arg0, s8 *, 0x367) = 1;
                var_r25_3 = 0x1A;
                if (fn_80015AFC(0U) & 1) {
                    var_r25_3 = 0x1B;
                }
                temp_r3_8 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r24 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                if ((temp_r24 != 1) && ((s16) M2C_FIELD(temp_r3_8, s16 *, 6) != var_r25_3)) {
                    fn_80094D18((u32) temp_r3_8, (u32) var_r25_3, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                    if (temp_r24 == 0) {
                        fn_80094D18(arg0 + 0x330, (u32) var_r25_3, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                    }
                }
            } else {
                M2C_FIELD(arg0, s8 *, 0x1FF) = 9;
                temp_r28_2 = (u8 *)&lbl_8022C1E0 + 8;
                var_r29_2 = 0;
                var_r27 = 1;
                temp_r23_2 = *(temp_r28_2 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC));
                if (temp_r23_2 == 0) {
                    temp_r3_9 = M2C_FIELD(arg0, void **, 0x32C);
                    if ((temp_r23_2 != 1) && ((s16) M2C_FIELD(temp_r3_9, s16 *, 6) != 2)) {
                        fn_80094D18((u32) temp_r3_9, 2U, (u32) var_r5_2, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                        if (temp_r23_2 == 0) {
                            fn_80094D18(arg0 + 0x330, 2U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                        }
                    }
                    M2C_FIELD(arg0, u8 *, 0x1FE) = 1U;
                    M2C_FIELD(arg0, s8 *, 0x367) = 0;
                    M2C_FIELD(arg0, s8 *, 0x215) = 0;
                    M2C_FIELD(arg0, s32 *, 0x100) = 0;
                }
                temp_r4 = M2C_FIELD(arg0, u8 *, 0x200);
                if ((M2C_FIELD(((u8 *)&lbl_8022BB20 + ((s8) temp_r4 * 0x24)), s32 *, 0x20) & 0x10) && ((s8) M2C_FIELD(arg0, u8 *, 0x3A2) == 0)) {
                    temp_r3_10 = (void *)(arg0 + 0x330);
                    temp_r25_2 = M2C_FIELD(arg0, void **, 0x32C);
                    temp_r24_2 = *(temp_r28_2 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC));
                    if ((temp_r24_2 != 0) && ((s16) M2C_FIELD(temp_r3_10, s16 *, 6) != 0x7C)) {
                        fn_80094D18((u32) temp_r3_10, 0x7CU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                        if (temp_r24_2 == 1) {
                            fn_80094D18((u32) temp_r25_2, 0x7CU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                        }
                    }
                } else {
                    temp_r25_3 = M2C_FIELD(arg0, void **, 0x32C);
                    temp_r3_11 = (void *)(arg0 + 0x330);
                    temp_r24_3 = *(temp_r28_2 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC));
                    if (temp_r24_3 != 0) {
                        temp_r4_2 = (s8) temp_r4 + 0x6B;
                        if ((s16) M2C_FIELD(temp_r3_11, s16 *, 6) != temp_r4_2) {
                            fn_80094D18((u32) temp_r3_11, (u32) temp_r4_2, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                            if (temp_r24_3 == 1) {
                                fn_80094D18((u32) temp_r25_3, (s8) temp_r4 + 0x6B, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                            }
                        }
                    }
                }
            }
            if ((var_r29_2 == 2) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0)) {
                if ((s32) arg2 == 0x26) {
                    fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0xD2U, 0U, (u32) *((u8 *)&lbl_8022C364 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 2)), arg0, lbl_803882D0, lbl_803882D4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                } else {
                    fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0xD8U, 0U, (u32) *((u8 *)&lbl_8022C364 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 2)), arg0, lbl_803882D0, lbl_803882D4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                }
            }
            fn_8012632C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), (u32) var_r29_2, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
        }
    }
    return var_r27;
}
