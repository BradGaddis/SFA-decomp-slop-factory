#include "types.h"


void fn_801F05B4(u32 arg0) {
    s32 sp48;
    s32 sp44;
    u8 *sp18;
    u32 sp3C;
    s32 sp38;
    s32 sp34;
    u8 *sp30;
    s32 sp2C;
    u16 *sp28;
    u16 *sp10;
    s32 spC;
    M2C_UNK sp8;
    s32 var_r0;
    s32 var_r0_3;
    s32 var_r29;
    u32 temp_r28;
    u8 *var_r26_2;
    u8 var_r0_2;
    u8 var_r26;
    u8 var_r3;
    void *temp_r4;
    void *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;

    u8 *sp24;
    u8 *sp20;
    u8 *sp1C;
    s32 sp40;
    u8 *sp14;
    fn_801F14E8(M2C_FIELD(arg0, u32 *, 0x290));
    if (sp10 == NULL) {
        fn_801EF760();
    }
    if (((u16) *sp10 >> 4U) & 1) {
        var_r0 = M2C_FIELD(arg0, s32 *, 0x27C);
    } else {
        var_r0 = M2C_FIELD(arg0, s32 *, 0x284);
    }
    M2C_FIELD(arg0, s32 *, 0x288) = var_r0;
    if ((u32) M2C_FIELD(arg0, u32 *, 0x294) == 0) {
        sp28 = sp10;
        sp2C = (int) (sp14);
        sp30 = sp18;
        sp34 = (int) (sp1C);
        sp38 = (int) (sp20);
        sp3C = (unsigned int) (sp24);
        sp40 = M2C_FIELD(arg0, s32 *, 0x284);
        sp44 = M2C_FIELD(arg0, s32 *, 0x288);
        sp48 = M2C_FIELD(arg0, s32 *, 0x27C);
        if (sp18 == NULL) {
            var_r0_2 = 0;
        } else {
            var_r0_2 = *sp18 & 0x7F;
        }
        var_r3 = var_r0_2;
loop_10:
        if ((s32) var_r3 != 0xD) {
            if ((s32) var_r3 < 0xD) {
                if ((s32) var_r3 != 1) {
                    if (((s32) var_r3 < 1) && ((s32) var_r3 < 0)) {
                        goto block_18;
                    }
                    goto block_19;
                }
                goto block_18;
            }
            if (((s32) var_r3 >= 0x11) || ((s32) var_r3 < 0xF)) {
block_18:
                fn_801EF760();
            } else {
block_19:
                var_r3 = fn_801F1328((u32) &sp28);
                goto loop_10;
            }
        }
        temp_r4 = (void *) (sp44 + M2C_FIELD(sp30, s16 *, 2));
        M2C_FIELD(arg0, u32 *, 0x294) = (u32) M2C_FIELD(temp_r4, u32 *, 4);
        M2C_FIELD(arg0, s32 **, 0x298) = (s32 *) M2C_FIELD(temp_r4, s32 **, 0);
        M2C_FIELD(arg0, s32 *, 0x29C) = 0;
        M2C_FIELD(arg0, void **, 0x2A0) = temp_r4;
    } else {
        M2C_FIELD(arg0, void **, 0x2A0) = NULL;
    }
    sp28 = sp10;
    sp2C = (int) (sp14);
    sp30 = sp18;
    sp34 = (int) (sp1C);
    sp38 = (int) (sp20);
    sp3C = (unsigned int) (sp24);
    sp40 = M2C_FIELD(arg0, s32 *, 0x284);
    sp44 = M2C_FIELD(arg0, s32 *, 0x288);
    sp48 = M2C_FIELD(arg0, s32 *, 0x27C);
    if (sp18 == NULL) {
        var_r26 = 0;
    } else {
        var_r26 = *sp18 & 0x7F;
    }
loop_26:
    switch (var_r26) {
    case 16:
        if (fn_801EF50C(M2C_FIELD(arg0, u32 *, 0x294), M2C_FIELD(sp30, u32 *, 4), (u32) &spC, ((s32)0)) == 0) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 13:
block_41:
            /* add `extern f32 fn_801F1328(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_r26 = fn_801F1328((u32) &sp28);
            goto loop_26;
        }
        break;
    case 12:
        if (fn_801EF50C(M2C_FIELD(arg0, u32 *, 0x294), M2C_FIELD(sp30, u32 *, 4), (u32) &spC, ((s32)0)) == 0) {
            goto block_41;
        }
        break;
    case 15:
        var_r29 = 0;
        temp_r28 = M2C_FIELD(arg0, u32 *, 0x294);
        var_r26_2 = sp30;
loop_36:
        if (var_r29 >= (s32) (u16) M2C_FIELD(sp30, s16 *, 2)) {
            var_r0_3 = 0;
        } else if (fn_801EF50C(temp_r28, M2C_FIELD(var_r26_2, u32 *, 0xC), (u32) &sp8, ((s32)0)) != 0) {
            var_r0_3 = 1;
        } else {
            var_r26_2 += 4;
            var_r29 += 1;
            goto loop_36;
        }
        if (var_r0_3 == 0) {
            fn_801F0BD4(arg0, (u32) &sp10, (u32) sp30);
            temp_r4_2 = (void *) (M2C_FIELD(arg0, s32 *, 0x288) + M2C_FIELD(sp30, s32 *, 8));
            M2C_FIELD(temp_r4_2, s32 **, 0) = (s32 *) M2C_FIELD(arg0, s32 **, 0x298);
            M2C_FIELD(temp_r4_2, u32 *, 4) = (u32) M2C_FIELD(arg0, u32 *, 0x294);
            M2C_FIELD(temp_r4_2, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 0x29C);
            M2C_FIELD(temp_r4_2, u8 **, 0x14) = sp30;
            fn_801F0328(arg0, sp24, sp14 + M2C_FIELD(sp30, u32 *, 4));
        }
        goto block_41;
    default:
        fn_801EF760();
        break;
    }
    if (var_r26 == 0x10) {
        fn_801F0BD4(arg0, (u32) &sp10, (u32) sp30);
        temp_r4_3 = (unsigned char *) (M2C_FIELD(arg0, s32 *, 0x288) + M2C_FIELD(sp30, s32 *, 0xC));
        M2C_FIELD(temp_r4_3, s32 **, 0) = (s32 *) M2C_FIELD(arg0, s32 **, 0x298);
        M2C_FIELD(temp_r4_3, u32 *, 4) = (u32) M2C_FIELD(arg0, u32 *, 0x294);
        M2C_FIELD(temp_r4_3, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 0x29C);
        if ((s32) *M2C_FIELD(arg0, u8 ***, 0x294) == 0x2A) {
            M2C_FIELD(temp_r4_3, void **, 0xC) = (void *) (temp_r4_3 + 0x10);
            M2C_FIELD(temp_r4_3, s32 *, 0x10) = (s32) (*M2C_FIELD(arg0, s32 **, 0x298) + spC);
        } else {
            M2C_FIELD(temp_r4_3, void **, 0xC) = (void *) (M2C_FIELD(arg0, s32 **, 0x298) + spC);
        }
        fn_801F0328(arg0, sp24, sp14 + M2C_FIELD(sp30, s32 *, 8));
        return;
    }
    fn_801F0BD4(arg0, (u32) &sp10, (u32) sp30);
    temp_r4_4 = (unsigned char *) (M2C_FIELD(arg0, s32 *, 0x288) + M2C_FIELD(sp30, s16 *, 0xA));
    M2C_FIELD(temp_r4_4, s32 **, 0) = (s32 *) M2C_FIELD(arg0, s32 **, 0x298);
    M2C_FIELD(temp_r4_4, u32 *, 4) = (u32) M2C_FIELD(arg0, u32 *, 0x294);
    M2C_FIELD(temp_r4_4, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 0x29C);
    if ((s32) *M2C_FIELD(arg0, u8 ***, 0x294) == 0x2A) {
        M2C_FIELD(temp_r4_4, void **, 0xC) = (void *) (temp_r4_4 + 0x10);
        M2C_FIELD(temp_r4_4, s32 *, 0x10) = (s32) (*M2C_FIELD(arg0, s32 **, 0x298) + spC);
    } else {
        M2C_FIELD(temp_r4_4, void **, 0xC) = (void *) (M2C_FIELD(arg0, s32 **, 0x298) + spC);
    }
    fn_801F0328(arg0, sp24, sp14 + (u16) M2C_FIELD(sp30, s32 *, 8));
}
