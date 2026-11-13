#include "types.h"

extern M2C_UNK fn_11_3E04C(); /* extern */
extern M2C_UNK fn_11_3E3D4();                              /* extern */
extern M2C_UNK fn_11_3E51C();                        /* extern */
extern M2C_UNK fn_11_3E554();                        /* extern */
extern M2C_UNK fn_80011C68();          /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_E90;
__declspec(section ".data") extern f32 lbl_11_rodata_E98;
__declspec(section ".data") extern f32 lbl_11_rodata_EA4;
__declspec(section ".data") extern f32 lbl_11_rodata_EB0;
__declspec(section ".data") extern f32 lbl_11_rodata_EE4;
__declspec(section ".data") extern f32 lbl_11_rodata_EE8;
__declspec(section ".data") extern f32 lbl_11_rodata_EEC;
__declspec(section ".data") extern f32 lbl_11_rodata_EF0;
__declspec(section ".data") extern f32 lbl_11_rodata_EF4;
__declspec(section ".data") extern f32 lbl_11_rodata_EF8;
__declspec(section ".data") extern f32 lbl_11_rodata_EFC;

void fn_11_190BC(u8 *arg0) {
    u8 sp_frame[964] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x60))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x50))
#define arg_sp50 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp80 (*(M2C_UNK *)(sp_frame + 0x20))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f30_4;
    f32 temp_f30_5;
    f32 temp_f30_6;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_ret;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_r4_5;
    u32 temp_r4_6;
    u32 temp_r4_7;
    u32 temp_r4_8;
    u32 temp_r4_9;
    u32 temp_ret_2;
    u8 *temp_r3;
    u8 *temp_r3_2;
    f32 phi_f31;
    f32 phi_f31_2;

    if (lbl_11_rodata_E90 != M2C_FIELD(arg0, f32 *, 0x124)) {
        fn_11_3E3D4();
    }
    if (M2C_FIELD(arg0, f32 *, 0x1A8) < lbl_11_rodata_E90) {
        fn_8015D214((s32) (arg0 + 0x40));
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x1A8);
        if (temp_f1 > lbl_11_rodata_E98) {
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (temp_f1 == lbl_11_rodata_E90) {
                temp_f29 = lbl_11_rodata_E90 - fn_8015F068((s32) (lbl_11_rodata_EEC * temp_f1));
                fn_8015D840((s32) &lbl_11_rodata_EE8, (s32) &lbl_11_rodata_E98, (s32) &lbl_11_rodata_E90);
                temp_ret = fn_8015F068((s32) (lbl_11_rodata_EF4 * M2C_FIELD(arg0, f32 *, 0x1A8)));
                temp_f1_2 = -temp_ret;
                temp_ret_2 = fn_8015D2A4((u32) (s32) (lbl_11_rodata_EF0 * temp_f1_2), (u32) (*( u64 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $r5 */), temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                fn_8015D8DC(temp_ret_2, (s32) (u32) (u64) temp_ret_2, M2C_ERROR(/* Read from unset register $r5 */));
            }
        }
        fn_8015D25C(&arg_sp10);
        fn_80011C68(&arg_sp50, &arg_sp10);
        temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x1A8);
        if ((temp_f1_3 > lbl_11_rodata_E98) && (M2C_ERROR(/* unknown instruction: cror eq, lt, eq */), ((temp_f1_3 == lbl_11_rodata_E90) != 0))) {
            temp_f31 = M2C_FIELD(arg0, f32 *, 0x124);
            fn_11_3E554(arg0);
            temp_r4 = (u32) (u64) fn_8001FD28(arg0);
            if (lbl_11_rodata_E90 == temp_f31) {
                fn_80162108();
            } else {
                fn_801621B0(0x635, (s32) temp_r4);
            }
            fn_8001FCF0(arg0);
            fn_11_3E51C(arg0);
        } else {
            fn_11_3E04C(arg0, M2C_FIELD(arg0, s16 *, 0xF4), 0, 0, 0, 0);
        }
        fn_80093594((s32) &arg_sp80, (s32) (arg0 + 0x2B4), (s32) (arg0 + 0x1DC), M2C_FIELD(arg0, void **, 0x1AC));
        fn_11_3E554(arg0);
        temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x124);
        if (lbl_11_rodata_E90 == temp_f1_4) {
            fn_80093448((void *)0x633, &arg_sp50, (s32) M2C_FIELD(arg0, s16 *, 0x1B4), &arg_sp80, M2C_FIELD(arg0, void **, 0x1D4));
        } else {
            fn_8009338C(0x633U, (u32) &arg_sp50, (u32) M2C_FIELD(arg0, s16 *, 0x1B4), (u32) &arg_sp80, (u32) M2C_FIELD(arg0, void **, 0x1D4), temp_f1_4);
        }
        fn_11_3E51C(arg0);
    }
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x1A8);
    if (temp_f2 > lbl_11_rodata_E98) {
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (temp_f2 == lbl_11_rodata_EB0) {
            fn_8015F068((s32) (lbl_11_rodata_EEC * (lbl_11_rodata_EA4 * temp_f2)));
        }
        fn_8015D214((s32) (arg0 + 0x40));
        fn_8015D8DC(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
        temp_f31_2 = M2C_FIELD(arg0, f32 *, 0x124);
        fn_11_3E554(arg0);
        temp_r4_2 = (u32) (u64) fn_8001FD28(arg0);
        if (lbl_11_rodata_E90 == temp_f31_2) {
            fn_80162108();
        } else {
            fn_801621B0(0x63A, (s32) temp_r4_2);
        }
        fn_8001FCF0(arg0);
        fn_11_3E51C(arg0);
    }
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015D840((s32) &lbl_11_rodata_EE8, (s32) &lbl_11_rodata_EE4, (s32) &lbl_11_rodata_E98);
    fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x1A4), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    phi_f31 = lbl_11_rodata_E98;
    if ((lbl_11_rodata_E98 == M2C_FIELD(arg0, f32 *, 0x140)) && ((u32) M2C_FIELD(arg0, u32 *, 0x104) == 6U)) {
        temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x1A8);
        if (temp_f1_5 < lbl_11_rodata_EB0) {

        } else {
            phi_f31 = fn_8015F068((s32) (lbl_11_rodata_EEC * (lbl_11_rodata_EA4 * (temp_f1_5 - lbl_11_rodata_EB0))));
        }
        fn_8015D214((s32) (arg0 + 0x40));
        fn_8015D840((s32) &lbl_11_rodata_EE8, (s32) &lbl_11_rodata_EE4, (s32) &lbl_11_rodata_EF8);
        fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x1A4), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        temp_f29_2 = (lbl_11_rodata_EFC * phi_f31) + lbl_11_rodata_E90;
        fn_8015D8DC((s32) &lbl_11_rodata_E90, (s32) &lbl_11_rodata_EFC, M2C_ERROR(/* Read from unset register $r5 */));
        temp_f30 = M2C_FIELD(arg0, f32 *, 0x124);
        fn_11_3E554(arg0);
        temp_r4_3 = (u32) (u64) fn_8001FD28(arg0);
        if (lbl_11_rodata_E90 == temp_f30) {
            fn_80162108();
        } else {
            fn_801621B0(0x636, (s32) temp_r4_3);
        }
        fn_8001FCF0(arg0);
        fn_11_3E51C(arg0);
        fn_8015D214((s32) (arg0 + 0x40));
        fn_8015D840((s32) &lbl_11_rodata_EE8, (s32) &lbl_11_rodata_EE4, M2C_ERROR(/* Read from unset register $r5 */));
        fn_8015D8DC((s32) &lbl_11_rodata_E90, (s32) (u32) (u64) fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x1A4), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)), M2C_ERROR(/* Read from unset register $r5 */));
        temp_f30_2 = M2C_FIELD(arg0, f32 *, 0x124);
        fn_11_3E554(arg0);
        temp_r4_4 = (u32) (u64) fn_8001FD28(arg0);
        if (lbl_11_rodata_E90 == temp_f30_2) {
            fn_80162108();
        } else {
            fn_801621B0(0x637, (s32) temp_r4_4);
        }
        fn_8001FCF0(arg0);
        fn_11_3E51C(arg0);
        if (phi_f31 < lbl_11_rodata_E90) {
            fn_8015D214((s32) (arg0 + 0x40));
            fn_8015D840((s32) &lbl_11_rodata_EE8, (s32) &lbl_11_rodata_EE4, (s32) &lbl_11_rodata_E98);
            fn_8015D8DC((s32) &lbl_11_rodata_E90, (s32) (u32) (u64) fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x1A4), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)), M2C_ERROR(/* Read from unset register $r5 */));
            temp_f30_3 = M2C_FIELD(arg0, f32 *, 0x124);
            fn_11_3E554(arg0);
            temp_r4_5 = (u32) (u64) fn_8001FD28(arg0);
            if (lbl_11_rodata_E90 == temp_f30_3) {
                fn_80162108();
            } else {
                fn_801621B0(0x638, (s32) temp_r4_5);
            }
            fn_8001FCF0(arg0);
            fn_11_3E51C(arg0);
        }
    } else {
        temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x1A8);
        phi_f31_2 = lbl_11_rodata_E98;
        if (temp_f1_6 > lbl_11_rodata_E98) {
            if (temp_f1_6 < lbl_11_rodata_EB0) {

            } else {
                /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
                phi_f31_2 = fn_8015F068((s32) (lbl_11_rodata_EEC * (lbl_11_rodata_EA4 * (temp_f1_6 - lbl_11_rodata_EB0))));
            }
            fn_8015D214((s32) (arg0 + 0x40));
            fn_8015D840((s32) &lbl_11_rodata_EE8, (s32) &lbl_11_rodata_EE4, (s32) &lbl_11_rodata_EF8);
            fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x1A4), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            temp_f29_3 = (lbl_11_rodata_EFC * phi_f31_2) + lbl_11_rodata_E90;
            fn_8015D8DC((s32) &lbl_11_rodata_E90, (s32) &lbl_11_rodata_EFC, M2C_ERROR(/* Read from unset register $r5 */));
            temp_f30_4 = M2C_FIELD(arg0, f32 *, 0x124);
            fn_11_3E554(arg0);
            temp_r4_6 = (u32) (u64) fn_8001FD28(arg0);
            if (lbl_11_rodata_E90 == temp_f30_4) {
                fn_80162108();
            } else {
                fn_801621B0(0x636, (s32) temp_r4_6);
            }
            fn_8001FCF0(arg0);
            fn_11_3E51C(arg0);
            fn_8015D214((s32) (arg0 + 0x40));
            fn_8015D840((s32) &lbl_11_rodata_EE8, (s32) &lbl_11_rodata_EE4, M2C_ERROR(/* Read from unset register $r5 */));
            fn_8015D8DC((s32) &lbl_11_rodata_E90, (s32) (u32) (u64) fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x1A4), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)), M2C_ERROR(/* Read from unset register $r5 */));
            temp_f30_5 = M2C_FIELD(arg0, f32 *, 0x124);
            fn_11_3E554(arg0);
            temp_r4_7 = (u32) (u64) fn_8001FD28(arg0);
            if (lbl_11_rodata_E90 == temp_f30_5) {
                fn_80162108();
            } else {
                fn_801621B0(0x637, (s32) temp_r4_7);
            }
            fn_8001FCF0(arg0);
            fn_11_3E51C(arg0);
            if (phi_f31_2 < lbl_11_rodata_E90) {
                fn_8015D214((s32) (arg0 + 0x40));
                fn_8015D840((s32) &lbl_11_rodata_EE8, (s32) &lbl_11_rodata_EE4, (s32) &lbl_11_rodata_E98);
                fn_8015D8DC((s32) &lbl_11_rodata_E90, (s32) (u32) (u64) fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x1A4), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)), M2C_ERROR(/* Read from unset register $r5 */));
                temp_f30_6 = M2C_FIELD(arg0, f32 *, 0x124);
                fn_11_3E554(arg0);
                temp_r4_8 = (u32) (u64) fn_8001FD28(arg0);
                if (lbl_11_rodata_E90 == temp_f30_6) {
                    fn_80162108();
                } else {
                    fn_801621B0(0x638, (s32) temp_r4_8);
                }
                fn_8001FCF0(arg0);
                fn_11_3E51C(arg0);
            }
        } else {
            temp_f31_3 = M2C_FIELD(arg0, f32 *, 0x124);
            fn_11_3E554(arg0);
            temp_r4_9 = (u32) (u64) fn_8001FD28(arg0);
            if (lbl_11_rodata_E90 == temp_f31_3) {
                fn_80162108();
            } else {
                fn_801621B0(0x634, (s32) temp_r4_9);
            }
            fn_8001FCF0(arg0);
            fn_11_3E51C(arg0);
        }
    }
    temp_r3 = M2C_FIELD(arg0, void **, 0x1A0);
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x1A0);
    M2C_FIELD(temp_r3_2, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0x90);
    M2C_FIELD(temp_r3_2, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s32 *, 0x94);
    M2C_FIELD(temp_r3_2, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x98);
}
