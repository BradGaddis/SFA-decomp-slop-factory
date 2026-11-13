#pragma ppc_unroll_factor_limit 1
#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001DB04(M2C_UNK);
extern "C" M2C_UNK fn_800D5908(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D5A64(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D5B0C(void *, M2C_UNK);
extern "C" M2C_UNK fn_800D5B34(void *, M2C_UNK);
extern "C" M2C_UNK fn_800D624C(void *, M2C_UNK);
extern "C" M2C_UNK fn_801F9500();

extern "C" u32 fn_800EA074();
extern "C" u32 fn_800EA180();

__declspec(section ".data") extern M2C_UNK lbl_8025B030;
__declspec(section ".data") extern M2C_UNK lbl_8025B080;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" const f32 lbl_803897A4;
extern "C" f32 lbl_803897A8;
extern "C" f32 lbl_803897B0;
extern "C" const f32 lbl_803897B8;
extern "C" const f32 lbl_803897C8;
extern "C" const f64 lbl_803897D0;

extern "C" void fn_800E9D24(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 sp14;
    f32 sp10;
    f32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f6;
    f32 temp_f7;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f5;
    f64 var_f0;
    s32 temp_r29;
    s32 var_r6;
    u32 temp_r3;
    u8 temp_r0;
    void *temp_r5;

    *((s32 *) &var_f1) = lbl_803897B8;
    M2C_FIELD(arg0, u32 (**)(u32, f32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, float, float, float))(fn_800EA180);
    M2C_FIELD(arg0, u32 (**)(f32, f32, f32), 0x2C) = (unsigned int (*)(float, float, float))(fn_800EA074);
    if ((f32) arg2 < var_f1) {

    } else {
        var_f1 = lbl_803897A8;
        if ((f32) arg2 > var_f1) {

        } else {
            var_f1 = (f32) arg2;
        }
    }
    var_f1_2 = lbl_803897B8;
    temp_r29 = (s32) var_f1;
    if ((f32) arg3 < var_f1_2) {

    } else {
        var_f1_2 = lbl_803897C8;
        if ((f32) arg3 > var_f1_2) {

        } else {
            var_f1_2 = (f32) arg3;
        }
    }
    sp8 = *((u8 *)&lbl_8025B080 + ((s32) var_f1_2 * 4));
    fn_800D5908(arg0, (u32) &sp8, -1U);
    fn_800D5B34((void *) arg0, 0);
    fn_800D5B0C((void *) arg0, 1);
    M2C_FIELD(arg0, s8 *, 0x4C) = (s8) (1 << temp_r29);
    M2C_FIELD(arg0, f32 *, 0x3EC) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x3F0) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x3F4) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, s32 *, 0x3F8) = 0;
    M2C_FIELD(arg0, f32 *, 0x3FC) = (f32) (lbl_803897B8 + ((lbl_803897A4 * (f32) fn_801F9500()) / lbl_803897B0));
    temp_r3 = fn_8001DB04((u32) temp_r29);
    if (temp_r3 != 0) {
        var_r6 = 0;
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) {
            var_r6 = 3;
        } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 2) {
            var_r6 = 4;
        } else {
            temp_r0 = M2C_FIELD(temp_r3, u8 *, 4);
            if (temp_r0 == 6) {
                var_r6 = 1;
            } else if (temp_r0 == 7) {
                var_r6 = 2;
            }
        }
        temp_r5 = (u8 *)&lbl_8025B030 + (var_r6 * 0x10);
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) == 1) {

        }
        temp_f3 = M2C_FIELD(arg1, f32 *, 4) - M2C_FIELD(temp_r3, f32 *, 0x84);
        temp_f1 = M2C_FIELD(arg1, f32 *, 0) - M2C_FIELD(temp_r3, f32 *, 0x80);
        temp_f6 = (f32) temp_f3;
        temp_f4 = M2C_FIELD(arg1, f32 *, 8) - M2C_FIELD(temp_r3, f32 *, 0x88);
        var_f5 = lbl_803897B8;
        temp_f7 = (f32) temp_f1;
        spC = temp_f1;
        temp_f2 = (f32) temp_f4;
        sp10 = temp_f3;
        sp14 = temp_f4;
        temp_f1_2 = (temp_f2 * temp_f2) + ((temp_f7 * temp_f7) + (temp_f6 * temp_f6));
        if (temp_f1_2 != var_f5) {
            if (var_f5 == temp_f1_2) {
                var_f0 = lbl_803897D0;
            } else {
                var_f0 = (f64) temp_f1_2 * __frsqrte(temp_f1_2);
            }
            var_f5 = (f32) var_f0;
        }
        if (var_f5 < M2C_FIELD(temp_r5, f32 *, 0)) {

        } else if (var_f5 > M2C_FIELD(temp_r5, f32 *, 4)) {

        }
        fn_800D624C((void *) arg0, (s32) &lbl_8025B030);
    }
    fn_800D5A64((s32) arg0, 1, arg0 + 0x2E4, arg0 + 0x33C, 0, 0, 0, 0);
}
