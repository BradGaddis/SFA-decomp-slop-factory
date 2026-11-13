#include "types.h"

M2C_UNK fn_11_42A34(s32, void *, M2C_UNK *, s32, f32); /* extern */
u64 fn_8015D214(s32);                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_16C4;
__declspec(section ".data") extern f32 lbl_11_rodata_16D0;
__declspec(section ".data") extern f32 lbl_11_rodata_1704;
__declspec(section ".data") extern f32 lbl_11_rodata_1708;

extern M2C_UNK arg_sp24;
extern M2C_UNK arg_sp28;
void fn_11_42710(s32 arg0, void * __restrict arg1, s32 arg2, s32 arg3, void * __restrict arg_sp0, M2C_UNK arg_sp10, s32 arg_sp20, M2C_UNK arg_sp30) {
    void *self = arg1;
    f32 temp_f1;
    s32 temp_r25;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r4;
    s32 var_r24;
    s32 var_r25;
    s32 var_r25_2;
    s32 var_r30;
    s32 var_r31;
    s32 var_r31_2;
    u32 temp_r3;
    u32 temp_ret_10;
    u32 temp_ret_12;
    u32 temp_ret_2;
    u32 temp_ret_4;
    u32 temp_ret_6;
    u32 temp_ret_8;
    u64 temp_ret;
    u64 temp_ret_11;
    u64 temp_ret_3;
    u64 temp_ret_5;
    u64 temp_ret_7;
    u64 temp_ret_9;

extern u8 sp[];
    u32 saved_reg_lr;
    M2C_FIELD(sp + (-0x60 - ((s32) sp & 0xF)), M2C_UNK *, 0) = (int) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    var_r31 = 0;
    arg_sp20 = M2C_FIELD(&lbl_11_rodata_16C4, s32 *, 0);
    arg_sp24 = M2C_FIELD(&lbl_11_rodata_16C4, s32 *, 4);
    arg_sp28 = M2C_FIELD(&lbl_11_rodata_16C4, s32 *, 8);
    temp_r3 = fn_8001DB04(0U);
    if (temp_r3) {
        fn_8015E8A8(&arg_sp10, temp_r3 + 0x80, self);
        temp_f1 = M2C_BITWISE(f32, fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
        if (temp_f1 < lbl_11_rodata_1704) {
            var_r31 = 1;
        }
        if (temp_f1 < lbl_11_rodata_1708) {
            var_r31 = 2;
        }
    }
    if (arg3 == 0x52) {
        var_r25 = 0;
        var_r31_2 = 0xE38;
        if (var_r31 != 0) {
            var_r25 = -0xE38;
            var_r31_2 = 0xE38 >> 1;
        }
        temp_ret = fn_8015D214(arg2);
        temp_r3_2 = -var_r25;
  temp_ret_2 = fn_8015D2A4((u32) temp_r30, (u32) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
         temp_r30 = (s32) (((u32) temp_r3_2 >> 0x1FU) + temp_r3_2) >> 1;
        fn_8015D484((u32) ((s32) (((u32) var_r31_2 >> 0x1FU) + var_r31_2) >> 1), (u32) (u64) temp_ret_2, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret_2), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_8015EAE8(&arg_sp30, &arg_sp20);
        fn_11_42A34(arg0, self, &arg_sp30, arg3, lbl_11_rodata_16D0);
        temp_ret_3 = fn_8015D214(arg2);
        temp_ret_4 = fn_8015D2A4((u32) temp_r30, (u32) temp_ret_3, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret_3), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        temp_r3_3 = -var_r31_2;
        fn_8015D484((u32) ((s32) (((u32) temp_r3_3 >> 0x1FU) + temp_r3_3) >> 1), (u32) (u64) temp_ret_4, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret_4), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_8015EAE8(&arg_sp30, &arg_sp20);
        fn_11_42A34(arg0, self, &arg_sp30, arg3, lbl_11_rodata_16D0);
        return;
    }
    var_r25_2 = 0x1C71;
    temp_r4 = -0x1C71;
    temp_r3_4 = ((u32) temp_r4 >> 0x1FU) + temp_r4;
    var_r30 = temp_r4;
    var_r24 = temp_r3_4 >> 1;
    if (var_r31 != 0) {
        var_r24 = (s32) -var_r24 / 4;
        var_r30 = temp_r3_4 >> 1;
    }
    if (var_r31 == 2) {
        var_r25_2 = 0x1C71 >> 1;
    }
    temp_ret_5 = fn_8015D214(arg2);
    temp_ret_6 = fn_8015D2A4((u32) var_r24, (u32) temp_ret_5, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret_5), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_r31 = (s32) (((u32) var_r25_2 >> 0x1FU) + var_r25_2) >> 1;
    fn_8015D484((u32) temp_r31, (u32) (u64) temp_ret_6, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret_6), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015EAE8(&arg_sp30, &arg_sp20);
    fn_11_42A34(arg0, self, &arg_sp30, arg3, lbl_11_rodata_16D0);
    temp_ret_7 = fn_8015D214(arg2);
    temp_ret_8 = fn_8015D2A4((u32) var_r24, (u32) temp_ret_7, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret_7), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_r3_5 = -var_r25_2;
    temp_r25 = (s32) (((u32) temp_r3_5 >> 0x1FU) + temp_r3_5) >> 1;
    fn_8015D484((u32) temp_r25, (u32) (u64) temp_ret_8, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret_8), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015EAE8(&arg_sp30, &arg_sp20);
    fn_11_42A34(arg0, self, &arg_sp30, arg3, lbl_11_rodata_16D0);
    temp_ret_9 = fn_8015D214(arg2);
    temp_ret_10 = fn_8015D2A4((u32) var_r30, (u32) temp_ret_9, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret_9), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015D484((u32) temp_r31, (u32) (u64) temp_ret_10, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret_10), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015EAE8(&arg_sp30, &arg_sp20);
    fn_11_42A34(arg0, self, &arg_sp30, arg3, lbl_11_rodata_16D0);
    temp_ret_11 = fn_8015D214(arg2);
    /* add `extern f32 fn_8015D2A4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_12 = fn_8015D2A4((u32) var_r30, (u32) temp_ret_11, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret_11), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015D484((u32) temp_r25, (u32) (u64) temp_ret_12, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret_12), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015EAE8(&arg_sp30, &arg_sp20);
    fn_11_42A34(arg0, self, &arg_sp30, arg3, lbl_11_rodata_16D0);
}
