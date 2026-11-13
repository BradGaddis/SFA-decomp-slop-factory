#include "types.h"

__declspec(section ".data") extern s32 lbl_8036C610;

extern M2C_UNK sp40();
extern M2C_UNK sp44();
extern M2C_UNK sp30();
extern M2C_UNK sp34();
u32 fn_801CF888(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    void **sp3C;
    void **sp2C;
    s32 sp24;
    s32 sp1C;
    s32 sp14;
    s32 spC;
    s32 sp8;
    s32 temp_r24;
    s32 temp_r24_2;
    s32 temp_r28;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 var_r0;
    s32 var_r24;
    void *temp_r5;
    void *temp_r6;
    void *temp_r6_2;
    temp_r6_3 * void;
    void *temp_r6_4;

    u32 sp28;
    u32 sp20;
    u32 sp48;
    u32 sp18;
    u32 sp10;
    u32 sp38;
    if (fn_801CE870(arg0, arg1, arg2, arg3, (u32) &sp8) != 0) {
        if (sp8 != 0) {
            temp_r4 = M2C_FIELD(arg0, s32 *, 0x1F88);
            if (temp_r4 != 8) {
                fn_801CD2D8(arg0, (u32) temp_r4, 0U);
                if (sp3C != NULL) {
                    temp_r24 = arg3 + 0x12;
                    if (M2C_FIELD(*sp3C, s32 (**)(void **, M2C_UNK), 0x24)(sp3C, 0) < temp_r24) {
                        var_r0 = 0;
                    } else {
                        M2C_FIELD(*sp3C, M2C_UNK (**)(void **, M2C_UNK, s32 *, s32 *), 0x18)(sp3C, 0, &sp24);
                        fn_801B0C68();
                        temp_r6 = *sp3C;
                        M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x20)(sp3C, 1, &sp24, temp_r6);
                        if (sp28 == 0) {
                            var_r0 = 0;
                        } else {
                            temp_r24_2 = temp_r24 - sp28;
                            if (temp_r24_2 > 0) {
                                M2C_FIELD(*sp3C, M2C_UNK (**)(void **, M2C_UNK, s32 *, s32 *), 0x18)(sp3C, 0, (s32 *) temp_r24_2, &sp1C);
                                fn_801B0C68();
                                temp_r6_2 = *sp3C;
                                M2C_FIELD(temp_r6_2, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x20)(sp3C, 1, &sp1C, temp_r6_2);
                                if (sp20 != temp_r24_2) {
                                    lbl_8036C610 += 1;
                                }
                            }
                            var_r0 = 1;
                        }
                    }
                    if (var_r0 == 1) {
                        if (sp40 != NULL) {
                            sp40(arg0, 0);
                        }
                        if (sp44 != NULL) {
                            sp44(sp48, 0);
                        }
                    }
                }
            }
        }
        return 1U;
    }
    temp_r4_2 = M2C_FIELD(arg0, s32 *, 0x1F88);
    if (temp_r4_2 == 8) {
        var_r24 = 1;
    } else {
        fn_801CD2D8(arg0, (u32) temp_r4_2, arg1);
        if (sp2C == NULL) {
            var_r24 = 1;
        } else {
            temp_r5 = *sp2C;
            if (M2C_FIELD(temp_r5, s32 (**)(void **, M2C_UNK, void *), 0x24)(sp2C, 0, temp_r5) < (s32) arg3) {
                var_r24 = 0;
            } else {
                M2C_FIELD(*sp2C, M2C_UNK (**)(void **, M2C_UNK, u32, s32 *), 0x18)(sp2C, 0, arg3, &sp14);
                fn_801B0C68();
                temp_r6_3 = *sp2C;
                M2C_FIELD(temp_r6_3, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x20)(sp2C, 1, &sp14, temp_r6_3);
                if (sp18 == 0) {
                    var_r24 = 0;
                } else {
                    temp_r28 = arg3 - sp18;
                    if (temp_r28 > 0) {
                        M2C_FIELD(*sp2C, M2C_UNK (**)(void **, M2C_UNK, u32, s32 *), 0x18)(sp2C, 0, (u32) temp_r28, &spC);
                        fn_801B0C68();
                        temp_r6_4 = *sp2C;
                        M2C_FIELD(temp_r6_4, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x20)(sp2C, 1, &spC, temp_r6_4);
                        if (sp10 != temp_r28) {
                            lbl_8036C610 += 1;
                        }
                    }
                    var_r24 = 1;
                }
            }
            if (var_r24 == 1) {
                if (sp30 != NULL) {
                    sp30(arg0, arg1);
                }
                if (sp34 != NULL) {
                    sp34(sp38, arg1);
                }
            }
        }
    }
    return (u32) var_r24;
}
