#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u32 fn_12_29DC8();            /* extern */
extern u32 fn_12_29FD0();            /* extern */
extern u32 fn_12_2A1EC();            /* extern */
extern M2C_UNK fn_80011CCC();                      /* extern */
extern void fn_12_20210();
extern void fn_12_268AC();
extern void fn_12_268B0();
extern void fn_12_269E8();
extern void fn_12_26A14();
__declspec(section ".data") extern s16 lbl_12_bss_2E0;
__declspec(section ".data") extern M2C_UNK lbl_12_bss_2E4;
__declspec(section ".data") extern M2C_UNK lbl_12_data_D68;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_C98;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_CA4;
__declspec(section ".data") extern f32 lbl_12_rodata_D58;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_F3C;
extern M2C_UNK lbl_802B2900;

u32 fn_12_2AA94(s32 arg0) {
    M2C_UNK sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    s16 temp_r27_2;
    s32 temp_r27;
    u32 temp_r3;
    u32 temp_ret;
    void *temp_r28;
    void *temp_r29;
    void *temp_r7;
    s16 phi_r29;
    u8 *phi_r28;
    s32 phi_r27;
    s16 phi_r28_2;
    s16 phi_r27_2;
    u8 *phi_r29_2;
    u32 b0;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x210;
        fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        fn_8001F4C0((void *) temp_r3, 0x4E20);
        M2C_FIELD(temp_r3, s16 *, 0x17A) = (s16) M2C_FIELD(temp_r3, s16 *, 0xDE);
        M2C_FIELD(temp_r3, s16 *, 0x17C) = (s16) (M2C_FIELD(temp_r3, s16 *, 0x17A) - 0x2328);
        M2C_FIELD(temp_r3, s16 *, 0xE4) = 0xB;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_12_rodata_F3C;
        temp_r28 = (u8 *)&lbl_12_data_D68 + 0x150;
        temp_r7 = (u8 *)&lbl_12_data_D68 + 0x15C;
        temp_r29 = (u8 *)&lbl_12_data_D68 + 0x168;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_26A14);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_12_269E8);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_12_268B0);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_12_268AC);
        M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_12_20210);
        M2C_FIELD(temp_r3, s16 *, 0xC8) = 0x20;
        M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) M2C_FIELD(&lbl_12_data_D68, f32 *, 0x150);
        M2C_FIELD(temp_r3, f32 *, 0x11C) = (f32) M2C_FIELD(temp_r28, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) M2C_FIELD(temp_r28, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) M2C_FIELD(&lbl_12_data_D68, f32 *, 0x15C);
        M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) M2C_FIELD(temp_r7, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x108) = (f32) M2C_FIELD(temp_r7, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x10C) = (f32) M2C_FIELD(&lbl_12_data_D68, f32 *, 0x150);
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) M2C_FIELD(temp_r28, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) M2C_FIELD(temp_r28, f32 *, 8);
        M2C_FIELD(temp_r3, s16 *, 0x130) = (s16) M2C_FIELD(&lbl_12_data_D68, s16 *, 0x168);
        M2C_FIELD(temp_r3, s16 *, 0x132) = (s16) M2C_FIELD(temp_r29, s16 *, 2);
        M2C_FIELD(temp_r3, s16 *, 0x134) = (s16) M2C_FIELD(temp_r29, s16 *, 4);
        M2C_FIELD(temp_r3, s16 *, 0x13C) = (s16) M2C_FIELD(&lbl_12_data_D68, s16 *, 0x168);
        M2C_FIELD(temp_r3, s16 *, 0x13E) = (s16) M2C_FIELD(temp_r29, s16 *, 2);
        M2C_FIELD(temp_r3, s16 *, 0x140) = (s16) M2C_FIELD(temp_r29, s16 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) lbl_12_rodata_D58;
        M2C_FIELD(temp_r3, f32 *, 0x128) = (f32) lbl_12_rodata_D58;
        M2C_FIELD(temp_r3, f32 *, 0x12C) = (f32) lbl_12_rodata_D58;
        M2C_FIELD(temp_r3, s16 *, 0x136) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x138) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x13A) = 0;
        fn_800139B8(temp_r3 + 0x144, temp_r3 + 0x130, 0, temp_r3 + 0x118);
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(temp_r3, f32 *, 0x118);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(temp_r3, f32 *, 0x11C);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(temp_r3, f32 *, 0x120);
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(temp_r3, s16 *, 0x130);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(temp_r3, s16 *, 0x132);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(temp_r3, s16 *, 0x134);
        fn_80011CCC(temp_r3 + 0x40, temp_r3 + 0x144);
        M2C_FIELD(temp_r3, s16 *, 0x174) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x176) = (s16) M2C_FIELD(temp_r3, s16 *, 0x174);
        M2C_FIELD(temp_r3, s16 *, 0x178) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x180) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x184) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x188) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x18C) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x190) = 0x25800;
        M2C_FIELD(temp_r3, s32 *, 0x194) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x17E) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x1A2) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x19C) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x19E) = 0;
        sp8 = 0;
        spA = 0;
        spC = 0;
        phi_r29 = 0x2000;
        phi_r28 = (void *) temp_r3;
        phi_r27 = 0;
