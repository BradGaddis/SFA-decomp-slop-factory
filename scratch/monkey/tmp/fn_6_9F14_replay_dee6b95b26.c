#include "types.h"

typedef struct S_fn_6_9F14_0 {
    u8 pad_000[0x7];
    u8 f_007;
    u8 pad_008[0xB2];
    u8 f_0BA;
    u8 pad_0BB[0x49];
    s32 f_104;
    s32 f_108;
    s32 f_10C;
    s32 f_110;
    s32 f_114;
    s32 f_118;
    s32 f_11C;
    s32 f_120;
    f32 f_124;
} S_fn_6_9F14_0;
extern f32 fn_800A0DB8();
extern s32 fn_6_A540();
extern s32 fn_6_AD04();
extern s32 fn_801F6038();
extern const f32 lbl_6_rodata_514;
extern const f32 lbl_6_rodata_734;
extern const f32 lbl_6_rodata_738;
extern const f64 lbl_6_rodata_570;
extern u8 lbl_6_rodata_510[];
extern u8 lbl_802995E0[];
extern u8 lbl_8029E460[];

s32 fn_6_9F14(S_fn_6_9F14_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    f32 temp_f31;
    f32 temp_f31_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_8;
    s32 temp_r29;
    s32 temp_r30;
    s32 temp_r3;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r4_2;
    s32 temp_ret;
    s32 var_r0;
    s32 var_r0_10;
    s32 var_r0_11;
    s32 var_r0_12;
    s32 var_r0_13;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r0_5;
    s32 var_r0_6;
    s32 var_r0_7;
    s32 var_r0_8;
    s32 var_r0_9;
    s32 var_r28;
    s32 var_r29;
    s32 var_r29_2;
    s32 var_r29_3;
    s32 var_r30;
    s32 var_r31;
    s32 var_r4;
    s8 var_r26;
    s8 var_r26_2;
    s8 var_r26_3;
    s8 var_r26_4;
    u32 temp_r0_10;
    u32 temp_r0_11;
    u32 temp_r0_12;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_9;
    u32 temp_r3_10;
    u32 temp_r3_11;
    u32 temp_r3_12;
    u32 temp_r3_13;
    u32 temp_r3_14;
    u32 temp_r3_15;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r3_9;
    u32 temp_r4;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_r4_5;

    temp_r0 = arg0->f_104;
    if (temp_r0 != 0) {
        if (arg0->f_124 != lbl_6_rodata_514) {
            if (temp_r0 > 0) {
                var_r0 = 1;
            } else {
                var_r0 = temp_r0 >> 0x1F;
            }
            temp_r3 = arg0->f_110;
            if (temp_r3 != var_r0) {
                arg0->f_110 = -temp_r3;
            }
            arg0->f_11C = (arg0->f_114 + (arg0->f_11C + (arg0->f_110 * 0xC2))) - arg0->f_118;
            arg0->f_114 = arg0->f_118;
            arg0->f_108 -= arg0->f_104;
        } else {
            arg0->f_120 = 0x1E;
            arg0->f_108 = -arg0->f_104;
            arg0->f_10C = fn_801F6038(arg0->f_104);
            temp_r0_2 = arg0->f_104;
            if (temp_r0_2 > 0) {
                var_r0_2 = 1;
            } else {
                var_r0_2 = temp_r0_2 >> 0x1F;
            }
            arg0->f_110 = var_r0_2;
            arg0->f_114 = 0;
            arg0->f_11C = arg0->f_110 * 0xC2;
        }
        arg0->f_124 = lbl_6_rodata_514;
        arg0->f_104 = 0;
        goto block_15;
    }
    if ((s32) arg0->f_10C == 0) {
        return 0;
    }
block_15:
    temp_r0_3 = arg0->f_10C * arg0->f_120;
    if (arg0->f_124 >= (f32) temp_r0_3) {
        arg0->f_124 = (f32) temp_r0_3;
        temp_r29 = arg0->f_108;
        var_r26 = (s8) M2C_FIELD(lbl_802995E0, u8 *, 7);
        if (temp_r29 == 0) {

        } else {
            var_r30 = 0;
            if (temp_r29 > 0) {
                var_r0_3 = 1;
            } else {
                var_r0_3 = temp_r29 >> 0x1F;
            }
            temp_r4 = var_r26 + var_r0_3 + 8;
            temp_r3_2 = temp_r4 >> 0x1FU;
            temp_r0_4 = (temp_r4 << 0x1D) - temp_r3_2;
            var_r26 = ((temp_r0_4 << 3) | (temp_r0_4 >> 0x1DU)) + temp_r3_2;
loop_26:
            if ((s8) M2C_FIELD(&lbl_8029E460[var_r26], u8 *, 0xBA) == 0) {
block_22:
                if (temp_r29 > 0) {
                    var_r0_4 = 1;
                } else {
                    var_r0_4 = temp_r29 >> 0x1F;
                }
                temp_r3_3 = var_r26 + var_r0_4 + 8;
                temp_r3_4 = temp_r3_3 >> 0x1FU;
                temp_r0_5 = (temp_r3_3 << 0x1D) - temp_r3_4;
                var_r26 = ((temp_r0_5 << 3) | (temp_r0_5 >> 0x1DU)) + temp_r3_4;
                goto loop_26;
            }
            var_r30 += 1;
            if (var_r30 < fn_801F6038(temp_r29)) {
                goto block_22;
            }
        }
        M2C_FIELD(lbl_802995E0, u8 *, 7) = (u8) var_r26;
        M2C_FIELD(lbl_802995E0, s8 *, 6) = var_r26;
        arg0->f_10C = 0;
        arg0->f_108 = 0;
        arg0->f_124 = lbl_6_rodata_514;
        return 0;
    }
    temp_r4_2 = arg0->f_11C;
    var_r4 = temp_r4_2 ^ 0x80000000;
    var_r31 = 0;
    arg0->f_118 = (s32) (((f32) temp_r4_2 * fn_800A0DB8((s32) &lbl_6_rodata_570)) + (f32) arg0->f_114);
    var_r28 = arg0->f_118;
loop_37:
    temp_ret = fn_801F6038(var_r28, var_r4);
    temp_r3_5 = temp_ret;
    var_r4 = (s32) (u32) (u64) temp_ret;
    if (temp_r3_5 >= 0xC2) {
        temp_r3_6 = arg0->f_118;
        if (temp_r3_6 > 0) {
            var_r0_5 = 1;
        } else {
            var_r0_5 = temp_r3_6 >> 0x1F;
        }
        var_r31 -= var_r0_5;
        if (temp_r3_6 > 0) {
            var_r0_6 = 1;
        } else {
            var_r0_6 = temp_r3_6 >> 0x1F;
        }
        var_r28 -= var_r0_6 * 0xC2;
        goto loop_37;
    }
    if (fn_801F6038(var_r28) <= 0x61) {
        fn_801F6038(var_r28);
        temp_f31 = fn_800A0DB8((s32) &lbl_6_rodata_738, (s32) &lbl_6_rodata_734, (s32) &lbl_6_rodata_570);
        var_r26_2 = (s8) M2C_FIELD(lbl_802995E0, u8 *, 7);
        if (var_r31 == 0) {

        } else {
            var_r29 = 0;
            if (var_r31 > 0) {
                var_r0_7 = 1;
            } else {
                var_r0_7 = var_r31 >> 0x1F;
            }
            temp_r4_3 = var_r26_2 + var_r0_7 + 8;
            temp_r3_7 = temp_r4_3 >> 0x1FU;
            temp_r0_6 = (temp_r4_3 << 0x1D) - temp_r3_7;
            var_r26_2 = ((temp_r0_6 << 3) | (temp_r0_6 >> 0x1DU)) + temp_r3_7;
loop_49:
            if ((s8) M2C_FIELD(&lbl_8029E460[var_r26_2], u8 *, 0xBA) == 0) {
block_45:
                if (var_r31 > 0) {
                    var_r0_8 = 1;
                } else {
                    var_r0_8 = var_r31 >> 0x1F;
                }
                temp_r3_8 = var_r26_2 + var_r0_8 + 8;
                temp_r3_9 = temp_r3_8 >> 0x1FU;
                temp_r0_7 = (temp_r3_8 << 0x1D) - temp_r3_9;
                var_r26_2 = ((temp_r0_7 << 3) | (temp_r0_7 >> 0x1DU)) + temp_r3_9;
                goto loop_49;
            }
            var_r29 += 1;
            if (var_r29 < fn_801F6038(var_r31)) {
                goto block_45;
            }
        }
        fn_6_A540((s32) var_r26_2, temp_f31);
    } else {
        fn_801F6038(var_r28);
        temp_r0_8 = arg0->f_118;
        temp_f31_2 = fn_800A0DB8((s32) &lbl_6_rodata_738, (s32) &lbl_6_rodata_734, (s32) &lbl_6_rodata_570);
        if (temp_r0_8 > 0) {
            var_r0_9 = 1;
        } else {
            var_r0_9 = temp_r0_8 >> 0x1F;
        }
        temp_r30 = var_r31 - var_r0_9;
        var_r26_3 = (s8) M2C_FIELD(lbl_802995E0, u8 *, 7);
        if (temp_r30 == 0) {

        } else {
            var_r29_2 = 0;
            if (temp_r30 > 0) {
                var_r0_10 = 1;
            } else {
                var_r0_10 = temp_r30 >> 0x1F;
            }
            temp_r4_4 = var_r26_3 + var_r0_10 + 8;
            temp_r3_10 = temp_r4_4 >> 0x1FU;
            temp_r0_9 = (temp_r4_4 << 0x1D) - temp_r3_10;
            var_r26_3 = ((temp_r0_9 << 3) | (temp_r0_9 >> 0x1DU)) + temp_r3_10;
loop_65:
            if ((s8) M2C_FIELD(&lbl_8029E460[var_r26_3], u8 *, 0xBA) == 0) {
block_61:
                if (temp_r30 > 0) {
                    var_r0_11 = 1;
                } else {
                    var_r0_11 = temp_r30 >> 0x1F;
                }
                temp_r3_11 = var_r26_3 + var_r0_11 + 8;
                temp_r3_12 = temp_r3_11 >> 0x1FU;
                temp_r0_10 = (temp_r3_11 << 0x1D) - temp_r3_12;
                var_r26_3 = ((temp_r0_10 << 3) | (temp_r0_10 >> 0x1DU)) + temp_r3_12;
                goto loop_65;
            }
            var_r29_2 += 1;
            if (var_r29_2 < fn_801F6038(temp_r30)) {
                goto block_61;
            }
        }
        fn_6_A540((s32) var_r26_3, temp_f31_2);
    }
    var_r26_4 = (s8) M2C_FIELD(lbl_802995E0, u8 *, 7);
    if (var_r31 == 0) {

    } else {
        var_r29_3 = 0;
        if (var_r31 > 0) {
            var_r0_12 = 1;
        } else {
            var_r0_12 = var_r31 >> 0x1F;
        }
        temp_r4_5 = var_r26_4 + var_r0_12 + 8;
        temp_r3_13 = temp_r4_5 >> 0x1FU;
        temp_r0_11 = (temp_r4_5 << 0x1D) - temp_r3_13;
        var_r26_4 = ((temp_r0_11 << 3) | (temp_r0_11 >> 0x1DU)) + temp_r3_13;
loop_78:
        if ((s8) M2C_FIELD(&lbl_8029E460[var_r26_4], u8 *, 0xBA) == 0) {
block_74:
            if (var_r31 > 0) {
                var_r0_13 = 1;
            } else {
                var_r0_13 = var_r31 >> 0x1F;
            }
            temp_r3_14 = var_r26_4 + var_r0_13 + 8;
            temp_r3_15 = temp_r3_14 >> 0x1FU;
            temp_r0_12 = (temp_r3_14 << 0x1D) - temp_r3_15;
            var_r26_4 = ((temp_r0_12 << 3) | (temp_r0_12 >> 0x1DU)) + temp_r3_15;
            goto loop_78;
        }
        var_r29_3 += 1;
        if (var_r29_3 < fn_801F6038(var_r31)) {
            goto block_74;
        }
    }
    fn_6_AD04((s32) var_r26_4, var_r28, (s32) lbl_6_rodata_510, *lbl_6_rodata_510);
    return 1;
}