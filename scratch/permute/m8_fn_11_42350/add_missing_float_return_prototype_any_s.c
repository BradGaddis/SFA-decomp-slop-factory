#include "types.h"

u64 memset(void **, M2C_UNK, M2C_UNK);              /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_16D0;
__declspec(section ".data") extern f32 lbl_11_rodata_16D4;
__declspec(section ".data") extern f32 lbl_11_rodata_16E0;
__declspec(section ".data") extern f64 lbl_11_rodata_16E8;
__declspec(section ".data") extern f32 lbl_11_rodata_16F0;
__declspec(section ".data") extern f32 lbl_11_rodata_16F4;
__declspec(section ".data") extern f32 lbl_11_rodata_16F8;
__declspec(section ".data") extern f32 lbl_11_rodata_16FC;
__declspec(section ".data") extern f32 lbl_11_rodata_1700;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B08;

    extern M2C_UNK arg_sp78;
    extern M2C_UNK arg_sp14;
    extern M2C_UNK arg_sp48;
    extern M2C_UNK arg_sp44;
    extern M2C_UNK arg_sp58;
    extern M2C_UNK arg_sp54;
    extern M2C_UNK arg_sp70;
    extern M2C_UNK arg_sp74;
    extern M2C_UNK arg_sp60;
    extern M2C_UNK arg_sp5C;
