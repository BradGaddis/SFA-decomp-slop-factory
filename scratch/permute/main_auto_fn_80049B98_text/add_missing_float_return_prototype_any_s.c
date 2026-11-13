#include "types.h"

__declspec(section ".data") extern s16 lbl_80227558;
__declspec(section ".data") extern s16 lbl_80227618;
extern const f32 lbl_8038775C;
extern const f32 lbl_80387780;
extern const f32 lbl_803877A0;
extern f32 lbl_803877AC;
extern f32 lbl_803877B0;
extern const f32 lbl_803877B4;
extern const f32 lbl_803877B8;
extern const f32 lbl_803877BC;
extern const f32 lbl_803877C0;
extern f32 lbl_803877C4;
extern f32 lbl_803877C8;
extern f32 lbl_803877CC;
extern const f32 lbl_803877D4;
extern const f32 lbl_803877D8;
extern const f32 lbl_803877DC;

    extern M2C_UNK jumptable_80227928;
    extern M2C_UNK jumptable_80227958;
void fn_80049B98(u32 arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
    f32 temp_f1_13;
    f32 temp_f1_14;
    f32 temp_f1_15;
    f32 temp_f1_16;
    f32 temp_f1_17;
    f32 temp_f1_18;
    f32 temp_f1_19;
    f32 temp_f1_20;
    f32 temp_f1_21;
    f32 temp_f1_22;
    f32 temp_f1_23;
    f32 temp_f1_24;
    f32 temp_f1_2;
    u32 temp_ret_16;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_ret_21;
    f32 temp_ret_22;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    s16 *var_r27;
    s16 *var_r27_2;
    s16 temp_r3;
    s16 temp_r3_2;
    s32 var_r28;
    s32 var_r28_2;
    u32 temp_r27;
    u32 temp_r28;
    u32 temp_r31;
    u32 temp_r5;
    u32 temp_ret;
    u32 temp_ret_10;
    u32 temp_ret_11;
    u32 temp_ret_12;
    u32 temp_ret_13;
    u32 temp_ret_14;
    u32 temp_ret_15;
    f32 temp_f1_3;
    u32 temp_ret_17;
    u32 temp_ret_18;
    u32 temp_ret_19;
    u32 temp_ret_20;
    u32 temp_ret_23;
    u32 temp_ret_24;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 temp_ret_8;
    u32 temp_ret_9;
    u32 var_r30;
    u32 var_r30_2;
    u32 var_r31;
    u32 var_r31_2;
    u32 var_r3;
    u32 var_r4;
    u8 temp_r0;
    void *temp_r26_2;
    void *temp_r26;
    void *temp_r30;

    temp_r30 = (void *) (arg0 + 0x40);
    if (((u8) M2C_FIELD(arg0, u8 *, 0xB0) >> 7U) & 1) {
        fn_8015D214(M2C_FIELD(arg0, s32 *, 0x10) + 0x40);
    } else {
        fn_8015D1C4();
    }
    fn_8015D840(((s32)0), ((s32)0), ((s32)0));
    temp_r28 = M2C_FIELD(temp_r30, s32 *, 0x50) + (s32) (lbl_803877AC * (M2C_FIELD(arg0, f32 *, 0x200) * (lbl_803877B0 * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x1E4)))));
    temp_r31 = M2C_FIELD(temp_r30, s32 *, 0x54) + (s32) (lbl_803877AC * (M2C_FIELD(arg0, f32 *, 0x200) * (lbl_803877B0 * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x1E6)))));
  temp_f2 = lbl_803877B4 * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x1E8));
   temp_r0 = M2C_FIELD(temp_r30, u8 *, 0x6C);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x200) * temp_f2;
    var_r3 = M2C_FIELD(arg0, u32 *, 0x1FC);
    temp_r5 = M2C_FIELD(temp_r30, u32 *, 0x58);
    var_r4 = (s32) (lbl_803877AC * temp_f1) + M2C_FIELD(arg0, s16 *, 0x1F0);
    temp_r27 = temp_r5 + (var_r3 + var_r4);
    switch ((s32) temp_r0) {                        /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        temp_ret = fn_8015D2A4(temp_r28, var_r4, temp_r5, temp_f1, temp_f2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_ret_2 = fn_8015D484(temp_r31, (u32) (u64) temp_ret, ((s32)0), (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_ret_3 = fn_8015D660(temp_r27, (u32) (u64) temp_ret_2, ((s32)0), (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        var_r3 = temp_ret_3;
        var_r4 = (u32) (u64) temp_ret_3;
        break;
    case 1:                                         /* switch 1 */
        temp_ret_4 = fn_8015D2A4(temp_r28, var_r4, temp_r5, temp_f1, temp_f2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_ret_5 = fn_8015D660(temp_r27, (u32) (u64) temp_ret_4, ((s32)0), (*( f32 *)(void *)&(temp_ret_4)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_ret_6 = fn_8015D484(temp_r31, (u32) (u64) temp_ret_5, ((s32)0), (*( f32 *)(void *)&(temp_ret_5)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        var_r3 = temp_ret_6;
        var_r4 = (u32) (u64) temp_ret_6;
        break;
    case 2:                                         /* switch 1 */
        temp_ret_7 = fn_8015D484(temp_r31, var_r4, temp_r5, temp_f1, temp_f2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_ret_8 = fn_8015D2A4(temp_r28, (u32) (u64) temp_ret_7, ((s32)0), (*( f32 *)(void *)&(temp_ret_7)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_ret_9 = fn_8015D660(temp_r27, (u32) (u64) temp_ret_8, ((s32)0), (*( f32 *)(void *)&(temp_ret_8)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        var_r3 = temp_ret_9;
        var_r4 = (u32) (u64) temp_ret_9;
        break;
    case 3:                                         /* switch 1 */
        temp_ret_10 = fn_8015D484(temp_r31, var_r4, temp_r5, temp_f1, temp_f2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_ret_11 = fn_8015D660(temp_r27, (u32) (u64) temp_ret_10, ((s32)0), (*( f32 *)(void *)&(temp_ret_10)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_ret_12 = fn_8015D2A4(temp_r28, (u32) (u64) temp_ret_11, ((s32)0), (*( f32 *)(void *)&(temp_ret_11)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        var_r3 = temp_ret_12;
        var_r4 = (u32) (u64) temp_ret_12;
        break;
    case 4:                                         /* switch 1 */
        temp_ret_13 = fn_8015D660(temp_r27, var_r4, temp_r5, temp_f1, temp_f2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_ret_14 = fn_8015D2A4(temp_r28, (u32) (u64) temp_ret_13, ((s32)0), (*( f32 *)(void *)&(temp_ret_13)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_ret_15 = fn_8015D484(temp_r31, (u32) (u64) temp_ret_14, ((s32)0), (*( f32 *)(void *)&(temp_ret_14)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        var_r3 = temp_ret_15;
        var_r4 = (u32) (u64) temp_ret_15;
        break;
    case 5:                                         /* switch 1 */
        temp_ret_16 = fn_8015D660(temp_r27, var_r4, temp_r5, temp_f1, temp_f2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_ret_17 = fn_8015D484(temp_r31, (u32) (u64) temp_ret_16, ((s32)0), (*( f32 *)(void *)&(temp_ret_16)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_ret_18 = fn_8015D2A4(temp_r28, (u32) (u64) temp_ret_17, ((s32)0), (*( f32 *)(void *)&(temp_ret_17)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        var_r3 = temp_ret_18;
        var_r4 = (u32) (u64) temp_ret_18;
        break;
    }
    fn_8015D8DC((s32) var_r3, (s32) var_r4, ((s32)0));
    fn_8015D25C(temp_r30);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x154) == 2) {
        *((s32 *) &var_r31) = arg0;
  var_r30 = 0U;
         var_r27 = &lbl_80227618;
        var_r28 = 0;
        do {
            temp_r3 = *var_r27;
            if (temp_r3 < 0) {
                fn_8015D214(arg0 + 0x40);
            } else {
                fn_8015D214(M2C_FIELD(arg0 + ((temp_r3 * 4) + 0x168), M2C_UNK *, 0));
            }
            temp_r26 = M2C_FIELD(var_r31, void **, 0x168);
            fn_8015D840(((s32)0), ((s32)0), ((s32)0));
            if (var_r30 <= 0xAU) {
                switch (*((u8 *)&jumptable_80227958 + var_r28)) { /* switch 2; unable to parse jump table */
                case 0:                             /* switch 2 */
                    temp_f1_2 = lbl_803877AC * (lbl_803877B8 * M2C_FIELD(arg0, f32 *, 0x15C));
                    fn_8015D2A4((u32) (s32) (temp_f1_2 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_2, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    break;
                case 1:                             /* switch 2 */
                    temp_f1_3 = lbl_803877AC * (lbl_803877C0 * M2C_FIELD(arg0, f32 *, 0x15C));
                    temp_ret_19 = fn_8015D2A4((u32) (s32) (temp_f1_3 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_3, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_8015D660(0x1AAAU, (u32) (u64) temp_ret_19, ((s32)0), (*( f32 *)(void *)&(temp_ret_19)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    break;
                case 2:                             /* switch 2 */
                    temp_f1_4 = lbl_803877AC * (lbl_803877C0 * M2C_FIELD(arg0, f32 *, 0x15C));
                    temp_ret_20 = fn_8015D2A4((u32) (s32) (temp_f1_4 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_4, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_8015D660(-0x1AAAU, (u32) (u64) temp_ret_20, ((s32)0), (*( f32 *)(void *)&(temp_ret_20)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    break;
                case 3:                             /* switch 2 */
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x101) == 2) {
                        fn_8015D660(0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    } else {
                        fn_8015D660(0xE38U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    }
                    break;
                case 4:                             /* switch 2 */
                    temp_f3 = M2C_FIELD(arg0, f32 *, 0x15C);
                    ((s32)0);
                    if (temp_f3 == lbl_8038775C) {
                        temp_f1_5 = lbl_803877AC * ((lbl_80387780 * temp_f3) - lbl_803877C4);
                        fn_8015D660((u32) (s32) (temp_f1_5 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_5, lbl_803877AC, temp_f3, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    } else {
                        temp_f1_6 = lbl_803877AC * ((lbl_803877C8 * temp_f3) - lbl_803877C4);
                        fn_8015D660((u32) (s32) (temp_f1_6 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_6, lbl_803877AC, temp_f3, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    }
                    break;
                case 5:                             /* switch 2 */
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x101) == 2) {
                        fn_8015D660(0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    } else {
                        fn_8015D660(-0xE38U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    }
                    break;
                case 6:                             /* switch 2 */
                    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x15C);
                    ((s32)0);
                    if (temp_f3_2 == lbl_8038775C) {
                        temp_f1_7 = lbl_803877AC * ((lbl_803877CC * temp_f3_2) + lbl_803877C4);
                        fn_8015D660((u32) (s32) (temp_f1_7 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_7, lbl_803877AC, temp_f3_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    } else {
                        temp_f1_8 = lbl_803877AC * ((lbl_803877A0 * temp_f3_2) + lbl_803877C4);
                        fn_8015D660((u32) (s32) (temp_f1_8 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_8, lbl_803877AC, temp_f3_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    }
                    break;
                case 7:                             /* switch 2 */
                    temp_f1_9 = lbl_803877AC * (lbl_803877C8 * M2C_FIELD(arg0, f32 *, 0x15C));
                    fn_8015D484((u32) (s32) (temp_f1_9 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_9, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    break;
                case 8:                             /* switch 2 */
                    temp_ret_21 = fn_8003C180(0, ((s32)0), ((s32)0), ((s32)0));
                    temp_f1_10 = lbl_803877AC * temp_ret_21;
                    fn_8015D484((u32) (s32) (temp_f1_10 / lbl_803877BC), (u32) (*( u64 *)(void *)&(temp_ret_21)), ((s32)0), temp_f1_10, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    break;
                case 9:                             /* switch 2 */
                    temp_f1_11 = lbl_803877AC * (lbl_803877A0 * M2C_FIELD(arg0, f32 *, 0x15C));
                    fn_8015D484((u32) (s32) (temp_f1_11 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_11, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    break;
                case 10:                            /* switch 2 */
                    temp_ret_22 = fn_8003C180(0, ((s32)0), ((s32)0), ((s32)0));
                    temp_f1_12 = lbl_803877AC * temp_ret_22;
                    fn_8015D484((u32) (s32) (temp_f1_12 / lbl_803877BC), (u32) (*( u64 *)(void *)&(temp_ret_22)), ((s32)0), temp_f1_12, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    break;
                }
            }
            fn_8015D25C(temp_r26);
            var_r30 += 1;
            var_r31 += 4;
            var_r28 += 4;
            var_r27 += 0x10;
        } while ((s32) var_r30 < 0xC);
        return;
    }
    var_r31_2 = arg0;
    var_r27_2 = &lbl_80227558;
    var_r30_2 = 0U;
    var_r28_2 = 0;
    do {
        temp_r3_2 = *var_r27_2;
        if (temp_r3_2 < 0) {
            fn_8015D214(arg0 + 0x40);
        } else {
            fn_8015D214(M2C_FIELD(arg0 + ((temp_r3_2 * 4) + 0x168), M2C_UNK *, 0));
        }
        temp_r26_2 = M2C_FIELD(var_r31_2, void **, 0x168);
        fn_8015D840(((s32)0), ((s32)0), ((s32)0));
        if (var_r30_2 <= 0xBU) {
            switch (*((u8 *)&jumptable_80227928 + var_r28_2)) { /* switch 3; unable to parse jump table */
            case 0:                                 /* switch 3 */
                temp_f1_13 = lbl_803877AC * (lbl_803877C8 * M2C_FIELD(arg0, f32 *, 0x15C));
                fn_8015D2A4((u32) (s32) (temp_f1_13 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_13, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                break;
            case 1:                                 /* switch 3 */
                temp_f1_14 = lbl_803877AC * (lbl_803877A0 * M2C_FIELD(arg0, f32 *, 0x15C));
                /* add `extern f32 fn_8015D2A4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_ret_23 = fn_8015D2A4((u32) (s32) (temp_f1_14 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_14, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015D660(0xE38U, (u32) (u64) temp_ret_23, ((s32)0), (*( f32 *)(void *)&(temp_ret_23)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                break;
            case 2:                                 /* switch 3 */
                temp_f1_15 = lbl_803877AC * (lbl_803877C8 * M2C_FIELD(arg0, f32 *, 0x15C));
                fn_8015D2A4((u32) (s32) (temp_f1_15 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_15, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                break;
            case 3:                                 /* switch 3 */
                temp_f1_16 = lbl_803877AC * (lbl_803877A0 * M2C_FIELD(arg0, f32 *, 0x15C));
                temp_ret_24 = fn_8015D2A4((u32) (s32) (temp_f1_16 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_16, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015D660(-0xE38U, (u32) (u64) temp_ret_24, ((s32)0), (*( f32 *)(void *)&(temp_ret_24)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                break;
            case 4:                                 /* switch 3 */
                if ((u8) M2C_FIELD(arg0, u8 *, 0x101) != 2) {
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x154) == 1) {
                        fn_8015D660(0x71CU, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    } else {
                        fn_8015D660(-0x71CU, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    }
                }
                break;
            case 5:                                 /* switch 3 */
                if ((u8) M2C_FIELD(arg0, u8 *, 0x101) != 2) {
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x154) == 1) {
                        fn_8015D660(-0x71CU, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    } else {
                        fn_8015D660(0x71CU, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    }
                }
                break;
            case 6:                                 /* switch 3 */
                if ((u8) M2C_FIELD(arg0, u8 *, 0x154) == 1) {
                    temp_f1_17 = lbl_803877AC * ((lbl_803877A0 * M2C_FIELD(arg0, f32 *, 0x15C)) - lbl_803877D4);
                    fn_8015D484((u32) (s32) (temp_f1_17 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_17, lbl_803877A0, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                } else {
                    temp_f1_18 = lbl_803877AC * ((lbl_803877A0 * M2C_FIELD(arg0, f32 *, 0x15C)) - lbl_803877D8);
                    fn_8015D484((u32) (s32) (temp_f1_18 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_18, lbl_803877A0, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                }
                break;
            case 7:                                 /* switch 3 */
                if ((u8) M2C_FIELD(arg0, u8 *, 0x154) == 1) {
                    temp_f2_2 = -M2C_FIELD(arg0, f32 *, 0x15C);
                    temp_f1_19 = lbl_803877AC * ((lbl_803877A0 * temp_f2_2) + lbl_803877D4);
                    fn_8015D484((u32) (s32) (temp_f1_19 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_19, temp_f2_2, lbl_803877A0, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                } else {
                    temp_f2_3 = -M2C_FIELD(arg0, f32 *, 0x15C);
                    temp_f1_20 = lbl_803877AC * ((lbl_803877A0 * temp_f2_3) + lbl_803877D8);
                    fn_8015D484((u32) (s32) (temp_f1_20 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_20, temp_f2_3, lbl_803877A0, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                }
                break;
            case 8:                                 /* switch 3 */
                temp_f0 = M2C_FIELD(arg0, f32 *, 0x15C);
                var_f1 = lbl_8038775C;
                if (temp_f0 > var_f1) {

                } else {
                    var_f1 = temp_f0;
                }
                temp_f1_21 = lbl_803877AC * (lbl_803877DC * var_f1);
                fn_8015D660((u32) (s32) (temp_f1_21 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_21, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                break;
            case 9:                                 /* switch 3 */
                temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x15C);
                var_f1_2 = lbl_8038775C;
                if (temp_f0_2 > var_f1_2) {

                } else {
                    var_f1_2 = temp_f0_2;
                }
                temp_f1_22 = lbl_803877AC * (lbl_803877D8 * var_f1_2);
                fn_8015D660((u32) (s32) (temp_f1_22 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_22, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                break;
            case 10:                                /* switch 3 */
                temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x15C);
                var_f1_3 = lbl_8038775C;
                if (temp_f0_3 > var_f1_3) {

                } else {
                    var_f1_3 = temp_f0_3;
                }
                temp_f1_23 = lbl_803877AC * (lbl_803877D8 * var_f1_3);
                fn_8015D660((u32) (s32) (temp_f1_23 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_23, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                break;
            case 11:                                /* switch 3 */
                temp_f0_4 = M2C_FIELD(arg0, f32 *, 0x15C);
                var_f1_4 = lbl_8038775C;
                if (temp_f0_4 > var_f1_4) {

                } else {
                    var_f1_4 = temp_f0_4;
                }
                temp_f1_24 = lbl_803877AC * (lbl_803877DC * var_f1_4);
                fn_8015D660((u32) (s32) (temp_f1_24 / lbl_803877BC), ((s32)0), ((s32)0), temp_f1_24, lbl_803877AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                break;
            }
        }
        fn_8015D25C(temp_r26_2);
        var_r30_2 += 1;
        var_r31_2 += 4;
        var_r28_2 += 4;
        var_r27_2 += 0x10;
    } while ((s32) var_r30_2 < 0xC);
}
