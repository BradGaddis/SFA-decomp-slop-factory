#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_11_35DFC(f32 *, s16);                    /* extern */
f32 fn_11_38D38(s32, M2C_UNK);                      /* extern */
s32 fn_11_3A0F0(f32 *, void *);                     /* extern */
s32 fn_11_416B8(s32, s32, s32);                     /* extern */
__declspec(section ".data") extern const f32 lbl_11_rodata_1658;
extern M2C_UNK lbl_802A2B50;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;

    extern M2C_UNK arg_sp28;
    extern M2C_UNK arg_sp24;
void fn_11_41168(u8 *arg0, void *arg_sp0, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp20) {
    f32 temp_f1;
    f32 var_f1;
    s16 temp_r3;
    s16 temp_r4;
    void *temp_r30;
    void *temp_r3_2;

    u8 *sp;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0x40 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    M2C_FIELD(arg0, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(arg0, s32 *, 0x94), M2C_FIELD(arg0, s32 *, 0x19C), lbl_80385AFC);
    arg_sp20 = M2C_FIELD(arg0, f32 *, 0x1C0) - M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp24 = M2C_FIELD(arg0, f32 *, 0x1C4) - M2C_FIELD(arg0, f32 *, 0x84);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x1C8);
    arg_sp28 = temp_f1 - M2C_FIELD(arg0, f32 *, 0x88);
    if (M2C_BITWISE(f32, fn_8015ECE4(temp_f1, ((s32)0), ((s32)0), ((s32)0))) < (M2C_FIELD(arg0, f32 *, 0x198) * lbl_80385B08)) {
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x1C0);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x1C4);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x1C8);
        temp_r4 = M2C_FIELD(arg0, s16 *, 0x1AE);
        if (temp_r4 != 0) {
            temp_r3 = M2C_FIELD(arg0, s16 *, 0x1B0);
            if (temp_r3 != temp_r4) {
                M2C_FIELD(arg0, s16 *, 0x1B0) = (s16) (temp_r3 + 1);
                temp_r30 = M2C_FIELD(arg0, void **, 0x108);
                fn_11_35DFC(&arg_sp10, M2C_FIELD(arg0, s16 *, 0x1B0));
                M2C_FIELD(arg0, f32 *, 0x1C0) = arg_sp10;
                M2C_FIELD(arg0, f32 *, 0x1C4) = arg_sp14;
                M2C_FIELD(arg0, f32 *, 0x1C8) = arg_sp18;
                M2C_FIELD(arg0, s32 *, 0x19C) = fn_11_3A0F0(&arg_sp10, arg0 + 0x80);
                var_f1 = M2C_FIELD(temp_r30, f32 *, 4);
                if (lbl_11_rodata_1658 == var_f1) {
                    var_f1 = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x104), 5);
                }
                if ((s16) M2C_FIELD(arg0, s16 *, 0x1B2) == 1) {
                    M2C_FIELD(arg0, f32 *, 0x194) = (f32) lbl_11_rodata_1658;
                    M2C_FIELD(arg0, f32 *, 0x198) = var_f1;
                } else {
                    M2C_FIELD(arg0, f32 *, 0x198) = var_f1;
                }
                M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
                M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
                M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
                return;
            }
        }
        if ((s16) M2C_FIELD(arg0, s16 *, 0x10E) != 0) {
            M2C_FIELD(arg0, s16 *, 0x10C) = 0;
            M2C_FIELD(arg0, void **, 0x108) = (void *) (M2C_FIELD(arg0, s32 *, 0x104) + (M2C_FIELD(arg0, s16 *, 0x10E) << 5));
            return;
        }
        M2C_FIELD(arg0, void **, 0x108) = NULL;
        return;
    }
    fn_8015E904(&arg_sp20, &arg_sp20);
    fn_8015E8DC(&arg_sp20, &arg_sp20, ((s32)0));
    temp_r3_2 = arg0 + 0x80;
    fn_8015E874(temp_r3_2, temp_r3_2, &arg_sp20);
}
