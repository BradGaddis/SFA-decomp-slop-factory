#include "types.h"

u64 fn_11_3607C(s32, s16, void *, void *, M2C_UNK); /* extern */
M2C_UNK fn_11_3C120(void *, s32);                   /* extern */
M2C_UNK fn_11_EFDC(void *);                         /* extern */
M2C_UNK fn_11_F298(void *);                         /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_A7C;
__declspec(section ".data") extern f32 lbl_11_rodata_A88;
__declspec(section ".data") extern f32 lbl_11_rodata_A8C;
__declspec(section ".data") extern f32 lbl_11_rodata_A90;
__declspec(section ".data") extern f32 lbl_11_rodata_AB8;
__declspec(section ".data") extern f32 lbl_11_rodata_ABC;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_11_E978(u8 arg0[0], void *arg_sp0, M2C_UNK arg_sp10, s32 arg_sp18, s32 arg_sp1C, s32 arg_sp20, M2C_UNK arg_sp30) {
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    s16 temp_r0_2;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s32 temp_r0;
    s32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_r4;
    void *temp_r30;
    u8 *temp_r31;
    void *temp_r3_4;
    void *temp_r3_5;

extern u8 sp[];
    u32 saved_reg_lr;
    u32 saved_reg_r31;
    u32 saved_reg_r30;
    u32 saved_reg_r29;
    M2C_FIELD(sp + (-0xA0 - ((s32) sp & 0xF)), M2C_UNK *, 0) = (int) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (int) ((void *) ((s32) saved_reg_r31));
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0xC) = (s32) saved_reg_r29;
    temp_r31 = (void *) (M2C_FIELD(arg0, void **, 0x10));
    temp_r30 = (void *) (M2C_FIELD(arg0, s32 *, 0x170) + (M2C_FIELD(arg0, s32 *, 0x100) << 6));
    fn_8001FDE0(arg0);
    if (((s16) M2C_FIELD(temp_r30, s16 *, 0x20) == (s32) M2C_FIELD(temp_r31, s32 *, 0x12C)) && ((s32) M2C_FIELD(temp_r30, s32 *, 0x2C) >= 0)) {
        fn_11_3C120(arg0, M2C_FIELD(temp_r31, s32 *, 0x100));
    }
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x34);
    switch (temp_r3) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        temp_f2 = M2C_FIELD(temp_r30, f32 *, 0x24);
        arg_sp18 = 0;
        arg_sp1C = 0;
        arg_sp20 = 0;
        if (lbl_11_rodata_A88 != temp_f2) {
            if (lbl_11_rodata_A88 > temp_f2) {
                temp_f3 = -M2C_FIELD(temp_r31, f32 *, 0x14C);
                if (temp_f3 > temp_f2) {
                    (&arg_sp18)[M2C_FIELD(temp_r30, s16 *, 0x22)] = (s32) ((lbl_11_rodata_A8C * temp_f3) / lbl_11_rodata_A90);
                } else {
                    (&arg_sp18)[M2C_FIELD(temp_r30, s16 *, 0x22)] = (s32) ((lbl_11_rodata_A8C * temp_f2) / lbl_11_rodata_A90);
                }
            } else {
                temp_f3_2 = M2C_FIELD(temp_r31, f32 *, 0x14C);
                if (temp_f3_2 < temp_f2) {
                    (&arg_sp18)[M2C_FIELD(temp_r30, s16 *, 0x22)] = (s32) ((lbl_11_rodata_A8C * temp_f3_2) / lbl_11_rodata_A90);
                } else {
                    (&arg_sp18)[M2C_FIELD(temp_r30, s16 *, 0x22)] = (s32) ((lbl_11_rodata_A8C * temp_f2) / lbl_11_rodata_A90);
                }
            }
        }
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) ((f32) arg_sp18 + ((f32) M2C_FIELD(temp_r31, s32 *, 0x90) + M2C_FIELD(temp_r30, f32 *, 0x10)));
        M2C_FIELD(arg0, s32 *, 0x94) = (s32) ((f32) arg_sp1C + ((f32) M2C_FIELD(temp_r31, s32 *, 0x94) + M2C_FIELD(temp_r30, f32 *, 0x14)));
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) ((f32) arg_sp20 + ((f32) M2C_FIELD(temp_r31, s32 *, 0x98) + M2C_FIELD(temp_r30, f32 *, 0x18)));
        fn_8015D1C4();
        temp_ret = fn_8015D484((u32) M2C_FIELD(temp_r31, s32 *, 0x94), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_8015D2A4((u32) M2C_FIELD(temp_r31, s32 *, 0x90), (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_8015EAE8(&arg_sp30, temp_r30);
        fn_8015E874(arg0 + 0x80, temp_r31 + 0x80, &arg_sp30);
        temp_r0 = M2C_FIELD(temp_r30, s32 *, 0x28);
        switch (temp_r0) {                          /* switch 2; irregular */
        case 1:                                     /* switch 2 */
            fn_11_F298(arg0);
            break;
        case 2:                                     /* switch 2 */
            fn_11_EFDC(arg0);
            break;
        }
        if ((u16) M2C_FIELD(arg0, u16 *, 0xE2) != 0) {
            temp_r3_2 = M2C_FIELD(temp_r30, s16 *, 0x20);
            if (temp_r3_2 == (s32) M2C_FIELD(temp_r31, s32 *, 0x12C)) {
                M2C_FIELD(temp_r31, u32 *, 0x124) = fn_801F6038((s32) temp_r3_2, M2C_ERROR(/* Read from unset register $r4 */));
            } else if (lbl_11_rodata_A88 == M2C_FIELD(temp_r30, f32 *, 0x1C)) {
                M2C_FIELD(arg0, s16 *, 0xDE) = (s16) M2C_FIELD(arg0, s16 *, 0xE0);
            } else {
                M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_11_rodata_A7C;
            }
            M2C_FIELD(arg0, u16 *, 0xE2) = 0U;
        }
        temp_ret_2 = fn_801F6038((s32) M2C_FIELD(temp_r30, s16 *, 0x20), M2C_ERROR(/* Read from unset register $r4 */));
        var_r4 = (u32) (u64) temp_ret_2;
        if ((s32) M2C_FIELD(temp_r31, s32 *, 0x128) == temp_ret_2) {
            M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_11_rodata_A7C;
        }
        if (((s16) M2C_FIELD(temp_r31, s16 *, 0xDE) <= 0) || ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0)) {
            temp_r3_3 = M2C_FIELD(temp_r30, s16 *, 0x20);
            if ((temp_r3_3 == (s32) M2C_FIELD(temp_r31, s32 *, 0x12C)) && ((M2C_FIELD(temp_r31, s32 *, 0x12C) = (s32) (temp_r3_3 + 1), temp_r0_2 = M2C_FIELD(arg0, s16 *, 0xF4), ((temp_r0_2 == 0x56) != 0)) || (temp_r0_2 == 0x57))) {
                fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x225U, (u32) (arg0 + 0x80), 0U, 0U, 1U, lbl_11_rodata_AB8);
                var_r4 = (u32) fn_11_3607C(M2C_FIELD(temp_r31, s32 *, 0x10), M2C_FIELD(temp_r31, s16 *, 0xF4), arg0 + 0x80, arg0 + 0x90, 0);
            }
            if ((s16) M2C_FIELD(arg0, s16 *, 0xF4) == 0x4B) {
                fn_80067A14((u32) M2C_FIELD(arg0, s16 *, 0xDC), var_r4, M2C_ERROR(/* Read from unset register $r5 */));
                M2C_FIELD(temp_r31, s32 *, 0x1DC) = (s32) (M2C_FIELD(temp_r31, s32 *, 0x1DC) + 1);
                M2C_FIELD(arg0, s32 *, 0x34) = 1;
                return;
            }
            fn_8015E8A8(&arg_sp30, arg0 + 0x80, temp_r31 + 0x80);
            fn_8015E904(&arg_sp30, &arg_sp30);
            fn_8015E8DC(arg0 + 0x130, &arg_sp30, (s32) &lbl_11_rodata_ABC);
            M2C_FIELD(arg0, s32 *, 0x120) = (s32) (fn_80015AB8(0) - 0x80);
            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
            return;
        }
        return;
    default:                                        /* switch 1 */
        M2C_FIELD(arg0, s32 *, 0x34) = (s32) (temp_r3 + 1);
        return;
    case 3:                                         /* switch 1 */
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        return;
    case 10:                                        /* switch 1 */
        temp_r3_4 = arg0 + 0x80;
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) - M2C_FIELD(arg0, s32 *, 0x120));
        fn_8015E874(temp_r3_4, temp_r3_4, arg0 + 0x130);
        temp_r3_5 = arg0 + 0x130;
        fn_8015E874(temp_r3_5, temp_r3_5, arg0 + 0x140);
        if ((s16) M2C_FIELD(temp_r31, s16 *, 0xDE) <= 0) {
            fn_80067A14((u32) M2C_FIELD(arg0, s16 *, 0xDC), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
            M2C_FIELD(arg0, s16 *, 0xDC) = -1;
        }
        M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x104) < lbl_11_rodata_A88) {
            M2C_FIELD(arg0, f32 *, 0x104) = (f32) lbl_11_rodata_A88;
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFE);
            M2C_FIELD(arg0, s32 *, 0x90) = (s32) ((f32) M2C_FIELD(temp_r31, s32 *, 0x90) + M2C_FIELD(temp_r30, f32 *, 0x10));
            M2C_FIELD(arg0, s32 *, 0x94) = (s32) ((f32) M2C_FIELD(temp_r31, s32 *, 0x94) + M2C_FIELD(temp_r30, f32 *, 0x14));
            M2C_FIELD(arg0, s32 *, 0x98) = (s32) ((f32) M2C_FIELD(temp_r31, s32 *, 0x98) + M2C_FIELD(temp_r30, f32 *, 0x18));
            fn_8015D1C4();
            temp_ret_3 = fn_8015D484((u32) M2C_FIELD(temp_r31, s32 *, 0x94), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            fn_8015D2A4((u32) M2C_FIELD(temp_r31, s32 *, 0x90), (u32) (u64) temp_ret_3, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret_3), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            fn_8015EAE8(&arg_sp30, temp_r30);
            fn_8015E874(arg0 + 0x80, temp_r31 + 0x80, &arg_sp30);
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
            return;
        }
        break;
    case 11:                                        /* switch 1 */
        if ((s16) M2C_FIELD(temp_r31, s16 *, 0xDE) <= 0) {
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        }
        break;
    }
}
