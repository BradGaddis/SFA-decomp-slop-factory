#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
__declspec(section ".data") extern M2C_UNK lbl_8022C364;
__declspec(section ".data") extern M2C_UNK lbl_8029B2F0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802BD0A0;
__declspec(section ".data") extern M2C_UNK lbl_802C0310;
__declspec(section ".data") extern M2C_UNK lbl_802C031C;
extern s32 lbl_80386170;
extern s32 lbl_80386174;
extern f32 lbl_803882D0;
extern const f32 lbl_803882D4;
extern f32 lbl_80388308;
extern const f32 lbl_80388324;
extern const f32 lbl_80388334;
extern const f32 lbl_80388338;
extern const f32 lbl_8038833C;
extern const f32 lbl_80388340;
extern const f32 lbl_8038834C;
extern f32 lbl_80388350;
extern const f32 lbl_80388354;
extern f64 lbl_80388358;
extern const f32 lbl_80388364;
extern const f32 lbl_80388368;

u32 fn_80082DA0(u32 arg0, u32 arg1, u32 arg2) {
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    s16 temp_r28_15;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f5;
    s16 temp_r28_10;
    s16 temp_r28_11;
    s16 temp_r28_12;
    s16 temp_r28_13;
    s16 temp_r28_14;
    M2C_UNK sp20;
    s16 temp_r28_16;
    s16 temp_r28_17;
    s16 temp_r28_18;
    s16 temp_r28_2;
    s16 temp_r28_3;
    s16 temp_r28_4;
    s16 temp_r28_5;
    s16 temp_r28_6;
    s16 temp_r28_7;
    s16 temp_r28_8;
    s16 temp_r28_9;
    s16 temp_r5_2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 var_r0;
    s32 var_r29;
    u32 temp_r3;
    u32 var_r3;
    u8 temp_r30;
    u8 temp_r30_2;
    u8 temp_r30_3;
    u8 temp_r3_16;
    u8 temp_r3_3;
    u8 temp_r6;
    u8 *temp_r28;
    void *__restrict temp_r3_10;
    void *__restrict temp_r3_11;
    void *__restrict temp_r3_12;
    void *__restrict temp_r3_13;
    void *__restrict temp_r3_14;
    void *__restrict temp_r3_15;
    void *__restrict temp_r3_17;
    void *__restrict temp_r3_18;
    void *__restrict temp_r3_2;
    void *__restrict temp_r3_4;
    void *__restrict temp_r3_5;
    void *__restrict temp_r3_6;
    void *__restrict temp_r3_7;
    void *__restrict temp_r3_8;
    void *__restrict temp_r3_9;
    void *__restrict temp_r5;
    u8 *temp_r7;

    var_r29 = 0;
    if (((s8) M2C_FIELD(arg0, u8 *, 0x1FC) != 0) || ((s8) M2C_FIELD(arg0, u8 *, 0x1FD) != 0)) {
        temp_r3 = fn_8003ACC4(arg0 + 0x80, lbl_8038833C);
        if (temp_r3 != 0) {
            temp_r6 = M2C_FIELD(arg0, u8 *, 0x1FA);
            temp_r28 = (u8 *)&lbl_8029B2F0 + ((s8) temp_r6 * 0xBC);
            temp_r5 = temp_r28 + 0x2C;
            if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 0xA) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 6)) && !(*((u8 *)&lbl_802BD0A0 + ((s8) temp_r6 * 2)) & 0x800)) {
                var_r0 = 0;
            } else {
                temp_f2 = M2C_FIELD(temp_r3, f32 *, 0x80) - M2C_FIELD(temp_r5, f32 *, 0x24);
                temp_f1 = M2C_FIELD(temp_r3, f32 *, 0x84) - M2C_FIELD(temp_r5, f32 *, 0x28);
                sp28 = temp_f2;
                *((s32 *) &sp2C) = temp_f1;
                sp30 = M2C_FIELD(temp_r3, f32 *, 0x88) - M2C_FIELD(temp_r5, f32 *, 0x2C);
                fn_80013160(temp_f1, temp_f2);
                if (sp30 > lbl_803882D4) {
                    var_r0 = 0;
                } else {
                    temp_f1_2 = -sp30;
                    temp_f4 = M2C_FIELD(temp_r28, f32 *, 0x98);
                    temp_f5 = M2C_FIELD(temp_r28, f32 *, 0x94);
                    if (((f32) ((f64) temp_f4 * fabs(sp28)) > ((temp_f1_2 * temp_f5) + lbl_80388338)) || ((f32) ((f64) temp_f4 * fabs(sp2C)) > ((M2C_FIELD(temp_r28, f32 *, 0x20) * (temp_f1_2 * temp_f5)) + lbl_80388338))) {
                        var_r0 = 0;
                    } else {
                        var_r0 = 1;
                    }
                }
            }
            if (var_r0 != 0) {
                M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), s8 *, 0x14) = 1;
            } else {
                M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), s8 *, 0x14) = 0;
            }
        } else {
            M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), s8 *, 0x14) = 0;
        }
        if ((s8) M2C_FIELD(arg0, u8 *, 0x114) != 0) {
            temp_r7 = (u8 *)&lbl_802A2B60 + 0x14;
            if ((s8) *(temp_r7 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)) != 0) {
                M2C_FIELD(arg0, u32 *, 0x100) = temp_r3;
                M2C_FIELD(arg0, f32 *, 0x260) = (f32) lbl_80388354;
                *(temp_r7 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)) = 0;
                M2C_FIELD(arg0, u8 *, 0x1FE) = 0xEU;
                M2C_FIELD(arg0, s8 *, 0x1FF) = 0;
                M2C_FIELD(arg0, s8 *, 0x367) = 1;
                temp_r3_2 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r28_2 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                if ((temp_r28_2 != 1) && ((s16) M2C_FIELD(temp_r3_2, s16 *, 6) != 6)) {
                    fn_80094B80((u32) temp_r3_2, 6U, 0xEU, 0U, (u32) temp_r7, M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                    if (temp_r28_2 == 0) {
                        fn_80094B80(arg0 + 0x330, 6U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                    }
                }
                var_r29 = 1;
            }
        }
    } else {
        M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), s8 *, 0x14) = 0;
    }
    if (var_r29 == 0) {
        temp_r3_3 = M2C_FIELD(arg0, u8 *, 0x1FC);
        if ((s8) temp_r3_3 != 0) {
            if (((s8) M2C_FIELD(arg0, u8 *, 0x114) != 0) && ((s8) temp_r3_3 != 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x119) != 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x3A2) == 0)) {
                M2C_FIELD(arg0, u8 *, 0x1FE) = 0xCU;
                M2C_FIELD(arg0, s8 *, 0x1FF) = 7;
                temp_r30 = M2C_FIELD(arg0, u8 *, 0x200);
                temp_r3_4 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r28_3 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                if (temp_r28_3 != 1) {
                    temp_r4 = (s8) temp_r30 + 0x8E;
                    if ((s16) M2C_FIELD(temp_r3_4, s16 *, 6) != temp_r4) {
                        fn_80094B80((u32) temp_r3_4, (u32) temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
                        if (temp_r28_3 == 0) {
                            fn_80094B80(arg0 + 0x330, (s8) temp_r30 + 0x8E, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
                        }
                    }
                }
            } else if (((s16) M2C_FIELD(arg0, s16 *, 0x11E) != 0) || (M2C_FIELD(arg0, s16 *, 0x124) != 0) || (fabs(M2C_FIELD(&lbl_802C0310, f32 *, 0)) > (f32) lbl_80388358) || (fabs(M2C_FIELD(&lbl_802C0310, f32 *, 8)) > (f32) lbl_80388358)) {
                if (fabs(M2C_FIELD(&lbl_802C0310, f32 *, 0)) > fabs(M2C_FIELD(&lbl_802C0310, f32 *, 8))) {
                    if (M2C_FIELD(&lbl_802C0310, f32 *, 0) > lbl_803882D4) {
                        M2C_FIELD(arg0, u8 *, 0x1FE) = 4U;
                        temp_r3_5 = M2C_FIELD(arg0, void **, 0x32C);
                        temp_r28_4 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                        if ((temp_r28_4 != 1) && ((s16) M2C_FIELD(temp_r3_5, s16 *, 6) != 7)) {
                            fn_80094B80((u32) temp_r3_5, 7U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                            if (temp_r28_4 == 0) {
                                fn_80094B80(arg0 + 0x330, 7U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                            }
                        }
                    } else {
                        M2C_FIELD(arg0, u8 *, 0x1FE) = 4U;
                        temp_r3_6 = M2C_FIELD(arg0, void **, 0x32C);
                        temp_r28_5 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                        if ((temp_r28_5 != 1) && ((s16) M2C_FIELD(temp_r3_6, s16 *, 6) != 8)) {
                            fn_80094B80((u32) temp_r3_6, 8U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                            if (temp_r28_5 == 0) {
                                fn_80094B80(arg0 + 0x330, 8U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                            }
                        }
                    }
                } else {
                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                    if (M2C_FIELD(&lbl_802C0310, f32 *, 8) == lbl_803882D4) {
                        if (M2C_FIELD(&lbl_802C0310, f32 *, 8) > lbl_80388340) {
                            M2C_FIELD(arg0, u8 *, 0x1FE) = 3U;
                            temp_r3_7 = M2C_FIELD(arg0, void **, 0x32C);
                            temp_r28_6 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                            if ((temp_r28_6 != 1) && ((s16) M2C_FIELD(temp_r3_7, s16 *, 6) != 6)) {
                                fn_80094B80((u32) temp_r3_7, 6U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                                if (temp_r28_6 == 0) {
                                    fn_80094B80(arg0 + 0x330, 6U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                                }
                            }
                        } else {
                            M2C_FIELD(arg0, u8 *, 0x1FE) = 4U;
                            temp_r3_8 = M2C_FIELD(arg0, void **, 0x32C);
                            temp_r28_7 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                            if ((temp_r28_7 != 1) && ((s16) M2C_FIELD(temp_r3_8, s16 *, 6) != 5)) {
                                fn_80094B80((u32) temp_r3_8, 5U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                                if (temp_r28_7 == 0) {
                                    fn_80094B80(arg0 + 0x330, 5U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                                }
                            }
                        }
                    } else {
                        M2C_FIELD(arg0, u8 *, 0x1FE) = 4U;
                        temp_r3_9 = M2C_FIELD(arg0, void **, 0x32C);
                        temp_r28_8 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                        if ((temp_r28_8 != 1) && ((s16) M2C_FIELD(temp_r3_9, s16 *, 6) != 9)) {
                            fn_80094B80((u32) temp_r3_9, 9U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                            if (temp_r28_8 == 0) {
                                fn_80094B80(arg0 + 0x330, 9U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                            }
                        }
                    }
                }
            } else {
                temp_r3_10 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r5_2 = M2C_FIELD(temp_r3_10, s16 *, 6);
                if (temp_r5_2 == 0xC) {
                    temp_r28_9 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                    if ((temp_r28_9 != 1) && (temp_r5_2 != 0xD)) {
                        fn_80094D18((u32) temp_r3_10, 0xDU, (u32) temp_r5_2, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                        if (temp_r28_9 == 0) {
                            fn_80094D18(arg0 + 0x330, 0xDU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                        }
                    }
                    M2C_FIELD(arg0, u8 *, 0x1FE) = 1U;
                } else {
                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                    if (M2C_FIELD(temp_r3_10, f32 *, 0x10) == lbl_803882D0) {
                        if (M2C_FIELD(&lbl_802C031C, f32 *, 4) > lbl_8038834C) {
                            M2C_FIELD(arg0, u8 *, 0x1FE) = 2U;
                            temp_r3_11 = M2C_FIELD(arg0, void **, 0x32C);
                            temp_r28_10 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                            if ((temp_r28_10 != 1) && ((s16) M2C_FIELD(temp_r3_11, s16 *, 6) != 4)) {
                                fn_80094B80((u32) temp_r3_11, 4U, (u32) temp_r5_2, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                                if (temp_r28_10 == 0) {
                                    fn_80094B80(arg0 + 0x330, 4U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                                }
                            }
                        } else if (M2C_FIELD(&lbl_802C031C, f32 *, 4) < lbl_80388350) {
                            M2C_FIELD(arg0, u8 *, 0x1FE) = 2U;
                            temp_r3_12 = M2C_FIELD(arg0, void **, 0x32C);
                            temp_r28_11 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                            if ((temp_r28_11 != 1) && ((s16) M2C_FIELD(temp_r3_12, s16 *, 6) != 3)) {
                                fn_80094B80((u32) temp_r3_12, 3U, (u32) temp_r5_2, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                                if (temp_r28_11 == 0) {
                                    fn_80094B80(arg0 + 0x330, 3U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                                }
                            }
                        } else {
                            temp_r30_2 = M2C_FIELD(arg0, u8 *, 0x200);
                            temp_r28_12 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                            if (temp_r28_12 != 1) {
                                temp_r4_2 = (s8) temp_r30_2 + 0x21;
                                if (temp_r5_2 != temp_r4_2) {
                                    fn_80094B80((u32) temp_r3_10, (u32) temp_r4_2, (u32) temp_r5_2, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                                    if (temp_r28_12 == 0) {
                                        fn_80094B80(arg0 + 0x330, (s8) temp_r30_2 + 0x21, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                                    }
                                }
                            }
                            M2C_FIELD(arg0, u8 *, 0x1FE) = 1U;
                        }
                    }
                }
            }
        } else if (M2C_FIELD(arg0, f32 *, 0x140) < (M2C_FIELD(arg0, f32 *, 0x184) - lbl_80388334)) {
            if (((void *) M2C_FIELD(arg0, void **, 0x130) != NULL) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0)) {
                M2C_FIELD(arg0, s32 *, 0x2D4) = 0;
                M2C_FIELD(arg0, s32 *, 0x2D4) = 0;
                M2C_FIELD(arg0, s8 *, 0x3A4) = 0;
                M2C_FIELD(arg0, f32 *, 0x148) = (f32) (M2C_FIELD(arg0, f32 *, 0x148) + M2C_FIELD(arg0, f32 *, 0x318));
                M2C_FIELD(arg0, f32 *, 0x14C) = (f32) (M2C_FIELD(arg0, f32 *, 0x14C) + M2C_FIELD(arg0, f32 *, 0x31C));
                M2C_FIELD(arg0, f32 *, 0x150) = (f32) (M2C_FIELD(arg0, f32 *, 0x150) + M2C_FIELD(arg0, f32 *, 0x320));
                M2C_FIELD(arg0, f32 *, 0x13C) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x130), f32 *, 0x70);
                M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x130), f32 *, 0x74);
                M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x130), f32 *, 0x78);
                M2C_FIELD(arg0, f32 *, 0x148) = (f32) lbl_803882D4;
                M2C_FIELD(arg0, f32 *, 0x14C) = (f32) lbl_803882D4;
                M2C_FIELD(arg0, f32 *, 0x150) = (f32) lbl_803882D4;
                M2C_FIELD(arg0, s16 *, 0x154) = 0;
                M2C_FIELD(arg0, s16 *, 0x156) = 0;
                M2C_FIELD(arg0, s16 *, 0x158) = 0;
                M2C_FIELD(arg0, s16 *, 0x15A) = 0;
                M2C_FIELD(arg0, s16 *, 0x15C) = 0;
                M2C_FIELD(arg0, s16 *, 0x15E) = 0;
            } else {
                if ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) < 0x13) {
                    fn_800213AC((s32) M2C_FIELD(arg0, u8 *, 0xE6), 1, (s32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), -1);
                    M2C_FIELD(arg0, s8 *, 0x216) = 1;
                    M2C_FIELD(arg0, u8 *, 0x1FE) = 0x13U;
                    M2C_FIELD(arg0, s8 *, 0x1FF) = 0;
                    M2C_FIELD(arg0, s8 *, 0x367) = 1;
                    M2C_FIELD(arg0, s16 *, 0xDE) = 0;
                    M2C_FIELD(arg0, f32 *, 0x260) = (f32) lbl_80388324;
                    M2C_FIELD(arg0, f32 *, 0x268) = (f32) lbl_803882D4;
                    M2C_FIELD(arg0, f32 *, 0x26C) = (f32) lbl_803882D4;
                    M2C_FIELD(arg0, s32 *, 0x38C) = 0;
                    temp_r3_13 = M2C_FIELD(arg0, void **, 0x32C);
                    temp_r28_13 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                    if ((temp_r28_13 != 1) && ((s16) M2C_FIELD(temp_r3_13, s16 *, 6) != 0x1E)) {
                        fn_80094B80((u32) temp_r3_13, 0x1EU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
                        if (temp_r28_13 == 0) {
                            fn_80094B80(arg0 + 0x330, 0x1EU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
                        }
                    }
                    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) == 0)) {
                        fn_8001D100(lbl_80388308);
                    }
                }
                fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0xD7U, 0U, (u32) *((u8 *)&lbl_8022C364 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 2)), arg0, lbl_803882D0, lbl_803882D4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                M2C_FIELD(arg0, u8 *, 0x1FE) = 0x14U;
                temp_r3_14 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r28_14 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                if ((temp_r28_14 != 1) && ((s16) M2C_FIELD(temp_r3_14, s16 *, 6) != 0x1F)) {
                    fn_80094B80((u32) temp_r3_14, 0x1FU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                    if (temp_r28_14 == 0) {
                        fn_80094B80(arg0 + 0x330, 0x1FU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                    }
                }
            }
        } else {
            M2C_FIELD(arg0, u8 *, 0x1FE) = 6U;
            temp_r3_15 = M2C_FIELD(arg0, void **, 0x32C);
            temp_r28_15 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
            if ((temp_r28_15 != 1) && ((s16) M2C_FIELD(temp_r3_15, s16 *, 6) != 0xC)) {
                fn_80094B80((u32) temp_r3_15, 0xCU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                if (temp_r28_15 == 0) {
                    fn_80094B80(arg0 + 0x330, 0xCU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                }
            }
        }
    }
    temp_r3_16 = M2C_FIELD(arg0, u8 *, 0x134);
    if ((s8) temp_r3_16 != 0) {
        M2C_FIELD(arg0, u8 *, 0x11D) = temp_r3_16;
        M2C_FIELD(arg0, u8 *, 0x134) = 0U;
    }
    if (((s8) M2C_FIELD(arg0, u8 *, 0x11D) != 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x3A2) == 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) != 0)) {
        M2C_FIELD(arg0, u8 *, 0x1FE) = 0xAU;
        M2C_FIELD(arg0, s8 *, 0x1FF) = 0;
        M2C_FIELD(arg0, s8 *, 0x367) = 1;
        if ((s8) M2C_FIELD(arg0, u8 *, 0x11D) > 0) {
            temp_r3_17 = M2C_FIELD(arg0, void **, 0x32C);
            temp_r28_16 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
            if ((temp_r28_16 != 1) && ((s16) M2C_FIELD(temp_r3_17, s16 *, 6) != 0xB)) {
                fn_80094B80((u32) temp_r3_17, 0xBU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                if (temp_r28_16 == 0) {
                    fn_80094B80(arg0 + 0x330, 0xBU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                }
            }
        } else {
            temp_r3_18 = M2C_FIELD(arg0, void **, 0x32C);
            temp_r28_17 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
            if ((temp_r28_17 != 1) && ((s16) M2C_FIELD(temp_r3_18, s16 *, 6) != 0xA)) {
                fn_80094B80((u32) temp_r3_18, 0xAU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                if (temp_r28_17 == 0) {
                    fn_80094B80(arg0 + 0x330, 0xAU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
                }
            }
        }
        fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0xCBU, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        if ((s32) M2C_FIELD(arg0, u8 *, 0x1FB) == 5) {
            fn_800D335C((u32) &sp20, (u32) &lbl_80386170, arg0, 0x1BEU, 0U, 0U, 0U, 1U, lbl_803882D0);
            sp18 = lbl_80386170;
            sp1C = lbl_80386174;
            fn_800D2D78(&sp18, arg0 + 0x13C);
            sp10 = lbl_80386170;
            sp14 = lbl_80386174;
            fn_800D32DC(&sp10, 0, lbl_80386170, M2C_ERROR(/* Read from unset register $r6 */));
            sp8 = lbl_80386170;
            spC = lbl_80386174;
            fn_800D1D54((u32) &sp8, 4U);
        }
    }
    var_r3 = (s32) ((f32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA) + ((lbl_80388364 * M2C_FIELD(arg0, f32 *, 0x13C)) + (lbl_80388368 * M2C_FIELD(arg0, f32 *, 0x144)))) & 0xF;
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((M2C_FIELD(arg0, f32 *, 0x264) == (f32) (var_r3 + 0x708)) && ((s8) M2C_FIELD(arg0, u8 *, 0x3A2) == 0)) {
        M2C_FIELD(arg0, u8 *, 0x1FE) = 0xBU;
        M2C_FIELD(arg0, s8 *, 0x1FF) = 0;
        M2C_FIELD(arg0, s8 *, 0x367) = 1;
        temp_r30_3 = M2C_FIELD(arg0, u8 *, 0x200);
        var_r3 = (u32) M2C_FIELD(arg0, void **, 0x32C);
        temp_r28_18 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
        if (temp_r28_18 != 1) {
            temp_r4_3 = (s8) temp_r30_3 + 0x8E;
            if ((s16) M2C_FIELD(var_r3, s16 *, 6) != temp_r4_3) {
                var_r3 = fn_80094B80(var_r3, (u32) temp_r4_3, 0U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
                if (temp_r28_18 == 0) {
                    /* add `extern f32 fn_80094B80(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    var_r3 = fn_80094B80(arg0 + 0x330, (s8) temp_r30_3 + 0x8E, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
                }
            }
        }
    }
    return var_r3;
}
