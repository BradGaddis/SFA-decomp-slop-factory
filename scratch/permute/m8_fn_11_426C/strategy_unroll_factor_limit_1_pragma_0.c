#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_11_3B74C();                   /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_5F8;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_604;
__declspec(section ".data") extern f32 lbl_11_rodata_610;
__declspec(section ".data") extern f32 lbl_11_rodata_614;
__declspec(section ".data") extern f32 lbl_11_rodata_618;
__declspec(section ".data") extern f32 lbl_11_rodata_61C;
__declspec(section ".data") extern f32 lbl_11_rodata_620;
__declspec(section ".data") extern f32 lbl_11_rodata_624;
__declspec(section ".data") extern f32 lbl_11_rodata_628;
__declspec(section ".data") extern f32 lbl_11_rodata_62C;
__declspec(section ".data") extern f32 lbl_11_rodata_630;
extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80386170;

void fn_11_426C(u8 *arg0) {
    s32 sp24;
    s32 sp20;
    u32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r29;
    u32 *phi_r30;
    s32 phi_r29;
    u32 b0;

    if ((s16) M2C_FIELD(arg0, s16 *, 0xE4) > 0) {
        sp20 = M2C_FIELD(&lbl_11_rodata_5F8, s32 *, 4);
        sp1C = M2C_FIELD(&lbl_11_rodata_5F8, u32 *, 0);
        temp_f28 = lbl_11_rodata_610;
        sp24 = M2C_FIELD(&lbl_11_rodata_5F8, s32 *, 8);
        temp_f29 = lbl_11_rodata_614;
        temp_f30 = lbl_11_rodata_618;
        temp_f31 = lbl_11_rodata_61C;
        temp_f24 = lbl_11_rodata_624;
        temp_f25 = lbl_11_rodata_620;
        temp_f26 = lbl_11_rodata_628;
        phi_r30 = &sp1C;
        phi_r29 = 0;
        do {
            sp10 = M2C_FIELD(&lbl_11_rodata_604, f32 *, 0);
            sp14 = M2C_FIELD(&lbl_11_rodata_604, f32 *, 4);
            sp18 = M2C_FIELD(&lbl_11_rodata_604, f32 *, 8);
            sp10 = (M2C_FIELD(arg0, f32 *, 0x80) + ((temp_f28 * (f32) fn_801F9500()) / temp_f29)) - temp_f30;
            sp14 = temp_f31 + ((M2C_FIELD(arg0, f32 *, 0x84) + ((temp_f28 * (f32) fn_801F9500()) / temp_f29)) - temp_f30);
            sp18 = (M2C_FIELD(arg0, f32 *, 0x88) + ((temp_f28 * (f32) fn_801F9500()) / temp_f29)) - temp_f30;
            fn_800CA340((u32) &lbl_80386170, 0U, *phi_r30, (u32) &sp10, 0U, 0U, 1U, temp_f25 + ((temp_f24 * (f32) fn_801F9500()) / temp_f29));
            sp8 = M2C_FIELD(&lbl_80386170, s32 *, 0);
            spC = M2C_FIELD(&lbl_80386170, s32 *, 4);
            fn_800D2718(&sp8, M2C_FIELD(&lbl_80386170, s32 *, 0));
            temp_r29 = phi_r29 + 1;
            phi_r30 += 4;
            phi_r29 = temp_r29;
        } while (temp_r29 < 3);
        fn_800969D0((u32) M2C_FIELD(arg0, s16 *, 0x100), (u32) (arg0 + 0x80), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_8009145C(0x82U, (u32) (arg0 + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_62C, lbl_11_rodata_630);
        fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0xFC));
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    }
}
