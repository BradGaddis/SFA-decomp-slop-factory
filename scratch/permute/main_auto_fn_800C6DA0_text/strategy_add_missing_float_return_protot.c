#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8025A938;
__declspec(section ".data") extern M2C_UNK lbl_8025A978;
__declspec(section ".data") extern M2C_UNK lbl_802995E0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E40;
extern const u32 lbl_803891F8;
extern const u32 lbl_803891FC;
extern const s32 lbl_80389200;
extern const f32 lbl_80389208;
extern const f32 lbl_8038920C;
extern const f32 lbl_80389218;
extern const f32 lbl_8038921C;
extern const f32 lbl_8038922C;
extern f32 lbl_80389230;
extern f32 lbl_80389250;
extern f32 lbl_80389254;
extern const f32 lbl_80389258;

u32 fn_800C6DA0(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u32 sp18;
    u32 sp14;
    s32 sp10;
    s32 sp8;
    M2C_UNK *var_r24_3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f28;
    s32 var_r24;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f5;
    f32 temp_f5_2;
    s32 *var_r25;
    s32 temp_r25;
    s32 temp_r25_2;
    s32 temp_r26;
    s32 temp_r30;
    s32 temp_ret;
    s32 temp_ret_2;
    f32 temp_f28_2;
    s32 var_r24_2;
    s32 var_r29;
    u32 *var_r26;
    u32 *var_r27;
    u32 var_r28;
    u8 *var_r23;
    u8 *var_r23_2;
    u8 var_r3;

    sp18 = lbl_803891F8;
    sp14 = lbl_803891FC;
    sp10 = lbl_80389200;
    fn_800C7964(arg0, lbl_803891FC, lbl_803891F8, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x48) == lbl_8038920C) {
        temp_r30 = strlen(*((u8 *)&lbl_8025A978 + (M2C_FIELD(&lbl_802A2E40, u8 *, 1) * 4)), (s32) &lbl_802A2E40);
        temp_f31 = lbl_8038921C;
        temp_r25 = (s32) lbl_80389250;
        var_r23 = (unsigned char *) (*((u8 *)&lbl_8025A978 + (M2C_FIELD(&lbl_802A2E40, u8 *, 1) * 4)));
        var_r24 = 0;
        temp_f27 = -((temp_f31 * (f32) temp_r30) - lbl_80389218);
        temp_f29 = lbl_80389230;
loop_3:
        if (var_r24 < temp_r30) {
            temp_f28 = M2C_FIELD(arg0, f32 *, 0x3C);
            temp_ret = fn_800C91A4((s32) *var_r23);
            temp_f5 = (f32) (temp_ret % 13);
            temp_f0 = (f32) (temp_ret / 13);
            sp8 = 0x01000714;
            fn_800A1460(0x10003A1DU, (u32) (s32) ((temp_f31 * (f32) var_r24) + temp_f27), (u32) temp_r25, 0x10U, 0xE4U, 0x84U, 0U, 0U, lbl_8038922C, temp_f28, lbl_80389208, lbl_80389208, temp_f31 * temp_f5, temp_f29 * temp_f0, temp_f31, temp_f29);
            var_r24 += 1;
            var_r23 += 1;
            goto loop_3;
        }
    }
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x48) == lbl_8038920C) {
        temp_r26 = strlen(*((u8 *)&lbl_8025A938 + ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 4) * 4)), (s32) &lbl_802995E0);
        temp_f29_2 = lbl_8038921C;
        var_r23_2 = (unsigned char *) (*((u8 *)&lbl_8025A938 + ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 4) * 4)));
        temp_r25_2 = (s32) lbl_80389254;
        temp_f27_2 = -((temp_f29_2 * (f32) temp_r26) - lbl_80389218);
        temp_f31_2 = lbl_80389230;
        var_r24_2 = 0;
loop_7:
        if (var_r24_2 < temp_r26) {
            temp_f28_2 = M2C_FIELD(arg0, f32 *, 0x3C);
            temp_ret_2 = fn_800C91A4((s32) *var_r23_2);
            temp_f5_2 = (f32) (temp_ret_2 % 13);
            temp_f0_2 = (f32) (temp_ret_2 / 13);
            sp8 = 0x01000714;
            fn_800A1460(0x10003A1DU, (u32) (s32) ((temp_f29_2 * (f32) var_r24_2) + temp_f27_2), (u32) temp_r25_2, 0x10U, 0xE4U, 0x84U, 0U, 0U, lbl_8038922C, temp_f28_2, lbl_80389208, lbl_80389208, temp_f29_2 * temp_f5_2, temp_f31_2 * temp_f0_2, temp_f29_2, temp_f31_2);
            var_r24_2 += 1;
            var_r23_2 += 1;
            goto loop_7;
        }
    }
    var_r24_3 = &lbl_802A2E40;
    var_r25 = &sp10;
    var_r26 = &sp14;
    var_r27 = &sp18;
    var_r29 = 0;
    var_r28 = 0x30;
    do {
        var_r3 = M2C_FIELD(&lbl_802A2B60, u8 *, 0x152);
        if (var_r3 & (1 << var_r29)) {
            sp8 = 0x01020714;
            /* add `extern f32 fn_800A1460(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_r3 = fn_800A1460(0x10003A1FU, 0x210U, var_r28, (u32) *var_r27, (u32) *var_r26, (u32) *var_r25, 0U, 0U, lbl_8038922C, M2C_FIELD(arg0, f32 *, 0x3C), lbl_80389208, lbl_80389208, lbl_80389258 * (f32) M2C_FIELD(var_r24_3, u8 *, 0xB), lbl_8038920C, lbl_80389258, lbl_80389258);
        }
        var_r29 += 1;
        var_r25 += 1;
        var_r26 += 1;
        var_r27 += 1;
        var_r28 += 0x30;
        var_r24_3 += 1;
    } while (var_r29 < 4);
    return (u32) var_r3;
}
