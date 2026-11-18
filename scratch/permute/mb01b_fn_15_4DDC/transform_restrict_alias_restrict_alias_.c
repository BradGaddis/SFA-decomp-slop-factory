#include "types.h"

__declspec(section ".data") extern f32 lbl_15_rodata_130;
__declspec(section ".data") extern f32 lbl_15_rodata_148;
__declspec(section ".data") extern f32 lbl_15_rodata_1B4;
__declspec(section ".data") extern f32 lbl_15_rodata_1B8;
__declspec(section ".data") extern f32 lbl_15_rodata_1C0;
__declspec(section ".data") extern f32 lbl_15_rodata_1DC;
__declspec(section ".data") extern M2C_UNK lbl_15_rodata_A8;
__declspec(section ".data") extern f32 lbl_15_rodata_C0;
__declspec(section ".data") extern f32 lbl_15_rodata_D8;
__declspec(section ".data") extern f32 lbl_15_rodata_EC;
__declspec(section ".data") extern f32 lbl_15_rodata_F4;
__declspec(section ".data") extern f32 lbl_15_rodata_F8;
extern M2C_UNK lbl_80386170;

void fn_15_4DDC(u8 const * __restrict arg0) {
    u8 const *self = arg0;
    f32 sp8C;
    f32 sp88;
    f32 __attribute__((aligned(16))) sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    M2C_UNK sp48;
    M2C_UNK sp40;
    s32 sp3C;
    s32 sp38;
    M2C_UNK sp30;
    s32 sp2C;
    s32 sp28;
    M2C_UNK sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 var_f1;
    u8 *temp_r31;
    void *temp_r30;

    temp_r31 = M2C_FIELD(self, void **, 0x10);
    temp_r30 = M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x10), void **, 0x10);
    if (((u8) M2C_FIELD(temp_r30, u8 *, 0x12D) != 0) && (M2C_FIELD(temp_r31, s16 *, 0xDE) > 0)) {
        M2C_FIELD(self, s8 *, 0xCC) = 0x1E;
    } else {
        M2C_FIELD(self, s8 *, 0xCC) = 0x10;
    }
    fn_8003D75C(self);
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x109) == 1) {
        sp58 = M2C_FIELD(self, s32 *, 0x100);
        sp5C = M2C_FIELD(self, s32 *, 0x104);
        fn_800D22B4(&sp58, (s32) &lbl_15_rodata_1C0, (s32) &lbl_15_rodata_1B4);
        fn_800D31D8((u32) (self + 0x100), 0U, lbl_15_rodata_130, M2C_ERROR(/* Read from unset register $f2 */));
        sp50 = M2C_FIELD(self, s32 *, 0x108);
        sp54 = M2C_FIELD(self, s32 *, 0x10C);
        fn_800D22B4(&sp50, (s32) &lbl_15_rodata_1C0, (s32) &lbl_15_rodata_1B4);
        fn_800D31D8((u32) (self + 0x108), 0U, lbl_15_rodata_130, M2C_ERROR(/* Read from unset register $f2 */));
        sp84 = M2C_FIELD(self, f32 *, 0x70);
        sp88 = M2C_FIELD(self, f32 *, 0x74);
        sp8C = M2C_FIELD(self, f32 *, 0x78) - lbl_15_rodata_148;
        fn_800D335C((u32) &sp48, 0U, 0U, 0xC0U, (u32) &sp84, 0U, 0U, 1U, lbl_15_rodata_F8);
        sp78 = M2C_FIELD(&lbl_15_rodata_A8, f32 *, 0);
        sp7C = M2C_FIELD(&lbl_15_rodata_A8, f32 *, 4);
        sp80 = M2C_FIELD(&lbl_15_rodata_A8, f32 *, 8);
        sp78 = M2C_FIELD(temp_r31, f32 *, 0x40) * lbl_15_rodata_D8;
        sp7C = M2C_FIELD(temp_r31, f32 *, 0x44) * lbl_15_rodata_D8;
        sp80 = M2C_FIELD(temp_r31, f32 *, 0x48) * lbl_15_rodata_D8;
        fn_800D335C((u32) &sp40, (u32) &lbl_80386170, 0U, 0xD2U, (u32) (temp_r31 + 0x70), 0U, 0U, 1U, lbl_15_rodata_EC);
        sp38 = M2C_FIELD(&lbl_80386170, s32 *, 0);
        sp3C = M2C_FIELD(&lbl_80386170, s32 *, 4);
        fn_800D2698(&sp38, (s32) &sp78, 0, 0, M2C_FIELD(&lbl_80386170, s32 *, 0), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
        M2C_FIELD(temp_r31, u8 *, 0x109) = 0U;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x10A) == 1) {
        fn_8005E564(M2C_FIELD(M2C_FIELD(M2C_FIELD(self, void **, 0x10), void **, 0x10), s32 *, 0x10), self + 0x70, 0x14);
        M2C_FIELD(temp_r31, u8 *, 0x10A) = 0U;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x107) == 1) {
        if ((u8) M2C_FIELD(temp_r31, u8 *, 0x104) < 4U) {
            var_f1 = M2C_FIELD(temp_r30, f32 *, 0xDC) - lbl_15_rodata_F4;
        } else {
            var_f1 = lbl_15_rodata_F4 + M2C_FIELD(temp_r30, f32 *, 0xDC);
        }
        sp6C = var_f1 - M2C_FIELD(self, f32 *, 0x70);
        sp70 = M2C_FIELD(temp_r30, f32 *, 0xE0) - M2C_FIELD(self, f32 *, 0x74);
        sp74 = M2C_FIELD(temp_r30, f32 *, 0xE4) - M2C_FIELD(self, f32 *, 0x78);
        fn_800284DC((u32) self, (u32) (self + 0x70), (u32) &sp6C, 0x79U);
        M2C_FIELD(temp_r31, u8 *, 0x107) = 0U;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x108) == 1) {
        sp60 = lbl_15_rodata_C0;
        sp64 = lbl_15_rodata_C0;
        *((s32 *) &sp68) = lbl_15_rodata_1B8;
        fn_800D335C((u32) &sp30, (u32) (self + 0x100), (u32) self, 0xCFU, (u32) &sp60, 0U, 0U, 1U, lbl_15_rodata_EC);
        sp28 = M2C_FIELD(self, s32 *, 0x100);
        sp2C = M2C_FIELD(self, s32 *, 0x104);
        fn_800D2D78(&sp28, (s32) (self + 0x70));
        fn_800D335C((u32) &sp20, (u32) (self + 0x108), (u32) self, 0x91U, (u32) &sp60, 0U, 0U, 1U, lbl_15_rodata_1DC);
        sp18 = M2C_FIELD(self, s32 *, 0x108);
        sp1C = M2C_FIELD(self, s32 *, 0x10C);
        fn_800D2D78(&sp18, (s32) (self + 0x70));
        M2C_FIELD(temp_r31, u8 *, 0x108) = 0U;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x108) == 2) {
        sp10 = M2C_FIELD(self, s32 *, 0x100);
        sp14 = M2C_FIELD(self, s32 *, 0x104);
        fn_800D22B4(&sp10, (s32) &lbl_15_rodata_1C0, (s32) &lbl_15_rodata_1B4);
        fn_800D31D8((u32) (self + 0x100), 0U, lbl_15_rodata_130, M2C_ERROR(/* Read from unset register $f2 */));
        sp8 = M2C_FIELD(self, s32 *, 0x108);
        spC = M2C_FIELD(self, s32 *, 0x10C);
        fn_800D22B4(&sp8, (s32) &lbl_15_rodata_1C0, (s32) &lbl_15_rodata_1B4);
        fn_800D31D8((u32) (self + 0x108), 0U, lbl_15_rodata_130, M2C_ERROR(/* Read from unset register $f2 */));
        M2C_FIELD(temp_r31, u8 *, 0x108) = 0U;
    }
}
