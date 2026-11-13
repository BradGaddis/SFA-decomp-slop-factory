#include "types.h"

f32 fn_11_35898(s16, void *, f32, f32);             /* extern */
M2C_UNK fn_11_35DFC(f32 *, s16);                    /* extern */
f32 fn_11_38D38(s32, M2C_UNK);                      /* extern */
s32 fn_11_3A0F0(f32 *, void *);                     /* extern */
M2C_UNK fn_11_3D478(s16, void *, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK fn_11_415E8(s32 *, void *, f32 *, f32, f32); /* extern */
s32 fn_11_416B8(s32, s32, s32);                     /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1658;
extern M2C_UNK lbl_802A2B50;
extern u32 lbl_80385AFC;
extern const f32 lbl_80385B08;
extern f32 lbl_80385D94;

    extern M2C_UNK arg_sp44;
    extern M2C_UNK arg_sp58;
    extern M2C_UNK arg_sp54;
    extern M2C_UNK arg_sp28;
    extern M2C_UNK arg_sp24;
    extern M2C_UNK arg_sp48;
void fn_11_40DE4(u8 * __restrict arg0, void * __restrict arg_sp0, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp20, s32 arg_sp30, s32 arg_sp38, f32 arg_sp40, f32 arg_sp50, M2C_UNK arg_sp60, f32 arg_sp68, f32 arg_sp6C, f32 arg_sp70, f32 arg_sp74, f32 arg_sp78, f32 arg_sp7C) {
    u8 *self = arg0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f31;
    f32 var_f1;
    s16 temp_r3_2;
    s16 temp_r4;
    s32 var_r31;
    void *temp_r31;
    void *temp_r3;

    u8 *sp;
    u32 saved_reg_r31;
    u32 saved_reg_r30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *((s32 *) &var_r31) = saved_reg_r31;
    *(sp + (-0xC0 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r30;
    M2C_FIELD(self, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(self, s32 *, 0x94), M2C_FIELD(self, s32 *, 0x19C), (s32) (((u32) lbl_80385AFC >> 0x1FU) + lbl_80385AFC) >> 1);
    fn_11_3D478(M2C_FIELD(self, s16 *, 0x102), self + 0x170, 0, 0, M2C_FIELD(self, f32 *, 0x198));
    if ((s16) M2C_FIELD(self, s16 *, 0x1B2) == 1) {
        temp_f31 = M2C_FIELD(self, f32 *, 0x84);
        M2C_FIELD(self, f32 *, 0x194) = fn_11_35898(M2C_FIELD(self, s16 *, 0x1AC), self + 0x80, M2C_FIELD(self, f32 *, 0x194), M2C_FIELD(self, f32 *, 0x198));
        M2C_FIELD(self, f32 *, 0x84) = temp_f31;
        M2C_FIELD(self, f32 *, 0x84) = (f32) (M2C_FIELD(self, f32 *, 0x84) + M2C_FIELD(self, f32 *, 0x1B8));
    } else {
        var_r31 = 0;
        arg_sp50 = M2C_FIELD(self, f32 *, 0x1C0) - M2C_FIELD(self, f32 *, 0x80);
        arg_sp54 = M2C_FIELD(self, f32 *, 0x1C4) - M2C_FIELD(self, f32 *, 0x84);
        temp_f2 = M2C_FIELD(self, f32 *, 0x1C8);
        temp_f1 = temp_f2 - M2C_FIELD(self, f32 *, 0x88);
        *((s32 *) &arg_sp54) = lbl_11_rodata_1658;
        *((s32 *) &arg_sp58) = temp_f1;
        if (M2C_BITWISE(f32, fn_8015ECE4(temp_f1, temp_f2, ((s32)0), ((s32)0))) < (M2C_FIELD(self, f32 *, 0x198) * lbl_80385B08)) {
            var_r31 = 1;
        } else {
            fn_8015E904(&arg_sp50, &arg_sp50);
            fn_8015E8DC(&arg_sp50, &arg_sp50, ((s32)0));
            temp_r3 = self + 0x80;
            fn_8015E874(temp_r3, temp_r3, &arg_sp50);
        }
    }
    M2C_FIELD(self, f32 *, 0x1B8) = (f32) -((M2C_FIELD(self, f32 *, 0x190) * lbl_80385B08) - M2C_FIELD(self, f32 *, 0x1B8));
    arg_sp40 = M2C_FIELD(self, f32 *, 0x80);
    arg_sp44 = M2C_FIELD(self, f32 *, 0x84);
    arg_sp48 = M2C_FIELD(self, f32 *, 0x88);
    if (lbl_80385D94 != M2C_BITWISE(f32, fn_80066520((u32) &arg_sp40, (u32) &arg_sp60, 0U, 0x7FFU, lbl_80385B08))) {
        M2C_FIELD(self, f32 *, 0x80) = arg_sp74;
        M2C_FIELD(self, f32 *, 0x84) = arg_sp78;
        M2C_FIELD(self, f32 *, 0x88) = arg_sp7C;
        M2C_FIELD(self, f32 *, 0x1B8) = (f32) lbl_11_rodata_1658;
        *((s32 *) &arg_sp20) = arg_sp68;
        *((s32 *) &arg_sp24) = arg_sp6C;
        arg_sp28 = arg_sp70;
        fn_11_415E8(&arg_sp30, self + 0x90, &arg_sp20, arg_sp6C, arg_sp68);
        M2C_FIELD(self, s32 *, 0x98) = fn_11_416B8(M2C_FIELD(self, s32 *, 0x98), arg_sp38, (s32) (lbl_80385AFC << 8) / 256);
        M2C_FIELD(self, s32 *, 0x90) = fn_11_416B8(M2C_FIELD(self, s32 *, 0x90), arg_sp30, (s32) (lbl_80385AFC << 8) / 256);
    }
    if ((var_r31 == 1) && ((s16) M2C_FIELD(self, s16 *, 0x1B2) != 1)) {
        temp_f1_2 = M2C_FIELD(self, f32 *, 0x84);
        M2C_FIELD(self, f32 *, 0x80) = (f32) M2C_FIELD(self, f32 *, 0x1C0);
        M2C_FIELD(self, f32 *, 0x84) = (f32) M2C_FIELD(self, f32 *, 0x1C4);
        M2C_FIELD(self, f32 *, 0x88) = (f32) M2C_FIELD(self, f32 *, 0x1C8);
        M2C_FIELD(self, f32 *, 0x84) = temp_f1_2;
        temp_r4 = M2C_FIELD(self, s16 *, 0x1AE);
        if (temp_r4 != 0) {
            temp_r3_2 = M2C_FIELD(self, s16 *, 0x1B0);
            if (temp_r3_2 != temp_r4) {
                M2C_FIELD(self, s16 *, 0x1B0) = (s16) (temp_r3_2 + 1);
                temp_r31 = M2C_FIELD(self, void **, 0x108);
                fn_11_35DFC(&arg_sp10, M2C_FIELD(self, s16 *, 0x1B0));
                M2C_FIELD(self, f32 *, 0x1C0) = arg_sp10;
                M2C_FIELD(self, f32 *, 0x1C4) = arg_sp14;
                M2C_FIELD(self, f32 *, 0x1C8) = arg_sp18;
                M2C_FIELD(self, s32 *, 0x19C) = fn_11_3A0F0(&arg_sp10, self + 0x80);
                var_f1 = M2C_FIELD(temp_r31, f32 *, 4);
                if (lbl_11_rodata_1658 == var_f1) {
                    var_f1 = fn_11_38D38(M2C_FIELD(self, s32 *, 0x104), 5);
                }
                if ((s16) M2C_FIELD(self, s16 *, 0x1B2) == 1) {
                    M2C_FIELD(self, f32 *, 0x194) = (f32) lbl_11_rodata_1658;
                    M2C_FIELD(self, f32 *, 0x198) = var_f1;
                } else {
                    M2C_FIELD(self, f32 *, 0x198) = var_f1;
                }
                M2C_FIELD(self, f32 *, 0x1B4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
                M2C_FIELD(self, f32 *, 0x1B8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
                M2C_FIELD(self, f32 *, 0x1BC) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
                return;
            }
        }
        if (M2C_FIELD(self, s16 *, 0x10E) != 0) {
            M2C_FIELD(self, s16 *, 0x10C) = 0;
            M2C_FIELD(self, void **, 0x108) = (void *) (M2C_FIELD(self, s32 *, 0x104) + (M2C_FIELD(self, s16 *, 0x10E) << 5));
            return;
        }
        M2C_FIELD(self, void **, 0x108) = NULL;
    }
}
