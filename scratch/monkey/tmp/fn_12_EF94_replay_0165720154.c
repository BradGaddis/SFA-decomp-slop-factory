#include "types.h"

__declspec(section ".data") extern const f32 lbl_12_rodata_6F0;
__declspec(section ".data") extern const f32 lbl_12_rodata_710;
__declspec(section ".data") extern f32 lbl_12_rodata_714;
__declspec(section ".data") extern f32 lbl_12_rodata_718;
__declspec(section ".data") extern f32 lbl_12_rodata_71C;
__declspec(section ".data") extern const f32 lbl_12_rodata_724;
__declspec(section ".data") extern f32 lbl_12_rodata_728;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

    extern M2C_UNK arg_sp14;
    extern M2C_UNK arg_sp24;
    extern M2C_UNK arg_sp20;
void fn_12_EF94(u8 * __restrict arg0, void * __restrict arg_sp0, s32 arg_sp10, s32 arg_sp18, s32 arg_sp1C, M2C_UNK arg_sp30, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48) {
    u8 *self = arg0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f3;
    u16 temp_r3_2;
    u16 temp_r3_6;
    u32 *temp_r31;
    u32 *temp_r4;
    u32 *temp_r7;
    u32 *temp_r8;
    u8 temp_r3;
    u8 temp_r4_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;

    u8 *sp;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0xC0 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    temp_r4 = M2C_FIELD(self, u32 **, 0x10);
    if (((u32) M2C_FIELD((u32) self, u32 *, 0x214) != (u32) temp_r4) || ((u32) M2C_FIELD(self, u32 *, 0x218) != (u32) *temp_r4)) {
        fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
        return;
    }
    fn_80106FBC(&arg_sp30);
    temp_r31 = M2C_FIELD(self, u32 **, 0x10);
    fn_801243BC(self + 0xE8);
    var_f2 = M2C_FIELD(self, f32 *, 0x11C);
    M2C_FIELD(self, f32 *, 0x11C) = (f32) (var_f2 + lbl_80385B08);
    if (M2C_FIELD(self, f32 *, 0x11C) > lbl_12_rodata_710) {
        M2C_FIELD(self, u8 *, 0x213) = 1U;
    }
    temp_r3 = M2C_FIELD(temp_r31, u8 *, 0x111);
    if ((s8) temp_r3 != 0) {
        M2C_FIELD(self, u8 *, 0x213) = temp_r3;
    }
    if ((s8) M2C_FIELD(self, u8 *, 0x213) != 0) {
        temp_r4_2 = M2C_FIELD(self, u8 *, 0x212);
        if ((s8) temp_r4_2 < 2) {
            var_f2_2 = arg_sp3C;
        } else if ((s8) temp_r4_2 > 3) {
            var_f2_2 = arg_sp40;
        } else {
            var_f2_2 = lbl_12_rodata_6F0;
        }
        if (temp_r4_2 & 1) {
            var_f3 = arg_sp48;
        } else {
            var_f3 = arg_sp44;
        }
        var_f2 = lbl_12_rodata_714 * var_f2_2;
        M2C_FIELD(self, f32 *, 0x200) = var_f2;
        M2C_FIELD(self, f32 *, 0x204) = (f32) (lbl_12_rodata_714 * var_f3);
        M2C_FIELD(self, f32 *, 0x208) = (f32) lbl_12_rodata_718;
        temp_r3_2 = M2C_FIELD(self, u16 *, 0x100);
        if (!(temp_r3_2 & 0x100)) {
            M2C_FIELD(self, u16 *, 0x100) = (u16) (temp_r3_2 | 0x4000);
            M2C_FIELD(temp_r31, s8 *, 0x110) = -1;
        }
    }
    fn_800315D8((u32) (self + 0x80), (u32) (self + 0x200), 0x96U, ((s32)0), lbl_12_rodata_71C, var_f2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(self, s16 *, 0x1DC) = 0x4000;
    if ((s8) M2C_FIELD(self, u8 *, 0x211) != 0) {
        M2C_FIELD(self, s32 *, 0x98) = (s32) -M2C_FIELD(temp_r31, s32 *, 0x11C);
    }
    M2C_FIELD(self, f32 *, 0x1F0) = (f32) (M2C_FIELD(self, f32 *, 0x200) - M2C_FIELD(self, f32 *, 0x80));
    M2C_FIELD(self, f32 *, 0x1F4) = (f32) (M2C_FIELD(self, f32 *, 0x204) - M2C_FIELD(self, f32 *, 0x84));
    temp_f1 = M2C_FIELD(self, f32 *, 0x208);
    M2C_FIELD(self, f32 *, 0x1F8) = (f32) (temp_f1 - M2C_FIELD(self, f32 *, 0x88));
    if (lbl_12_rodata_6F0 != M2C_BITWISE(f32, fn_8015ECE4(temp_f1, ((s32)0), ((s32)0), ((s32)0)))) {
        temp_r3_3 = self + 0x1F0;
        fn_8015E904(temp_r3_3, temp_r3_3);
    }
    temp_f2 = M2C_FIELD(self, f32 *, 0x20C);
    M2C_FIELD(self, f32 *, 0x180) = (f32) ((temp_f2 * lbl_80385B08) + M2C_FIELD(self, f32 *, 0x180));
    temp_f1_2 = M2C_FIELD(self, f32 *, 0x20C);
    if (M2C_FIELD(self, f32 *, 0x180) > temp_f1_2) {
        M2C_FIELD(self, f32 *, 0x180) = temp_f1_2;
    }
    fn_800315D8((u32) (self + 0x110), (u32) (self + 0x1F0), 0x1AEU, ((s32)0), lbl_12_rodata_71C, temp_f2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r3_4 = self + 0x110;
    fn_8015E904(temp_r3_4, temp_r3_4);
    temp_r3_5 = self + 0x110;
    fn_8015E8DC(temp_r3_5, temp_r3_5, ((s32)0));
    fn_8008C92C((u32) (self + 0x70), (u32) (self + 0x1A0), (u32) (self + 0x1B8), (u32) (self + 0x190), (u32) self, 6U, 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r3_6 = M2C_FIELD(self, u16 *, 0x100);
    if (temp_r3_6 & 0x4000) {
        if (temp_r3_6 & 0x2000) {
            M2C_FIELD(M2C_FIELD(self, u32 **, 0x10), f32 *, 0x120) = (f32) M2C_FIELD(self, f32 *, 0x70);
            temp_r8 = M2C_FIELD(self, u32 **, 0x10);
            M2C_FIELD(temp_r8, f32 *, 0x124) = (f32) M2C_FIELD(self, f32 *, 0x74);
            temp_r7 = M2C_FIELD(self, u32 **, 0x10);
            M2C_FIELD(temp_r7, f32 *, 0x128) = (f32) M2C_FIELD(self, f32 *, 0x78);
            fn_8009145C(0x39U, (u32) (self + 0x70), 0U, 0U, (u32) temp_r7, (u32) temp_r8, ((s32)0), lbl_12_rodata_724, lbl_12_rodata_6F0);
            fn_800D335C((u32) &arg_sp18, 0U, 0U, 1U, (u32) (self + 0x70), 0U, 0U, 1U, lbl_12_rodata_728);
            arg_sp20 = arg_sp18;
            arg_sp24 = arg_sp1C;
            arg_sp10 = arg_sp18;
            arg_sp14 = arg_sp1C;
            fn_800D2044(&arg_sp10, 1);
            M2C_FIELD(self, u16 *, 0x100) = (u16) (M2C_FIELD(self, u16 *, 0x100) & 0xFFFFDFFF);
            return;
        }
        fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
    }
}
