#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_11_38D38();
M2C_UNK fn_11_3A150(void *, M2C_UNK *);             /* extern */
M2C_UNK fn_11_3A398(void *, void *, f32, f32);      /* extern */
M2C_UNK fn_11_3C948(void *, void *, void *);        /* extern */
s16 *fn_11_AFE8(void *, void *, void *, void *, void *, void *, M2C_UNK *); /* extern */
u32 fn_11_B0D0(void *, void *, void *, void *, void *, void *); /* extern */
M2C_UNK fn_11_E468(void *);                         /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_A7C;
__declspec(section ".data") extern f32 lbl_11_rodata_A88;
__declspec(section ".data") extern const f32 lbl_11_rodata_A8C;
__declspec(section ".data") extern f32 lbl_11_rodata_A90;
__declspec(section ".data") extern f32 lbl_11_rodata_A94;
__declspec(section ".data") extern f32 lbl_11_rodata_A98;
__declspec(section ".data") extern f32 lbl_11_rodata_A9C;
extern M2C_UNK lbl_802A2B50;
extern f32 lbl_80385B08;

extern M2C_UNK arg_sp24;
void fn_11_E0EC(u8 *arg0, void *arg_sp0, M2C_UNK arg_sp10, M2C_UNK arg_sp20, M2C_UNK arg_sp30) {
    u16 s0;
    f32 temp_f1;
    s16 *temp_r3;
    s32 temp_r0;
    s32 temp_r0_2;

extern u8 sp[];
    u32 saved_reg_lr;
    u32 saved_reg_r31;
    M2C_FIELD(sp + (-0x60 - ((s32) sp & 0xF)), M2C_UNK *, 0) = (int) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    switch (temp_r0) {                              /* irregular */
    case 0:
        fn_11_3C948(arg0 + 0x160, arg0 + 0x16C, arg0 + 0x170);
        if ((lbl_11_rodata_A88 == M2C_FIELD(arg0, f32 *, 0x160)) && (lbl_11_rodata_A88 == M2C_FIELD(arg0, f32 *, 0x164)) && (lbl_11_rodata_A88 == M2C_FIELD(arg0, f32 *, 0x168))) {
            M2C_FIELD(arg0, f32 *, 0x160) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
            M2C_FIELD(arg0, f32 *, 0x164) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
            M2C_FIELD(arg0, f32 *, 0x168) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
        }
        M2C_FIELD(arg0, f32 *, 0x178) = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 4);
        M2C_FIELD(arg0, f32 *, 0x174) = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 3);
        temp_f1 = lbl_11_rodata_A8C * (lbl_80385B08 * fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 9));
        M2C_FIELD(arg0, s32 *, 0x1A8) = (s32) (temp_f1 / lbl_11_rodata_A90);
        M2C_FIELD(arg0, f32 *, 0x1B0) = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 6, &lbl_80385B08, temp_f1, lbl_11_rodata_A8C);
        if (lbl_11_rodata_A88 == M2C_FIELD(arg0, f32 *, 0x1B0)) {
            M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) lbl_11_rodata_A94;
        }
        M2C_FIELD(arg0, f32 *, 0x1AC) = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 7);
        if (lbl_11_rodata_A88 == M2C_FIELD(arg0, f32 *, 0x1AC)) {
            M2C_FIELD(arg0, f32 *, 0x1AC) = (f32) lbl_11_rodata_A7C;
        }
        M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
        break;
    case 1:
        if (fn_11_B0D0(arg0 + 0x11C, arg0 + 0x120, arg0 + 0x80, arg0 + 0x90, arg0 + 0x110, arg0 + 0x180) != 0U) {
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
        } else {
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0x118) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
            fn_8015E8A8(&arg_sp30, arg0 + 0x110, arg0 + 0x80);
            fn_8015E904(&arg_sp30, &arg_sp30);
            fn_11_3A150(arg0 + 0x90, &arg_sp30);
            fn_11_3A398(arg0 + 0x160, arg0 + 0x110, lbl_11_rodata_A98 * M2C_FIELD(arg0, f32 *, 0x16C), M2C_FIELD(arg0, f32 *, 0x170));
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
        }
        break;
    case 2:
        temp_r3 = fn_11_AFE8(arg0 + 0x11C, arg0 + 0x120, arg0 + 0x80, arg0 + 0x90, arg0 + 0x110, arg0 + 0x180, &arg_sp10);
        if ((temp_r3 != NULL) && ((s16) *temp_r3 == 0x14)) {
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) - 1);
        }
        /* fallthrough */
    case 3:
        if (fn_80126A4C(M2C_FIELD(arg0, f32 *, 0x16C), M2C_FIELD(arg0, f32 *, 0x170), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)) < 0) {
            M2C_FIELD(arg0, s32 *, 0x144) = 0;
        } else if ((s32) M2C_FIELD(arg0, s32 *, 0x144) == 0) {
            fn_11_3A398(arg0 + 0x160, arg0 + 0x110, M2C_FIELD(arg0, f32 *, 0x16C), M2C_FIELD(arg0, f32 *, 0x170));
            M2C_FIELD(arg0, s32 *, 0x144) = 1;
        }
        fn_8015E8A8(&arg_sp20, arg0 + 0x110, arg0 + 0x80);
        arg_sp24 = lbl_11_rodata_A88;
        if (M2C_BITWISE(f32, fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) < lbl_11_rodata_A9C) {
            fn_11_3A398(arg0 + 0x160, arg0 + 0x110, M2C_FIELD(arg0, f32 *, 0x16C), M2C_FIELD(arg0, f32 *, 0x170));
        }
        if ((u16) M2C_FIELD(arg0, u16 *, 0xE2) != 0) {
            fn_11_3A398(arg0 + 0x160, arg0 + 0x110, M2C_FIELD(arg0, f32 *, 0x16C), M2C_FIELD(arg0, f32 *, 0x170));
        }
        break;
    }
    fn_11_E468(arg0);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x128) != 0) {
        M2C_FIELD(arg0, s32 *, 0x128) = 0;
    }
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x124);
    if (temp_r0_2 != 0) {
        M2C_FIELD(arg0, s32 *, 0x128) = temp_r0_2;
        M2C_FIELD(arg0, s32 *, 0x124) = 0;
    }
}