loop_2:
        sp1C = M2C_FIELD(&lbl_12_rodata_C98, s32 *, 0);
        sp20 = M2C_FIELD(&lbl_12_rodata_C98, s32 *, 4);
        sp24 = M2C_FIELD(&lbl_12_rodata_C98, s32 *, 8);
        spC = phi_r29;
        fn_800139B8((s32) &sp34, (s32) &sp8, 0, 0);
        fn_80013454(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        M2C_FIELD(phi_r28, u32 *, 0x1A4) = fn_12_29FD0(temp_r3, &sp28, &sp8, phi_r28 + 0x1A4);
        if ((u32) M2C_FIELD(phi_r28, u32 *, 0x1A4) == 0U) {
            fn_8003CE84((u32) &lbl_802B2900, temp_r3);
            fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
            return 0U;
        }
        temp_r27 = phi_r27 + 1;
        phi_r29 += 0x4000;
        phi_r28 += 4;
        phi_r27 = temp_r27;
        if ((temp_r27 >= 4) != 0) {
            phi_r28_2 = 0;
            phi_r29_2 = (void *) temp_r3;
            phi_r27_2 = 0;
loop_6:
            sp10 = M2C_FIELD(&lbl_12_rodata_CA4, s32 *, 0);
            sp14 = M2C_FIELD(&lbl_12_rodata_CA4, s32 *, 4);
            sp18 = M2C_FIELD(&lbl_12_rodata_CA4, s32 *, 8);
            spC = phi_r28_2;
            fn_800139B8((s32) &sp34, (s32) &sp8, 0, 0);
            fn_80013454(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(phi_r29_2, u32 *, 0x1B4) = fn_12_29DC8(temp_r3, &sp28, &sp8, phi_r29_2 + 0x1B4);
            if ((u32) M2C_FIELD(phi_r29_2, u32 *, 0x1B4) == 0U) {
                fn_8003CE84((u32) &lbl_802B2900, temp_r3);
                fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
                return 0U;
            }
            temp_r27_2 = phi_r27_2 + 1;
            phi_r28_2 += 0x4000;
            phi_r29_2 += 4;
            phi_r27_2 = temp_r27_2;
            if ((temp_r27_2 >= 4) != 0) {
                sp8 = 0;
                spA = 0;
                sp28 = lbl_12_rodata_D58;
                sp2C = lbl_12_rodata_D58;
                sp30 = lbl_12_rodata_D58;
                spC = 0;
                M2C_FIELD(temp_r3, u32 *, 0x1C4) = fn_12_2A1EC(temp_r3, &sp28, &sp8, temp_r3 + 0x1C4);
                if ((u32) M2C_FIELD(temp_r3, u32 *, 0x1C4) == 0U) {
                    fn_8003CE84((u32) &lbl_802B2900, temp_r3);
                    fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
                    return 0U;
                }
                M2C_FIELD(temp_r3, s16 *, 0x1D0) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x1D2) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x1D4) = 0;
                M2C_FIELD(temp_r3, s8 *, 0x202) = 1;
                M2C_FIELD(temp_r3, s16 *, 0x1D6) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x1D8) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x1DA) = 0x2000;
                M2C_FIELD(temp_r3, s8 *, 0x203) = 1;
                M2C_FIELD(temp_r3, s16 *, 0x1DC) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x1DE) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x1E0) = 0x4000;
                M2C_FIELD(temp_r3, s8 *, 0x204) = 1;
                M2C_FIELD(temp_r3, s16 *, 0x1E2) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x1E4) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x1E6) = 0x6000;
                M2C_FIELD(temp_r3, s8 *, 0x205) = 1;
                M2C_FIELD(temp_r3, s16 *, 0x1E8) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x1EA) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x1EC) = -0x8000;
                M2C_FIELD(temp_r3, s8 *, 0x206) = 1;
                M2C_FIELD(temp_r3, s16 *, 0x1EE) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x1F0) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x1F2) = -0x6000;
                M2C_FIELD(temp_r3, s8 *, 0x207) = 1;
                M2C_FIELD(temp_r3, s16 *, 0x1F4) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x1F6) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x1F8) = -0x4000;
                M2C_FIELD(temp_r3, s8 *, 0x208) = 1;
                M2C_FIELD(temp_r3, s16 *, 0x1FA) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x1FC) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x1FE) = -0x2000;
                M2C_FIELD(temp_r3, s8 *, 0x209) = 1;
                M2C_FIELD(temp_r3, s16 *, 0x200) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x1A0) = 0;
                lbl_12_bss_2E0 = 0;
                M2C_FIELD(&lbl_12_bss_2E4, s8 *, 0) = 0;
                M2C_FIELD(&lbl_12_bss_2E4, s8 *, 1) = 0;
                M2C_FIELD(&lbl_12_bss_2E4, s8 *, 2) = 0;
                M2C_FIELD(&lbl_12_bss_2E4, s8 *, 3) = 0;
                M2C_FIELD(&lbl_12_bss_2E4, s8 *, 4) = 0;
                M2C_FIELD(&lbl_12_bss_2E4, s8 *, 5) = 0;
                fn_800FCD0C(0);
                goto block_12;
            }
            goto loop_6;
        }
        goto loop_2;
    }
block_12:
    return temp_r3;
}
