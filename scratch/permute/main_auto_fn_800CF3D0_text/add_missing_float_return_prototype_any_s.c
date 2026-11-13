#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802133C0;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern s32 *lbl_80386178;
extern u32 lbl_8038617C;
extern u32 lbl_80386180;
extern s32 lbl_803862B4;
extern f32 lbl_803893A0;

extern void *memcpy(...);
void fn_800CF3D0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0) {
    u32 sp4C;
    u8 *sp50;
    u32 *sp48;                                      /* compiler-managed */
    u32 sp44;
    u32 *sp40;
    u32 sp3C;
    u32 *sp38;
    u32 sp34;
    u32 *sp30;
    u32 sp2C;
    u32 *sp28;
    u32 sp24;
    u32 *sp20;
    u32 sp1C;
    u32 *sp18;
    u32 sp14;
    u32 *sp10;
    u32 spC;
    u32 *sp8;
    s16 var_r6;
    s32 *temp_r25;
    s32 *temp_r31;
    s32 var_r0_3;
    u16 temp_r27;
    u32 *var_r3_10;
    u32 *var_r3_12;
    u32 *var_r3_14;
    u32 *var_r3_16;
    u32 *var_r3_2;
    u32 *var_r3_4;
    u32 *var_r3_6;
    u32 *var_r3_8;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 var_r0;
    u32 var_r0_2;
    u32 var_r26;
    u8 var_r3;
    u8 var_r3_11;
    u8 var_r3_13;
    u8 var_r3_15;
    u8 var_r3_3;
    u8 var_r3_5;
    u8 var_r3_7;
    u8 var_r3_9;
    u8 var_r4;
    u8 var_r4_2;
    u8 var_r4_3;
    u8 var_r4_4;
    u8 var_r4_5;
    u8 var_r4_6;
    u8 var_r4_7;
    u8 var_r4_8;
    u8 var_r4_9;

    if (arg4) {
        var_r6 = M2C_FIELD(((u8 *)&lbl_802A3050 + (arg1 * 0x28)), s16 *, 0x22);
    } else {
        var_r6 = (s16) arg1;
    }
    if (arg4 != 0) {

    }
    M2C_STRUCT_COPY((s32) &sp4C + 4, (s32) (&lbl_802133C0 - 4) + 4, 0xF0);
    temp_r31 = (int *) (&(sp50)[var_r6]);
    if ((u8) M2C_FIELD(temp_r31, u8 *, 3) != 0) {

    }
    if (M2C_FIELD(temp_r31, s16 *, 0) != 0) {
        sp48 = NULL;
        sp4C = -1U;
        if (&sp48 != NULL) {
            sp48 = NULL;
            sp4C = -1U;
        }
        temp_r25 = lbl_80386178;
        if (temp_r25 != NULL) {
            temp_r27 = *((u8 *)&lbl_802D3FE0 + (M2C_FIELD(temp_r31, s16 *, 0) * 2));
            /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r25, -1, 0x400);
            temp_r3 = temp_ret;
            *((s32 *) &var_r26) = temp_r3;
            if (var_r26 == 0) {
                var_r26 = 0;
            } else {
                fn_800D664C(temp_r3, lbl_803862B4 + (temp_r27 * 4), (u32) (temp_r25 + 0x58), (u32) (temp_r25 + 0x38), 1U, (*( f32 *)(void *)&(temp_ret)));
                if ((u8) M2C_FIELD(var_r26, u8 *, 0x1D6) == 0) {
                    if (var_r26 != 0) {
                        fn_800D65BC(var_r26);
                    }
                    var_r26 = 0;
                }
            }
            if (var_r26 != 0) {
                if (&sp48 != NULL) {
                    sp48 = (unsigned int *) (var_r26);
                    if (var_r26 != 0) {
                        var_r0 = M2C_FIELD(var_r26, u32 *, 0);
                    } else {
                        var_r0 = -1U;
                    }
                    sp4C = var_r0;
                }
                fn_800D56C4(var_r26);
                if (arg0 != 0) {
                    var_r0_2 = arg0;
                } else {
                    var_r0_2 = (u32) lbl_80386178;
                }
                M2C_FIELD(var_r26, u32 *, 0x1AC) = var_r0_2;
                temp_r3_2 = M2C_FIELD(var_r26, u32 *, 0x1AC);
                if (temp_r3_2 != 0) {
                    var_r0_3 = M2C_FIELD(temp_r3_2, M2C_UNK *, 0);
                } else {
                    var_r0_3 = -1;
                }
                M2C_FIELD(var_r26, s32 *, 0x1B0) = var_r0_3;
                fn_800D637C((void *) var_r26, (void *) arg3);
                fn_800D631C((void *) var_r26, 0, 0);
                fn_800D624C((void *) var_r26, ((s32)0));
                if ((u32) lbl_8038617C != 0U) {
                    M2C_FIELD(var_r26, u8 *, 0x46) = (u8) (M2C_FIELD(var_r26, u8 *, 0x46) | 1);
                }
                if ((u32) lbl_80386180 != 0U) {
                    fn_800D5B34((void *) var_r26, 0);
                }
                fn_800D59A0((void *) var_r26, 1, ((s32)0), ((s32)0));
                M2C_FIELD(var_r26, u16 *, 0x44) = (u16) (M2C_FIELD(var_r26, u16 *, 0x44) | 0x100);
            }
        }
        var_r4 = 0;
        if (sp48) {
            if ((u32) *sp48 == sp4C) {
                var_r4 = 1;
            }
        }
        if (var_r4 != 0) {
            var_r3 = 0;
            sp40 = (u32 *) sp48;
            *((s32 *) &sp44) = sp4C;
            if (sp48 != 0) {
                if ((u32) *sp48 == sp4C) {
                    var_r3 = 1;
                }
            }
            if (var_r3 != 0) {
                var_r4_2 = 0;
                if (sp40 != NULL) {
                    if ((u32) *sp40 == sp44) {
                        var_r4_2 = 1;
                    }
                }
                if (var_r4_2 != 0) {
                    var_r3_2 = sp40;
                } else {
                    var_r3_2 = NULL;
                }
                fn_800D6560(var_r3_2, (void *) arg2);
            }
            var_r3_3 = 0;
            sp38 = (u32 *) sp48;
            sp3C = sp4C;
            if (sp48 != 0) {
                if ((u32) *sp48 == sp4C) {
                    var_r3_3 = 1;
                }
            }
            if (var_r3_3 != 0) {
                var_r4_3 = 0;
                if (sp38 != NULL) {
                    if ((u32) *sp38 == sp3C) {
                        var_r4_3 = 1;
                    }
                }
                if (var_r4_3 != 0) {
                    var_r3_4 = sp38;
                } else {
                    var_r3_4 = NULL;
                }
                fn_800D58B8(var_r3_4, 1, -1);
            }
            var_r3_5 = 0;
            sp30 = (u32 *) sp48;
            sp34 = sp4C;
            if (sp48 != 0) {
                if ((u32) *sp48 == sp4C) {
                    var_r3_5 = 1;
                }
            }
            if (var_r3_5 != 0) {
                var_r4_4 = 0;
                if (sp30 != NULL) {
                    if ((u32) *sp30 == sp34) {
                        var_r4_4 = 1;
                    }
                }
                if (var_r4_4 != 0) {
                    var_r3_6 = sp30;
                } else {
                    var_r3_6 = NULL;
                }
                M2C_FIELD(var_r3_6, f32 *, 0x68) = (f32) (lbl_803893A0 * (f32) M2C_FIELD(temp_r31, u8 *, 2));
            }
            var_r3_7 = 0;
            sp28 = (u32 *) sp48;
            sp2C = sp4C;
            if (sp48 != 0) {
                if ((u32) *sp48 == sp4C) {
                    var_r3_7 = 1;
                }
            }
            if (var_r3_7 != 0) {
                var_r4_5 = 0;
                if (sp28 != NULL) {
                    if ((u32) *sp28 == sp2C) {
                        var_r4_5 = 1;
                    }
                }
                if (var_r4_5 != 0) {
                    var_r3_8 = sp28;
                } else {
                    var_r3_8 = NULL;
                }
                M2C_FIELD(var_r3_8, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_8, u16 *, 0x44) | 0x10);
            }
            var_r3_9 = 0;
            sp20 = (u32 *) sp48;
            sp24 = sp4C;
            if (sp48 != 0) {
                if ((u32) *sp48 == sp4C) {
                    var_r3_9 = 1;
                }
            }
            if (var_r3_9 != 0) {
                var_r4_6 = 0;
                if (sp20 != NULL) {
                    if ((u32) *sp20 == sp24) {
                        var_r4_6 = 1;
                    }
                }
                if (var_r4_6 != 0) {
                    var_r3_10 = sp20;
                } else {
                    var_r3_10 = NULL;
                }
                fn_800D59A0(var_r3_10, 0, (s32) sp48, ((s32)0));
            }
            var_r3_11 = 0;
            sp18 = (u32 *) sp48;
            sp1C = sp4C;
            if (sp48 != 0) {
                if ((u32) *sp48 == sp4C) {
                    var_r3_11 = 1;
                }
            }
            if (var_r3_11 != 0) {
                var_r4_7 = 0;
                if (sp18 != NULL) {
                    if ((u32) *sp18 == sp1C) {
                        var_r4_7 = 1;
                    }
                }
                if (var_r4_7 != 0) {
                    var_r3_12 = sp18;
                } else {
                    var_r3_12 = NULL;
                }
                fn_800D59A0(var_r3_12, 1, (s32) sp48, ((s32)0));
            }
            if (M2C_FIELD(temp_r31, s16 *, 0) != 0x90) {
                return;
            }
            var_r3_13 = 0;
            sp10 = (u32 *) sp48;
            sp14 = sp4C;
            if (sp48 != 0) {
                if ((u32) *sp48 == sp4C) {
                    var_r3_13 = 1;
                }
            }
            if (var_r3_13 != 0) {
                var_r4_8 = 0;
                if (sp10 != NULL) {
                    if ((u32) *sp10 == sp14) {
                        var_r4_8 = 1;
                    }
                }
                if (var_r4_8 != 0) {
                    var_r3_14 = sp10;
                } else {
                    var_r3_14 = NULL;
                }
                fn_800D59A0(var_r3_14, 0, (s32) sp48, ((s32)0));
            }
            var_r3_15 = 0;
            sp8 = (u32 *) sp48;
            spC = sp4C;
            if (sp48 != 0) {
                if ((u32) *sp48 == sp4C) {
                    var_r3_15 = 1;
                }
            }
            if (var_r3_15 != 0) {
                var_r4_9 = 0;
                if (sp8 != NULL) {
                    if ((u32) *sp8 == spC) {
                        var_r4_9 = 1;
                    }
                }
                if (var_r4_9 != 0) {
                    var_r3_16 = sp8;
                } else {
                    var_r3_16 = NULL;
                }
                fn_800D5B6C(var_r3_16, (s32) var_r4_9);
            }
        }
    }
}
