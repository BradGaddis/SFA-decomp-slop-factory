#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001295C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80013454(f32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800134B4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800139B8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800335CC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8005DF68(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 sp78;
extern "C" u32 sp74;
extern "C" u32 sp70;
extern "C" u32 sp80;
extern "C" u32 arg_sp0;
extern "C" u32 sp54;
extern "C" u32 sp50;
extern "C" u32 sp4C;

__declspec(section ".data") extern M2C_UNK lbl_8022BB20;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" u32 lbl_80385B14;

extern "C" u32 fn_80077AF4(u32 arg0) {
    M2C_UNK sp58;
    M2C_UNK sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    s16 spC;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 sp1C;
    s16 spA;
    s16 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f1;
    f32 var_f2;
    s32 temp_r4;
    u16 temp_r0;
    u32 temp_r5;
    u8 var_r3;
    u8 *temp_r31;
    u8 var_r7;

    var_r3 = M2C_FIELD(arg0, u8 *, 0x1FA);
    if ((u32) lbl_80385B14 == (u32) (s8) var_r3) {
        temp_f1 = M2C_BITWISE(f32, fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
        temp_r31 = (u8 *)&lbl_8022BB20 + 0x20;
        if (*(temp_r31 + ((s8) M2C_FIELD(arg0, u8 *, 0x200) * 0x24)) & 0x10) {
            fn_80013454(M2C_BITWISE(f32, fn_80013454( (f32)(temp_f1) , M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
            sp28 = sp10;
            sp2C = sp14;
            sp30 = sp18;
            sp8 = M2C_FIELD(arg0, s16 *, 0x154) + M2C_FIELD(arg0, s16 *, 0x1E6);
            spC = 0;
            spA = M2C_FIELD(arg0, s16 *, 0x156) + M2C_FIELD(arg0, s16 *, 0x1E8);
            var_r3 = fn_8001295C((u32) &sp34, (u32) &sp8, 4U);
            var_f2 = sp4C;
            var_f1 = sp50;
            sp1C = var_f2;
            sp20 = var_f1;
            sp24 = sp54;
        } else {
            temp_f2 = M2C_FIELD(arg0, f32 *, 0x13C);
            sp10 = temp_f2;
            sp14 = sp80;
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x144);
            sp18 = temp_f0;
            sp28 = temp_f2;
            sp2C = sp80;
            sp30 = temp_f0;
            var_r3 = fn_800139B8((u32) &sp58, arg0 + 0x1E0, 4U, 0U);
            var_f2 = sp70;
            var_f1 = sp74;
            sp1C = var_f2;
            sp20 = var_f1;
            sp24 = sp78;
        }
        if ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) < 0x13) {
            temp_r4 = (s8) M2C_FIELD(arg0, u8 *, 0x200) * 0x24;
            if (*(temp_r31 + temp_r4) & 1) {
                temp_r0 = M2C_FIELD(arg0, u16 *, 0x24E);
                if (temp_r0 < 0x3200U) {
                    var_r7 = M2C_FIELD(((u8 *)&lbl_8022BB20 + temp_r4), u8 *, 0xA);
                } else if (temp_r0 < 0x6400U) {
                    var_r7 = 1;
                } else if (temp_r0 < -0x6A00U) {
                    var_r7 = 2;
                } else {
                    var_r7 = 3;
                }
            } else {
                var_r7 = M2C_FIELD(((u8 *)&lbl_8022BB20 + temp_r4), u8 *, 0xA);
            }
            return fn_800335CC(arg0, arg0 + 0x368, (u32) &sp28, (u32) &sp1C, (u32) var_r7, var_f1, var_f2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        }
        /* Duplicate return node #18. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        temp_r5 = M2C_FIELD(arg0, u32 *, 0x104);
        if (temp_r5 != 0U) {
            sp28 = M2C_FIELD(arg0, f32 *, 0x80);
            sp2C = M2C_FIELD(arg0, f32 *, 0x84);
            sp30 = M2C_FIELD(arg0, f32 *, 0x88);
            /* add `extern f32 fn_8005DF68(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_r3 = fn_8005DF68((u32) (s8) var_r3, arg0 + 0x80, temp_r5 + 0xE0, arg0, 0U, M2C_ERROR(/* Read from unset register $f1 */));
        }
    }
    return (u32) var_r3;
}
