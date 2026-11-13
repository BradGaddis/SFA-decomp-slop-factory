#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800A90B0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801FA700(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801FA8E4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" const f32 lbl_80389038;

extern "C" u32 fn_800B49DC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s8 sp21;
    M2C_UNK sp18;
    s8 sp11;
    M2C_UNK sp8;
    f32 temp_f31;
    u32 var_r27;
    s32 var_r26;
    s32 temp_r25;
    u32 var_r24;
    u32 temp_r3_2;
    u8 temp_r3;

    *((s32 *) &temp_f31) = lbl_80389038;
    var_r24 = arg1;
    var_r27 = 0U;
loop_9:
    if (var_r27 < arg2) {
        M2C_FIELD(var_r24, s16 *, 6) = 0;
        M2C_FIELD(var_r24, s8 *, 0xE) = 0;
        M2C_FIELD(var_r24, s8 *, 0xD) = 0;
        M2C_FIELD(var_r24, s8 *, 0xF) = 0;
        M2C_FIELD(var_r24, s16 *, 0x10) = 0;
        M2C_FIELD(var_r24, f32 *, 0x18) = temp_f31;
        M2C_FIELD(var_r24, f32 *, 0x14) = temp_f31;
        M2C_FIELD(var_r24, f32 *, 0x1C) = temp_f31;
        fn_801FA8E4((u32) &sp18, M2C_FIELD(var_r24, u32 *, 0), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
        fn_801FA8E4((u32) &sp8, M2C_FIELD(var_r24, u32 *, 0), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
        sp21 = 0x30;
        var_r26 = 0;
        sp11 = 0x39;
        temp_r25 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x64), s32 *, 4);
loop_7:
        if (var_r26 < temp_r25) {
            /* add `extern f32 fn_800A90B0(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r3_2 = fn_800A90B0( (M2C_UNK)((u32) M2C_FIELD(arg0, void **, 0x64)) , (u32) var_r26);
            if ((temp_r3_2 != 0) && ((fn_801FA700((u32) &sp18, temp_r3_2, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */)) == 0) || (fn_801FA700((u32) &sp8, temp_r3_2, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */)) == 0))) {
                M2C_FIELD(var_r24, s16 *, 0x12) = (s16) (var_r26 + 1);
            } else {
                var_r26 += 1;
                goto loop_7;
            }
        }
        var_r27 += 1;
        var_r24 += 0x20;
        goto loop_9;
    }
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u8 *, 0x68) * 4)), u32 *, 0x40) = arg1;
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u8 *, 0x68) * 4)), u32 *, 0x58) = arg2;
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u8 *, 0x68) * 2)), s16 *, 0x50) = (s16) arg3;
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x68);
    M2C_FIELD(arg0, u8 *, 0x68) = (u8) (temp_r3 + 1);
    return (u32) temp_r3;
}
