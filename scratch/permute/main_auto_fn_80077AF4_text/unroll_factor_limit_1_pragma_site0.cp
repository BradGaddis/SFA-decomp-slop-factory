#pragma ppc_unroll_factor_limit 1
#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001295C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80013454();
extern "C" M2C_UNK fn_800134B4();
extern "C" M2C_UNK fn_800139B8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800335CC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8005DF68(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 sp78;
extern "C" u32 sp74;
extern "C" u32 sp70;
extern "C" u32 sp80;
extern "C" u32 sp54;
extern "C" u32 sp50;
extern "C" u32 sp4C;

__declspec(section ".data") extern M2C_UNK lbl_8022BB20;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" u32 lbl_80385B14;

extern "C" u32 fn_80077AF4(u32 arg0, f32 farg0) {
    M2C_UNK sp58;
    M2C_UNK sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f0;
    f32 temp_f2;
    s32 temp_r4;
    u16 temp_r0;
    u32 temp_r5;
    u8 temp_r3;
    u8 *temp_r31;
    u32 phi_r7;
    u32 phi_f1;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x1FA);
    phi_f1 = (*( u32 *)(void *)&(farg0));
    if ((u32) lbl_80385B14 == (u32) (s8) temp_r3) {
        fn_800134B4();
        temp_r31 = (u8 *)&lbl_8022BB20 + 0x20;
        if (*(temp_r31 + ((s8) M2C_FIELD(arg0, u8 *, 0x200) * 0x24)) & 0x10) {
            fn_80013454();
            fn_80013454();
            sp28 = sp10;
            sp2C = sp14;
            sp30 = sp18;
            sp8 = M2C_FIELD(arg0, s16 *, 0x154) + M2C_FIELD(arg0, s16 *, 0x1E6);
            spC = 0;
            spA = M2C_FIELD(arg0, s16 *, 0x156) + M2C_FIELD(arg0, s16 *, 0x1E8);
            fn_8001295C((s32) &sp34, (s32) &sp8, 4);
            sp1C = sp4C;
            sp20 = sp50;
            sp24 = sp54;
            phi_f1 = (*( u32 *)(void *)&(sp50));
        } else {
            temp_f2 = M2C_FIELD(arg0, f32 *, 0x13C);
            sp10 = temp_f2;
            sp14 = sp80;
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x144);
            sp18 = temp_f0;
            sp28 = temp_f2;
            sp2C = sp80;
            sp30 = temp_f0;
            fn_800139B8((s32) &sp58, arg0 + 0x1E0, 4, 0);
            sp1C = sp70;
            sp20 = sp74;
            sp24 = sp78;
            phi_f1 = (*( u32 *)(void *)&(sp74));
        }
        if ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) < 0x13) {
            temp_r4 = (s8) M2C_FIELD(arg0, u8 *, 0x200) * 0x24;
            if (*(temp_r31 + temp_r4) & 1) {
                temp_r0 = M2C_FIELD(arg0, u16 *, 0x24E);
                if (temp_r0 < 0x3200U) {
                    phi_r7 = (u32) M2C_FIELD(((u8 *)&lbl_8022BB20 + temp_r4), u8 *, 0xA);
                } else if (temp_r0 < 0x6400U) {
                    phi_r7 = 1U;
                } else if (temp_r0 < -0x6A00U) {
                    phi_r7 = 2U;
                } else {
                    phi_r7 = 3U;
                }
            } else {
                phi_r7 = (u32) M2C_FIELD(((u8 *)&lbl_8022BB20 + temp_r4), u8 *, 0xA);
            }
            __m2c_bw2 = (fn_800335CC(arg0, arg0 + 0x368, (u32) &sp28, (u32) &sp1C, phi_r7));
            __m2c_bw1 = ((*( f32 *)(void *)&__m2c_bw2));
            return (*( u32 *)(void *)&__m2c_bw1);
        }
        /* Duplicate return node #18. Try simplifying control flow for better match */
        return phi_f1;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        temp_r5 = M2C_FIELD(arg0, u32 *, 0x104);
        if (temp_r5 != 0U) {
            sp28 = M2C_FIELD(arg0, f32 *, 0x80);
            sp2C = M2C_FIELD(arg0, f32 *, 0x84);
            sp30 = M2C_FIELD(arg0, f32 *, 0x88);
            __m2c_bw4 = (fn_8005DF68((u32) (s8) temp_r3, arg0 + 0x80, temp_r5 + 0xE0, arg0, 0U));
            __m2c_bw3 = ((*( f32 *)(void *)&__m2c_bw4));
            phi_f1 = (*( u32 *)(void *)&__m2c_bw3);
        }
    }
    return phi_f1;
}