void fn_11_42350(u8 * __restrict arg0, u32 arg1, void * __restrict arg_sp0, s16 arg_sp10, M2C_UNK arg_sp20, M2C_UNK arg_sp30, f32 arg_sp40, void * __restrict arg_sp50, M2C_UNK arg_sp7C, M2C_UNK arg_sp84, M2C_UNK arg_sp90) {
    u8 *self = arg0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    u16 temp_r30;
    u32 temp_r31;
    u32 temp_r3_3;
    u32 temp_r4;
    u32 temp_r5;
    u32 temp_ret;
    void *temp_r28;
    void *temp_r3_2;
    void *temp_r3;

    u8 *sp;
    u32 saved_reg_r28;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0xD0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0xC) = (s32) saved_reg_r29;
    M2C_FIELD(sp, s32 *, -0x10) = (s32) saved_reg_r28;
    temp_r31 = fn_8001F194((u32) M2C_FIELD(self, u16 *, 0x108), arg1);
    arg_sp40 = M2C_FIELD(self, f32 *, 0x80);
    arg_sp44 = M2C_FIELD(self, f32 *, 0x84);
    arg_sp48 = M2C_FIELD(self, f32 *, 0x88);
    if ((s32) M2C_FIELD(self, s32 *, 0x34) > 0) {
        temp_r3 = self + 0x80;
        M2C_FIELD(self, f32 *, 0x114) = (f32) (M2C_FIELD(self, f32 *, 0x114) - (lbl_11_rodata_16E0 * lbl_80385B08 * lbl_80385B08));
        fn_8015E874(temp_r3, temp_r3, self + 0x110);
        temp_f1 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        M2C_FIELD(self, f32 *, 0x11C) = (f32) (M2C_FIELD(self, f32 *, 0x11C) + temp_f1);
        fn_80066520((u32) (self + 0x80), (u32) &arg_sp7C, 0U, 0x20U, temp_f1);
        arg_sp10 = (s16) M2C_FIELD(self, s32 *, 0x90);
        arg_sp10 = (s16) M2C_FIELD(self, s32 *, 0x94);
        arg_sp14 = (s16) M2C_FIELD(self, s32 *, 0x98);
        fn_800319F0((u32) (self + 0x90), (u32) (self + 0x94), (u32) (self + 0x110), M2C_BITWISE(f32, fn_8008DFAC(0x2CE, (s32) &arg_sp90, (s32) &arg_sp84, (s32) &arg_sp10, 0)), ((s32)0), ((s32)0), ((s32)0));
        temp_r28 = self + 0x40;
        fn_8015D1C4();
        temp_ret = fn_8015D484(M2C_FIELD(temp_r28, u32 *, 0x54), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_f1_2 = M2C_BITWISE(f32, fn_8015D2A4(M2C_FIELD(temp_r28, u32 *, 0x50), (u32) (u64) temp_ret, ((s32)0), M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        temp_r5 = M2C_FIELD(temp_r28, u32 *, 0x58);
        M2C_FIELD(temp_r28, u32 *, 0x58) = (u32) (temp_r5 + (0x20000 / (s32) lbl_80385AF4));
        fn_8015D660(M2C_FIELD(temp_r28, u32 *, 0x58), 0x20000U, temp_r5, temp_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015D25C(temp_r28);
        M2C_FIELD(self, f32 *, 0xE4) = (f32) M2C_FIELD(self, f32 *, 0x80);
        M2C_FIELD(self, f32 *, 0xE8) = (f32) M2C_FIELD(self, f32 *, 0x84);
        M2C_FIELD(self, f32 *, 0xEC) = (f32) M2C_FIELD(self, f32 *, 0x88);
        temp_f1_3 = M2C_BITWISE(f32, fn_80061F84((u32) &arg_sp40, (u32) &arg_sp30, (u32) &arg_sp7C, (u32) self, 0x30U, lbl_11_rodata_16F0, lbl_11_rodata_16F4 + M2C_BITWISE(f32, fn_80020510(((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0)));
        if ((temp_f1_3 > lbl_11_rodata_16D0) || ((s32) M2C_FIELD(self, s32 *, 0x10C) <= 0) || (((s32)0), ((M2C_FIELD(self, f32 *, 0x11C) == (f32) M2C_FIELD(temp_r31, s16 *, 2)) != 0))) {
            fn_8015E8DC(&arg_sp20, &arg_sp84, ((s32)0));
            temp_r3_2 = self + 0x80;
            fn_8015E874(temp_r3_2, temp_r3_2, &arg_sp20);
  temp_r4 = (u32) memset(&arg_sp50, 0, 0x2C);
             temp_r30 = M2C_FIELD(self, u16 *, 0x108);
            arg_sp78 = temp_r30;
            /* add `extern f32 fn_8001F194(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r3_3 = fn_8001F194((u32) temp_r30, temp_r4);
            arg_sp50 = self;
            arg_sp74 = 0x670;
            arg_sp70 = 1;
            arg_sp54 = M2C_FIELD(self, f32 *, 0x80);
            arg_sp58 = M2C_FIELD(self, f32 *, 0x84);
            arg_sp5C = M2C_FIELD(self, f32 *, 0x88);
            arg_sp78 = 4;
            temp_f2 = (f32) M2C_FIELD(temp_r3_3, s16 *, 6);
            arg_sp60 = temp_f2 / lbl_11_rodata_16D4;
            fn_800CDEF4(0U, (u32) temp_r30, 0x1EU, (u32) (self + 0x80), 0U, 1U, lbl_11_rodata_16F8, temp_f2, (f32) lbl_11_rodata_16E8, ((s32)0), ((s32)0));
            fn_80025264((u32) &arg_sp50, M2C_BITWISE(f32, fn_8009145C(0x81U, (u32) (self + 0x80), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_11_rodata_16FC, lbl_11_rodata_16D0)));
            fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
            return;
        }
        if (fn_80025264((u32) (self + 0xE0), temp_f1_3) != 0) {
            fn_8009145C(0x81U, (u32) (self + 0x80), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_11_rodata_16FC, lbl_11_rodata_16D0);
            fn_800CDEF4(0U, (u32) M2C_FIELD(self, u16 *, 0x108), 0x1EU, (u32) (self + 0x80), 0U, 1U, lbl_11_rodata_16F8, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
            return;
        }
        if (M2C_FIELD(self, f32 *, 0x84) < lbl_11_rodata_1700) {
            fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
        }
    }
}
