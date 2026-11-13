#include "types.h"



extern "C" M2C_UNK DCFlushRange(M2C_UNK, M2C_UNK, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800F587C(M2C_UNK, f32, M2C_UNK);
extern "C" M2C_UNK fn_8016F2BC(M2C_UNK, void *);
extern "C" M2C_UNK fn_8017B684(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8017F550(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80181810(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80181854();

__declspec(section ".data") extern M2C_UNK lbl_802157A8;
__declspec(section ".data") extern M2C_UNK lbl_802157B4;
__declspec(section ".data") extern M2C_UNK lbl_802D4820;
extern "C" s32 lbl_803862BC;
extern "C" s32 lbl_803862C0;
extern "C" s32 lbl_803862C4;
extern "C" s32 lbl_803862CC;

extern "C" u32 fn_800F4F34(f32 farg0, f32 farg1, f32 farg2) {
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    u32 sp14;
    u32 sp10;
    u32 spC;
    s32 sp8;
    M2C_UNK *var_r3;
    f32 var_f1;
    s32 temp_r5;
    s32 var_r24;
    s32 var_r25;
    s32 var_r26;
    u8 var_r10;
    u32 temp_ret;
    u32 temp_ret_2;
    u8 *var_r27;

    var_f1 = farg0;
    var_r3 = &lbl_802157B4;
    var_r27 = (u8 *)&lbl_802D4820 + 0xA0;
    var_r26 = 1;
loop_4:
    if (var_r26 < (s32) lbl_803862C4) {
        fn_8017B684(M2C_FIELD(var_r27, u32 *, 0x2C), (u32) &sp14, (u32) &sp10, (u32) &spC);
        var_r10 = 8;
        M2C_FIELD(var_r27, f32 *, 0x28) = (f32) (((f32) M2C_FIELD(var_r27, u8 *, 0x33) * ((f32) sp10 * M2C_FIELD(var_r27, f32 *, 0x24))) / ((f32) M2C_FIELD(var_r27, u8 *, 0x31) * ((f32) sp14 * M2C_FIELD(var_r27, f32 *, 0x20))));
        if (spC == 1U) {
            var_r10 = 0xC;
        }
        M2C_FIELD(var_r27, s8 *, 0x36) = var_r10;
        sp24 = M2C_FIELD(&lbl_802157A8, s32 *, 0);
        sp28 = M2C_FIELD(&lbl_802157A8, s32 *, 4);
        sp2C = M2C_FIELD(&lbl_802157A8, s32 *, 8);
        sp18 = M2C_FIELD(&lbl_802157B4, s32 *, 0);
        sp1C = M2C_FIELD(&lbl_802157B4, s32 *, 4);
        sp20 = M2C_FIELD(&lbl_802157B4, s32 *, 8);
        fn_80181810((s32) (var_r27 + 0x40), 0x60);
        sp8 = 0;
        fn_8016F2BC(0x01000014, &sp8);
        temp_r5 = sp8 | ((&sp24)[M2C_FIELD(var_r27, u8 *, 0x30)] | (&sp18)[M2C_FIELD(var_r27, u8 *, 0x32)]);
        sp8 = temp_r5;
        fn_8017F550(0, (s32) M2C_FIELD(var_r27, u32 *, 0x2C), temp_r5, 0);
        M2C_FIELD(var_r27, s32 *, 0x38) = fn_80181854();
        temp_ret = DCFlushRange((u32) (var_r27 + 0x40), (u32) M2C_FIELD(var_r27, s32 *, 0x38), M2C_ERROR(/* Read from unset register $r5 */));
        var_f1 = M2C_BITWISE(f32, temp_ret);
        var_r3 = (int *)(temp_ret);
        var_r27 += 0xA0;
        var_r26 += 1;
        goto loop_4;
    }
    var_r24 = 0;
    var_r25 = 0;
    lbl_803862CC = 0;
loop_7:
    if (var_r25 < (s32) lbl_803862BC) {
        /* add `extern f32 fn_800F587C(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret_2 = fn_800F587C( (M2C_UNK)(var_r24 + lbl_803862C0) , (f32)(var_f1) , M2C_ERROR(/* Read from unset register $f2 */));
        var_f1 = M2C_BITWISE(f32, temp_ret_2);
        var_r3 = (int *)(temp_ret_2);
        var_r24 += 0xF0;
        var_r25 += 1;
        goto loop_7;
    }
    return (u32) var_r3;
}
