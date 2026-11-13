#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern s32 lbl_8025A998;
extern f32 lbl_80385B00;
extern const f32 lbl_80389208;
extern f32 lbl_8038920C;
extern f32 lbl_80389214;
extern f32 lbl_80389218;
extern const f32 lbl_8038921C;
extern const f32 lbl_80389220;
extern const f32 lbl_80389224;
extern const f32 lbl_80389228;
extern f32 lbl_8038922C;
extern f32 lbl_80389230;
extern f32 lbl_80389234;
extern const f32 lbl_80389238;
extern const f32 lbl_8038923C;

u32 fn_800C6980(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u16 s0;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f25_3;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f2;
    f32 temp_f30;
    f32 var_f29;
    s32 *var_r25;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r26;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r5;
    s32 temp_ret;
    s32 temp_ret_3;
    s32 var_r22;
    s32 var_r23;
    s32 var_r24;
    s32 var_r28;
    u32 temp_r0;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r6;
    u32 temp_ret_2;
    u32 var_r3;
    u32 var_r4;
    u32 b0;

    var_r4 = (u32) (u64) fn_800C7964(arg0, ((s32)0), ((s32)0), farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x48) == lbl_8038920C) {
        M2C_FIELD(arg0, u8 *, 0x5C) = -1U;
    }
    temp_f30 = lbl_80389214;
    var_r25 = &lbl_8025A998;
    var_r23 = 0;
    do {
        var_r3 = var_r23 ^ 0x80000000;
        temp_f28 = temp_f30 * (f32) var_r23;
        if ((s8) M2C_FIELD(arg0, u8 *, 0x5C) <= var_r23) {
            if (M2C_FIELD(arg0, f32 *, 0x48) > temp_f28) {
                M2C_FIELD(arg0, f32 *, 0x40) = (f32) lbl_8038920C;
                M2C_FIELD(arg0, u8 *, 0x5C) = (u8) (var_r23 + 1);
                M2C_FIELD(arg0, f32 *, 0x4C) = (f32) M2C_FIELD(arg0, f32 *, 0x48);
            }
        }
        if (var_r23 <= (s8) M2C_FIELD(arg0, u8 *, 0x5C)) {
            temp_f25 = -((lbl_8038921C * (f32) strlen(*var_r25, (s32) var_r4)) - lbl_80389218);
            if (var_r23 == (s8) M2C_FIELD(arg0, u8 *, 0x5C)) {
                var_r28 = (s32) (lbl_80389220 * ((M2C_FIELD(arg0, f32 *, 0x48) - M2C_FIELD(arg0, f32 *, 0x4C)) * (f32) strlen(*var_r25, 0x43300000)));
            } else {
                var_r28 = strlen(*var_r25, 0x43300000);
            }
            var_r4 = 0x01000000;
            var_r3 = 0x4EC50000;
            var_f29 = temp_f25;
            var_r24 = *var_r25;
            temp_f25_2 = lbl_8038921C;
            temp_f27 = lbl_80389230;
            var_r22 = 0;
            temp_r26 = (s32) ((lbl_80389228 * (temp_f28 + ((lbl_80389208 - M2C_FIELD(arg0, f32 *, 0x4C)) - (M2C_FIELD(arg0, f32 *, 0x40) / lbl_80389220)))) + lbl_80389224);
loop_12:
            if (var_r22 < var_r28) {
                temp_f28_2 = M2C_FIELD(arg0, f32 *, 0x3C);
                temp_ret = fn_800C91A4((s32) M2C_FIELD(var_r24, M2C_UNK *, 0));
                temp_r3 = temp_ret;
                temp_r0 = temp_ret / 13;
                temp_r5 = (temp_ret / 13) * 0xD;
                temp_r4 = temp_r0 >> 0x1FU;
                sp8 = 0x01000714;
                temp_ret_2 = fn_800A1460(0x10003A1DU, (u32) (s32) var_f29, (u32) temp_r26, 0x10U, 0xE4U, 0x84U, 0U, 0U, lbl_8038922C, temp_f28_2, lbl_80389208, lbl_80389208, temp_f25_2 * (f32) (temp_r3 - temp_r5), temp_f27 * (f32) (temp_r0 + temp_r4), temp_f25_2, temp_f27);
                var_r3 = temp_ret_2;
                var_r4 = (u32) (u64) temp_ret_2;
                var_f29 += temp_f25_2;
                var_r22 += 1;
                var_r24 += 1;
                goto loop_12;
            }
        }
        var_r23 += 1;
        var_r25 += 4;
    } while (var_r23 < 9);
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x40);
    ((s32)0);
    if (temp_f2 == lbl_8038920C) {
        temp_f1 = temp_f2 + lbl_80385B00;
        M2C_FIELD(arg0, f32 *, 0x40) = temp_f1;
        if (temp_f1 > lbl_80389208) {
            M2C_FIELD(arg0, f32 *, 0x40) = (f32) lbl_80389208;
        }
    }
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x48) == lbl_80389234) {
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0x40) == lbl_80389208) {
            temp_f25_3 = M2C_FIELD(arg0, f32 *, 0x38);
            temp_ret_3 = fn_800C91A4(0x24);
            temp_r3_2 = temp_ret_3;
            temp_r0_2 = MULT_HI(0x4EC4EC4F, temp_r3_2);
            temp_r4_2 = temp_ret_3 / 13;
            temp_r6 = temp_r4_2 >> 0x1FU;
            sp8 = 0x01000714;
            temp_r0_3 = temp_r0_2 >> 2;
            var_r3 = fn_800A1460(0x10003A1DU, (u32) (s32) lbl_80389238, (u32) (s32) lbl_8038923C, 0x10U, 0xE4U, 0x84U, 0U, 0U, lbl_8038922C, temp_f25_3, lbl_80389208, lbl_80389208, lbl_8038921C * (f32) (temp_r3_2 - ((temp_r4_2 + temp_r6) * 0xD)), lbl_80389230 * (f32) (temp_r0_3 + ((u32) temp_r0_3 >> 0x1FU)), lbl_8038921C, lbl_80389230);
        }
    }
    return var_r3;
}
