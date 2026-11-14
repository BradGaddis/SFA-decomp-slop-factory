#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s32 fn_801DE2E4();                        /* extern */
extern s32 fn_801DE380();                        /* extern */
extern s32 fn_801DE41C();                        /* extern */
extern s32 fn_801DE4B8();                   /* extern */
extern s32 fn_801DE568();                        /* extern */
extern s32 fn_801DE5F4();                        /* extern */
extern s32 fn_801DE680();                        /* extern */
extern s32 fn_801DE70C();                        /* extern */
extern s32 fn_801DE798();                        /* extern */
extern s32 fn_801DE834();                        /* extern */
extern s32 fn_801DE960();                        /* extern */

void fn_801CE018(u32 arg0, u32 arg1) {
    s32 sp8C;
    s32 sp88;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r29_3;
    s32 temp_r5;
    s32 var_r0;
    s32 var_r0_10;
    s32 var_r0_11;
    s32 var_r0_12;
    s32 var_r0_13;
    s32 var_r0_14;
    s32 var_r0_15;
    s32 var_r0_16;
    s32 var_r0_17;
    s32 var_r0_18;
    s32 var_r0_19;
    s32 var_r0_20;
    s32 var_r0_21;
    s32 var_r0_22;
    s32 var_r0_23;
    s32 var_r0_24;
    s32 var_r0_25;
    s32 var_r0_26;
    s32 var_r0_27;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r0_5;
    s32 var_r0_6;
    s32 var_r0_7;
    s32 var_r0_8;
    s32 var_r0_9;
    u8 var_r29;
    u8 var_r29_2;

    if (fn_801DF00C(arg0, (u32) &sp8C) == 0) {
        sp8C = 0;
    }
    if (sp8C != 0) {
        if (fn_801DE9FC(arg0, (u32) &sp84, (u32) &sp80) == 0) {
            sp84 = 0;
            sp80 = 0;
        }
        M2C_FIELD(arg1, s32 *, 4) = sp84;
        M2C_FIELD(arg1, s32 *, 8) = sp80;
        temp_r5 = M2C_FIELD(arg1, s32 *, 8);
        temp_r29 = temp_r5 + (M2C_FIELD(arg1, s32 *, 4) * 0x64);
        if (fn_801DE4B8(arg0, &sp88, temp_r5) == 0) {
            sp88 = 0;
        }
        if (temp_r29 < 0x6E) {
            sp88 = -sp88;
        }
        M2C_FIELD(arg1, s32 *, 0xC) = sp88;
        if (fn_801DE960(arg0, &sp68) == 0) {
            var_r0 = -1;
        } else {
            var_r0 = sp68;
        }
        M2C_FIELD(arg1, s32 *, 0x10) = var_r0;
        if (fn_801DE8D0((void *) arg0, &sp64) == 0) {
            var_r0_2 = -1;
        } else {
            var_r0_2 = sp64;
        }
        M2C_FIELD(arg1, s32 *, 0x14) = var_r0_2;
        if (fn_801DE834(arg0, &sp60) == 0) {
            var_r0_3 = -1;
        } else {
            var_r0_3 = sp60;
        }
        M2C_FIELD(arg1, s32 *, 0x18) = var_r0_3;
        if ((s32) M2C_FIELD(arg1, s32 *, 0x18) == -1) {
            M2C_FIELD(arg1, s32 *, 0x18) = 2;
        }
        if (fn_801DE798(arg0, &sp5C) == 0) {
            var_r0_4 = -1;
        } else {
            var_r0_4 = sp5C;
        }
        M2C_FIELD(arg1, s32 *, 0x1C) = var_r0_4;
        if (fn_801DE70C(arg0, &sp58) == 0) {
            var_r0_5 = -1;
        } else {
            var_r0_5 = sp58;
        }
        M2C_FIELD(arg1, s32 *, 0x20) = var_r0_5;
        if (fn_801DE680(arg0, &sp54) == 0) {
            var_r0_6 = -1;
        } else {
            var_r0_6 = sp54;
        }
        M2C_FIELD(arg1, s32 *, 0x24) = var_r0_6;
        if (fn_801DE5F4(arg0, &sp50) == 0) {
            var_r0_7 = -1;
        } else {
            var_r0_7 = sp50;
        }
        M2C_FIELD(arg1, s32 *, 0x28) = var_r0_7;
        if (fn_801DE568(arg0, &sp4C) == 0) {
            var_r0_8 = -1;
        } else {
            var_r0_8 = sp4C;
        }
        M2C_FIELD(arg1, s32 *, 0x2C) = var_r0_8;
        if (fn_801DE41C(arg0, &sp48) == 0) {
            var_r0_9 = -1;
        } else {
            var_r0_9 = sp48;
        }
        M2C_FIELD(arg1, s32 *, 0x30) = var_r0_9;
        if (fn_801DE380(arg0, &sp44) == 0) {
            var_r0_10 = -1;
        } else {
            var_r0_10 = sp44;
        }
        M2C_FIELD(arg1, s32 *, 0x34) = var_r0_10;
        if (fn_801DE2E4(arg0, &sp40) == 0) {
            var_r0_11 = -1;
        } else {
            var_r0_11 = sp40;
        }
        M2C_FIELD(arg1, s32 *, 0x38) = var_r0_11;
        if ((fn_801DEF1C(arg0, 0xBDU, (u32) &sp7C, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */)) != 0) && (sp7C != 0)) {
            var_r0_12 = 0xBD;
        } else {
            var_r0_12 = 0;
        }
        M2C_FIELD(arg1, s32 *, 0x3C) = var_r0_12;
        if ((fn_801DEF1C(arg0, 0xBFU, (u32) &sp78, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */)) != 0) && (sp78 != 0)) {
            var_r0_13 = 0xBF;
        } else {
            var_r0_13 = 0;
        }
        M2C_FIELD(arg1, s32 *, 0x40) = var_r0_13;
        var_r29 = 0xC0;
