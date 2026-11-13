#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_11_rodata_1338;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_1344;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_1350;
__declspec(section ".data") extern f32 lbl_11_rodata_1378;
__declspec(section ".data") extern f32 lbl_11_rodata_1388;
__declspec(section ".data") extern f32 lbl_11_rodata_13B8;
__declspec(section ".data") extern f32 lbl_11_rodata_1408;
extern M2C_UNK lbl_802A2B60;

void fn_11_2D798(u8 const * __restrict arg0) {
    u8 *self = arg0;
    M2C_UNK sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f31;
    s16 var_r30;
    s32 var_r28;

    sp28 = M2C_FIELD(&lbl_11_rodata_1338, s32 *, 0);
    sp2C = M2C_FIELD(&lbl_11_rodata_1338, s32 *, 4);
    sp30 = M2C_FIELD(&lbl_11_rodata_1338, s32 *, 8);
    sp1C = M2C_FIELD(&lbl_11_rodata_1344, s32 *, 0);
    sp20 = M2C_FIELD(&lbl_11_rodata_1344, s32 *, 4);
    sp24 = M2C_FIELD(&lbl_11_rodata_1344, s32 *, 8);
    sp10 = M2C_FIELD(&lbl_11_rodata_1350, s32 *, 0);
    sp14 = M2C_FIELD(&lbl_11_rodata_1350, s32 *, 4);
    sp18 = M2C_FIELD(&lbl_11_rodata_1350, s32 *, 8);
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x100)) {
        fn_80162610(1);
        if (M2C_BITWISE(f32, fn_80070A88(0x166FU, self + 0x130, lbl_11_rodata_1408, M2C_ERROR(/* Read from unset register $f2 */))) > lbl_11_rodata_1388) {
            fn_80016D70(0x166F, self + 0x130, M2C_ERROR(/* Read from unset register $r5 */));
            sp8 = 0;
            spA = 0;
            spC = M2C_FIELD(self, s16 *, 0x236);
            fn_800139B8((s32) &sp34, (s32) &sp8, 0, (s32) &sp28);
            fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            fn_80016D70(0x1673, (s32) &sp34, M2C_ERROR(/* Read from unset register $r5 */));
            sp8 = 0;
            spA = 0;
            spC = 0;
            fn_800139B8((s32) &sp34, (s32) &sp8, 0, (s32) &sp1C);
            fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            fn_80016D70(0x1670, (s32) &sp34, M2C_ERROR(/* Read from unset register $r5 */));
            fn_80016D70(0x1672, (s32) (self + 0x19C), M2C_ERROR(/* Read from unset register $r5 */));
            fn_80016D70(0x1672, (s32) (self + 0x1CC), M2C_ERROR(/* Read from unset register $r5 */));
            fn_80016D70(0x1672, (s32) (self + 0x1FC), M2C_ERROR(/* Read from unset register $r5 */));
            if ((s16) M2C_FIELD(self, s16 *, 0xDE) > 0) {
                if ((s16) M2C_FIELD(self, s16 *, 0x18C) > 0) {
                    fn_8008ABF4((u32) (self + 0x154), lbl_11_rodata_1378, lbl_11_rodata_1378, lbl_11_rodata_1378, lbl_11_rodata_13B8);
                }
                sp8 = 0;
                spA = 0;
                spC = 0;
                fn_800139B8((s32) &sp34, (s32) &sp8, 0, (s32) &sp10);
                fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                fn_80016D70(0x1671, (s32) &sp34, M2C_ERROR(/* Read from unset register $r5 */));
                if ((s16) M2C_FIELD(self, s16 *, 0x18C) > 0) {
                    fn_8008ABB4();
                }
            }
        }
        temp_f31 = lbl_11_rodata_1388;
        var_r28 = 0;
        var_r30 = 0;
        do {
            spC = var_r30;
            spA = 0;
            sp8 = 0;
            fn_800139B8((s32) &sp34, (s32) &sp8, 4, 0);
            fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            if (M2C_BITWISE(f32, fn_80070A88(0x166BU, (u32) &sp34, lbl_11_rodata_1378, M2C_ERROR(/* Read from unset register $f2 */))) > temp_f31) {
                fn_80016D70(0x166B, (s32) &sp34, M2C_ERROR(/* Read from unset register $r5 */));
            }
            fn_800139B8((s32) &sp34, (s32) &sp8, 4, 0);
            fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            if (M2C_BITWISE(f32, fn_80070A88(0x166CU, (u32) &sp34, lbl_11_rodata_1378, M2C_ERROR(/* Read from unset register $f2 */))) > temp_f31) {
                fn_80016D70(0x166C, (s32) &sp34, M2C_ERROR(/* Read from unset register $r5 */));
            }
            var_r28 += 1;
            var_r30 += 0x8000;
        } while (var_r28 < 2);
    }
}
