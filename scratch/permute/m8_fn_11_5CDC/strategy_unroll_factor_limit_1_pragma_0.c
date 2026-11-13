#pragma ppc_unroll_factor_limit 1
#include "types.h"

f32 fn_80020650(void *, s32);                       /* extern */
M2C_UNK memset(void **, M2C_UNK, M2C_UNK);          /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_708;
__declspec(section ".data") extern f32 lbl_11_rodata_70C;
__declspec(section ".data") extern f32 lbl_11_rodata_710;
__declspec(section ".data") extern f32 lbl_11_rodata_714;
__declspec(section ".data") extern f32 lbl_11_rodata_718;
__declspec(section ".data") extern f32 lbl_11_rodata_71C;
__declspec(section ".data") extern f32 lbl_11_rodata_754;
__declspec(section ".data") extern f32 lbl_11_rodata_75C;
__declspec(section ".data") extern f32 lbl_11_rodata_760;
extern M2C_UNK lbl_802A3050;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;

    extern M2C_UNK arg_sp70;
    extern M2C_UNK arg_sp6C;
    extern M2C_UNK arg_sp68;
    extern M2C_UNK arg_sp84;
    extern M2C_UNK arg_sp88;
    extern M2C_UNK arg_sp4C;
    extern M2C_UNK arg_sp48;
    extern M2C_UNK arg_sp8C;
    extern M2C_UNK arg_sp74;
    extern M2C_UNK arg_sp60;
    extern M2C_UNK arg_sp44;
    extern M2C_UNK arg_sp5C;
    extern M2C_UNK arg_sp58;
    extern M2C_UNK arg_sp54;
    extern M2C_UNK arg_sp50;
void fn_11_5CDC(u8 * __restrict arg0, s32 arg2, s32 arg3, void * __restrict arg_sp0, M2C_UNK arg_sp10, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, u32 arg_sp40, void * __restrict arg_sp64, M2C_UNK arg_sp90) {
    u8 *self = arg0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_ret;
    u32 temp_r3;
    u32 temp_r3_2;

    u8 *sp;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0xE0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0xC) = (s32) saved_reg_r29;
    M2C_FIELD(self, f32 *, 0x10C) = (f32) (M2C_FIELD(self, f32 *, 0x10C) - lbl_80385B08);
    if ((s32) M2C_FIELD(self, s32 *, 0x110) > 0) {
        M2C_FIELD(self, f32 *, 0x114) = fn_800317AC(0x2F8, (s32) &lbl_11_rodata_754, arg2, arg3);
    }
    M2C_FIELD(self, f32 *, 0x104) = (f32) -((lbl_11_rodata_75C * lbl_80385B08) - M2C_FIELD(self, f32 *, 0x104));
    fn_8015E8DC(&arg_sp30, self + 0x100, (s32) &lbl_80385B08);
    M2C_FIELD(self, f32 *, 0x80) = (f32) (M2C_FIELD(self, f32 *, 0x80) + arg_sp30);
    M2C_FIELD(self, f32 *, 0x84) = (f32) (M2C_FIELD(self, f32 *, 0x84) + arg_sp34);
    temp_f1 = M2C_FIELD(self, f32 *, 0x88);
    M2C_FIELD(self, f32 *, 0x88) = (f32) (temp_f1 + arg_sp38);
    temp_f1_2 = M2C_BITWISE(f32, fn_80066520((u32) (self + 0x80), (u32) &arg_sp90, (u32) self, 0x20U, temp_f1)) + lbl_11_rodata_71C;
    ((s32)0);
    if (temp_f1_2 == M2C_FIELD(self, f32 *, 0x84)) {
        M2C_FIELD(self, f32 *, 0x84) = temp_f1_2;
        M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_11_rodata_714;
        M2C_FIELD(self, s32 *, 0x110) = (s32) (M2C_FIELD(self, s32 *, 0x110) + 1);
        ((s32)0);
        if (M2C_FIELD(self, f32 *, 0x10C) == lbl_11_rodata_718) {
            fn_80027C58(0U, (u32) (self + 0x80), 0x67U, 0U, 5U);
            fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
            return;
        }
        if (M2C_FIELD(self, f32 *, 0x118) > lbl_11_rodata_708) {
            M2C_FIELD(self, s16 *, 0x11C) = fn_80091020((u32) M2C_FIELD(self, s16 *, 0x11C), lbl_11_rodata_718);
            fn_8009145C(0x2BU, (u32) (self + 0x80), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_11_rodata_71C, lbl_11_rodata_718);
        } else if ((s16) M2C_FIELD(self, s16 *, 0x11C) < 0) {
            M2C_FIELD(self, s16 *, 0x11C) = fn_800911D4(0x2AU, (u32) (self + 0x80), 0U, (u32) self, ((s32)0), ((s32)0), ((s32)0), lbl_11_rodata_71C, lbl_11_rodata_718);
        }
        M2C_FIELD(self, f32 *, 0x118) = (f32) lbl_11_rodata_718;
        goto block_11;
    }
    M2C_FIELD(self, f32 *, 0x118) = (f32) (M2C_FIELD(self, f32 *, 0x118) + lbl_80385B00);