loop_53:
        if ((fn_801DEF1C(arg0, (u32) var_r29, (u32) &sp74, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */)) != 0) && (sp74 != 0)) {

        } else {
            var_r29 += 1;
            if ((s32) var_r29 > 0xDF) {
                var_r29 = 0;
            } else {
                goto loop_53;
            }
        }
        M2C_FIELD(arg1, s32 *, 0x44) = (s32) var_r29;
        var_r29_2 = 0xE0;
loop_59:
        if ((fn_801DEF1C(arg0, (u32) var_r29_2, (u32) &sp70, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */)) != 0) && (sp70 != 0)) {

        } else {
            var_r29_2 += 1;
            if ((s32) var_r29_2 > 0xEF) {
                var_r29_2 = 0;
            } else {
                goto loop_59;
            }
        }
        M2C_FIELD(arg1, s32 *, 0x48) = (s32) var_r29_2;
        temp_r29_2 = M2C_FIELD(arg1, s32 *, 0x44);
        if (temp_r29_2 != 0) {
            if (fn_801DE194((s32) arg0, (s32) (temp_r29_2 & 0xFF), (s32) &sp3C, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */)) == 0) {
                var_r0_14 = -1;
            } else {
                var_r0_14 = sp3C;
            }
            M2C_FIELD(arg1, s32 *, 0x4C) = var_r0_14;
            if (fn_801DE034((s32) arg0, (s32) (u8) temp_r29_2, (s32) &sp38, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */)) == 0) {
                var_r0_15 = -1;
            } else {
                var_r0_15 = sp38;
            }
            M2C_FIELD(arg1, s32 *, 0x50) = var_r0_15;
            if (fn_801DDEE8(arg0, (u32) (temp_r29_2 & 0xFF), (u32) &sp34, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */)) == 0) {
                var_r0_16 = -1;
            } else {
                var_r0_16 = sp34;
            }
            M2C_FIELD(arg1, s32 *, 0x54) = var_r0_16;
            if (fn_801DDD8C(arg0, (u32) (u8) temp_r29_2, (u32) &sp30, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */)) == 0) {
                var_r0_17 = -1;
            } else {
                var_r0_17 = sp30;
            }
            M2C_FIELD(arg1, s32 *, 0x58) = var_r0_17;
        }
        temp_r29_3 = M2C_FIELD(arg1, s32 *, 0x48);
        if (fn_801DDC3C(arg0, (u32) (u8) temp_r29_3, (u32) &sp2C, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */)) == 0) {
            var_r0_18 = -1;
        } else {
            var_r0_18 = sp2C;
        }
        M2C_FIELD(arg1, s32 *, 0x5C) = var_r0_18;
        if (fn_801DDAC8(arg0, (u32) (u8) temp_r29_3, (u32) &sp28, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */)) == 0) {
            var_r0_19 = -1;
        } else {
            var_r0_19 = sp28;
        }
        M2C_FIELD(arg1, s32 *, 0x60) = var_r0_19;
        if (fn_801DD934(arg0, (u32) (u8) temp_r29_3, arg1 + 0x64, arg1 + 0x68, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */)) == 0) {
            M2C_FIELD(arg1, s32 *, 0x64) = -1;
            M2C_FIELD(arg1, s32 *, 0x68) = -1;
        }
        if (fn_801DD778(arg0, (u32) (u8) temp_r29_3, (u32) &sp24, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */)) == 0) {
            var_r0_20 = -1;
        } else {
            var_r0_20 = sp24;
        }
        M2C_FIELD(arg1, s32 *, 0x6C) = var_r0_20;
        if (fn_801DEBD0(arg0, (u32) (temp_r29_3 & 0xFF)) == 0) {
            sp6C = 0;
        }
        M2C_FIELD(arg1, s32 *, 0x70) = (s32) (sp6C != 0);
        if (sp6C != 0) {
            if (fn_801DD5F0((void *) arg0, (s32) (u8) temp_r29_3, &sp20) == 0) {
                var_r0_21 = -1;
            } else {
                var_r0_21 = sp20;
            }
            M2C_FIELD(arg1, s32 *, 0x74) = var_r0_21;
            if (fn_801DD468(arg0, (u32) (u8) temp_r29_3, (u32) &sp1C, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */)) == 0) {
                var_r0_22 = -1;
            } else {
                var_r0_22 = sp1C;
            }
            M2C_FIELD(arg1, s32 *, 0x78) = var_r0_22;
            if (fn_801DD2E0((s32) arg0, (s32) (u8) temp_r29_3, (s32) &sp18, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */)) == 0) {
                var_r0_23 = -1;
            } else {
                var_r0_23 = sp18;
            }
            M2C_FIELD(arg1, s32 *, 0x7C) = var_r0_23;
            if (fn_801DD158(arg0, (u32) (u8) temp_r29_3, (u32) &sp14, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */)) == 0) {
                var_r0_24 = -1;
            } else {
                var_r0_24 = sp14;
            }
            M2C_FIELD(arg1, s32 *, 0x80) = var_r0_24;
            if (fn_801DCFD4(arg0, (u32) (u8) temp_r29_3, (u32) &sp10, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */)) == 0) {
                var_r0_25 = -1;
            } else {
                var_r0_25 = sp10;
            }
            M2C_FIELD(arg1, s32 *, 0x84) = var_r0_25;
            if (fn_801DCE38((void *) arg0, (s32) (u8) temp_r29_3, &spC) == 0) {
                var_r0_26 = -1;
            } else {
                var_r0_26 = spC;
            }
            M2C_FIELD(arg1, s32 *, 0x88) = var_r0_26;
            if (fn_801DCC9C(arg0, (u32) (u8) temp_r29_3, (u32) &sp8, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */)) == 0) {
                var_r0_27 = -1;
            } else {
                var_r0_27 = sp8;
            }
            M2C_FIELD(arg1, s32 *, 0x8C) = var_r0_27;
        }
        M2C_FIELD(arg1, s32 *, 0) = 1;
    }
}
