#include "types.h"

u32 fn_800D3898(void *);                            /* extern */
extern f32 lbl_803861BC;
extern const f32 lbl_803898F0;
extern f32 lbl_803898F4;
extern const f32 lbl_803898F8;
extern f32 lbl_80389910;
extern const f32 lbl_80389914;
extern f32 lbl_80389918;
extern f32 lbl_8038991C;

u32 fn_800EEDCC(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f30;
    f64 temp_f1;
    s32 var_r24;
    s32 var_r25;
    s32 var_r26;
    s32 var_r28;
    s32 var_r30_2;
    u32 temp_r0;
    u32 temp_ret_2;
    u32 var_r26_2;
    u32 var_r27;
    u32 var_r29;
    u32 var_r30;
    u32 var_r3_2;
    u32 var_r4;
    u32 b0;
    u64 temp_ret;
    u64 var_r3;
    u8 temp_r0_2;
    u8 temp_r3;
    u8 temp_r3_2;
    u8 *temp_r3_3;
    void *__restrict var_r3_3;
    void *__restrict var_r3_4;

    temp_f31 = lbl_803861BC;
    temp_f29 = M2C_FIELD(arg0, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) (temp_f29 + temp_f31);
    if (M2C_FIELD(arg0, f32 *, 0x14) < lbl_803898F0) {
        var_r3_2 = fn_800D3898(M2C_FIELD(arg0, void **, 4));
    } else {
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        var_r3_2 = ((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1DU) & 1;
    }
    if (var_r3_2 != 0) {
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_803898F4;
    }
    temp_ret = M2C_FIELD(M2C_FIELD(arg0, void **, 0), u64 (**)(u32), 0xC)(arg0);
    var_r3 = temp_ret;
    var_r4 = (u32) temp_ret;
    if (var_r3 != 0) {
        temp_r3 = M2C_FIELD(arg0, u8 *, 0x21);
        if ((temp_r3 != 0) && (temp_f2 = M2C_FIELD(arg0, f32 *, 0x14), var_f30 = lbl_803898F0, ((temp_f2 > var_f30) != 0))) {
            if (temp_r3 <= 1U) {

            } else {
                /* add `extern f32 fn_801FF69C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_ret_2 = fn_801FF69C((u32) temp_r3, var_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), temp_f29 / (temp_f2 / (f32) temp_r3));
                temp_f1 = M2C_BITWISE(f64, temp_ret_2);
                var_r4 = (u32) (u64) temp_ret_2;
                var_f30 = (f32) temp_f1 / (f32) (M2C_FIELD(arg0, u8 *, 0x21) - 1);
            }
            temp_r3_2 = M2C_FIELD(arg0, u8 *, 0x21);
            temp_f29_2 = M2C_FIELD(arg0, f32 *, 0x14) / (f32) temp_r3_2;
            fn_801FFD00((s32) temp_r3_2, (s32) var_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */));
            temp_f1_2 = -((lbl_80389914 * var_f30) - lbl_80389910);
            M2C_FIELD(arg0, s8 *, 0x20) = (s8) (lbl_80389918 * (((temp_f29_2 - (f32) M2C_ERROR(/* Read from unset register $f1 */)) / temp_f29_2) * temp_f1_2));
            M2C_FIELD(arg0, f32 *, 0x1C) = temp_f1_2;
            M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (M2C_FIELD(arg0, f32 *, 0x1C) * (M2C_FIELD(arg0, f32 *, 0x18) * M2C_FIELD(M2C_FIELD(arg0, void **, 4), f32 *, 0xE8)));
        } else {
            M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (M2C_FIELD(arg0, f32 *, 0x18) * M2C_FIELD(M2C_FIELD(arg0, void **, 4), f32 *, 0xE8));
        }
        temp_f30 = lbl_8038991C;
        var_r30 = arg0;
        var_r26 = 0;
        do {
            temp_f1_3 = M2C_FIELD(var_r30, f32 *, 0x184);
            M2C_FIELD(var_r30, f32 *, 0x180) = (f32) ((temp_f31 * temp_f1_3) + M2C_FIELD(var_r30, f32 *, 0x180));
            var_r26 += 1;
            M2C_FIELD(var_r30, f32 *, 0x17C) = (f32) (M2C_FIELD(arg0, f32 *, 0x1E0) * M2C_BITWISE(f32, fn_8015F068((u32) (s32) (temp_f30 * M2C_FIELD(var_r30, f32 *, 0x180)), M2C_ERROR(/* Read from unset register $r4 */), temp_f1_3)));
            var_r30 += 0xC;
        } while (var_r26 < 8);
        var_r27 = arg0;
        var_r26_2 = arg0;
        var_r25 = 0;
        var_r28 = 0;
loop_26:
        if (var_r25 < (s32) M2C_FIELD(arg0, s32 *, 0x178)) {
            var_r30_2 = var_r28;
            var_r29 = var_r27;
            var_r24 = 0;
loop_24:
            if (var_r24 < (s32) M2C_FIELD(var_r26_2, u8 *, 0x34)) {
                temp_r0 = M2C_FIELD(arg0, u32 *, 0x174);
                if (temp_r0 != 0U) {
                    var_r3_3 = (void *)(temp_r0 + var_r30_2);
                } else {
                    var_r3_3 = M2C_FIELD(var_r29, void **, 0x84);
                }
  spC = M2C_FIELD(var_r3_3, f32 *, 4);
                 sp8 = M2C_FIELD(var_r3_3, f32 *, 0);
                sp10 = M2C_FIELD(var_r3_3, f32 *, 8);
                temp_r3_3 = M2C_FIELD(arg0, void **, 4);
                temp_r0_2 = M2C_FIELD(M2C_FIELD(temp_r3_3, void **, 0x6C), u8 *, 7);
                if (temp_r0_2 != 0) {
                    var_r3_4 = temp_r3_3 + 0x6C + temp_r0_2;
                } else {
                    var_r3_4 = NULL;
                }
                temp_f2_2 = M2C_FIELD(var_r3_4, f32 *, 0x28) + ((sp10 * M2C_FIELD(var_r3_4, f32 *, 0x1C)) + ((sp8 * M2C_FIELD(var_r3_4, f32 *, 4)) + (spC * M2C_FIELD(var_r3_4, f32 *, 0x10))));
                temp_f0 = M2C_FIELD(var_r3_4, f32 *, 0x24) + ((sp10 * M2C_FIELD(var_r3_4, f32 *, 0x18)) + ((sp8 * M2C_FIELD(var_r3_4, f32 *, 0)) + (spC * M2C_FIELD(var_r3_4, f32 *, 0xC))));
                sp10 = M2C_FIELD(var_r3_4, f32 *, 0x2C) + ((sp10 * M2C_FIELD(var_r3_4, f32 *, 0x20)) + ((sp8 * M2C_FIELD(var_r3_4, f32 *, 8)) + (spC * M2C_FIELD(var_r3_4, f32 *, 0x14))));
                sp8 = temp_f0;
                spC = temp_f2_2;
                fn_800D3D44(M2C_FIELD(arg0, void **, 4), &sp8);
                var_r24 += 1;
                var_r30_2 += 0xC;
                var_r29 += 4;
                var_r28 += 0xC;
                var_r27 += 4;
                goto loop_24;
            }
            var_r26_2 += 4;
            var_r25 += 1;
            goto loop_26;
        }
        var_r3 = (u64) M2C_FIELD(arg0, s32 *, 0x30);
        temp_f2_3 = (M2C_FIELD(var_r3, f32 *, 0x24) * (f32) M2C_FIELD(var_r3, u8 *, 0x33)) / lbl_803898F8;
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2C) * temp_f31) + M2C_FIELD(arg0, f32 *, 0x28));
loop_29:
        if (M2C_FIELD(arg0, f32 *, 0x28) > temp_f2_3) {
            M2C_FIELD(arg0, f32 *, 0x28) = (f32) (M2C_FIELD(arg0, f32 *, 0x28) - temp_f2_3);
            goto loop_29;
        }
loop_32:
        if (M2C_FIELD(arg0, f32 *, 0x28) < lbl_803898F0) {
            M2C_FIELD(arg0, f32 *, 0x28) = (f32) (M2C_FIELD(arg0, f32 *, 0x28) + temp_f2_3);
            goto loop_32;
        }
    }
    return (u32) var_r3;
}