block_11:
    if ((s16) M2C_FIELD(self, s16 *, 0xDE) <= 0) {
        fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x18U, (u32) (self + 0x80), 0U, 0U, 1U, lbl_11_rodata_71C);
        fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
        return;
    }
    memset(&arg_sp64, 0, 0x2C);
    arg_sp64 = self;
    arg_sp88 = 0x10;
    arg_sp84 = 1;
    arg_sp68 = M2C_FIELD(self, f32 *, 0x80);
    arg_sp6C = M2C_FIELD(self, f32 *, 0x84);
    arg_sp70 = M2C_FIELD(self, f32 *, 0x88);
    arg_sp74 = (f32) M2C_FIELD(&lbl_802A3050, s16 *, 0x1024) / lbl_11_rodata_760;
    arg_sp8C = 0x67;
    arg_sp8C = 5;
    temp_r3 = fn_8001DBB8(0U);
    if (temp_r3 != 0) {
        temp_ret = fn_80020650(self + 0x80, temp_r3 + 0x80);
        if (!(temp_ret > lbl_11_rodata_708)) {
            temp_r3_2 = fn_80025BE4((s32) self, (s32) (u32) M2C_BITWISE(u64, temp_ret), ((s32)0));
            if (temp_r3_2 != 0) {
                fn_8015D214(temp_r3_2 + 0x50);
                fn_8015EA1C(&arg_sp18, temp_r3 + 0x80, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                if (!(arg_sp18 > lbl_11_rodata_70C) && !(arg_sp18 < lbl_11_rodata_710) && !(((arg_sp20 * arg_sp20) + (arg_sp1C * arg_sp1C)) > lbl_11_rodata_714)) {
                    arg_sp40 = temp_r3;
                    arg_sp48 = M2C_FIELD(temp_r3_2, f32 *, 0x40);
                    arg_sp4C = M2C_FIELD(temp_r3_2, f32 *, 0x44);
                    arg_sp50 = M2C_FIELD(temp_r3_2, f32 *, 0x48);
                    arg_sp54 = lbl_11_rodata_718;
                    arg_sp58 = lbl_11_rodata_71C;
                    arg_sp5C = lbl_11_rodata_718;
                    arg_sp44 = lbl_11_rodata_71C;
                    arg_sp60 = 7;
                    fn_80025960((s32) &arg_sp64, (s32) &arg_sp40);
                }
            }
        }
    }
    M2C_FIELD(self, s32 *, 0x90) = (s32) (M2C_FIELD(self, s32 *, 0x90) + (0x10000 / (s32) lbl_80385AF4));
    fn_8001FDE0(self);
}
