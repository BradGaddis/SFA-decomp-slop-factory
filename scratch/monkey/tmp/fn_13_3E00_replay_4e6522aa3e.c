#include "types.h"

extern f32 fn_13_2560();                /* extern */
__declspec(section ".data") extern M2C_UNK lbl_13_bss_450;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_240;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_248;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_250;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_2C8;
__declspec(section ".data") extern f32 lbl_13_rodata_358;
__declspec(section ".data") extern f32 lbl_13_rodata_35C;
__declspec(section ".data") extern f32 lbl_13_rodata_360;
__declspec(section ".data") extern f32 lbl_13_rodata_364;
__declspec(section ".data") extern f32 lbl_13_rodata_36C;
__declspec(section ".data") extern f32 lbl_13_rodata_370;
__declspec(section ".data") extern f32 lbl_13_rodata_374;
__declspec(section ".data") extern f32 lbl_13_rodata_384;
__declspec(section ".data") extern f32 lbl_13_rodata_388;
__declspec(section ".data") extern f32 lbl_13_rodata_398;
__declspec(section ".data") extern f32 lbl_13_rodata_3A0;
__declspec(section ".data") extern f32 lbl_13_rodata_3A4;
__declspec(section ".data") extern f32 lbl_13_rodata_3A8;
__declspec(section ".data") extern f32 lbl_13_rodata_3AC;
__declspec(section ".data") extern f32 lbl_13_rodata_3B0;
__declspec(section ".data") extern f32 lbl_13_rodata_3B4;
__declspec(section ".data") extern f32 lbl_13_rodata_3B8;
__declspec(section ".data") extern f32 lbl_13_rodata_3BC;
__declspec(section ".data") extern f32 lbl_13_rodata_3C0;
extern M2C_UNK lbl_802A3050;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AF4;
extern f32 lbl_80385AF8;
extern f32 lbl_80385B08;

void fn_13_3E00(u32 arg0) {
    u8 sp_frame[368] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x30))
#define arg_sp10 (*(s32 *)(sp_frame - 0x20))
#define arg_sp14 (*(s32 *)(sp_frame - 0x1C))
#define arg_sp18 (*(s32 *)(sp_frame - 0x18))
#define arg_sp1C (*(s32 *)(sp_frame - 0x14))
#define arg_sp20 (*(s32 *)(sp_frame - 0x10))
#define arg_sp24 (*(u16 *)(sp_frame - 0xC))
#define arg_sp28 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp30 (*(s32 *)(sp_frame + 0x0))
#define arg_sp34 (*(s32 *)(sp_frame + 0x4))
#define arg_sp38 (*(u32* *)(sp_frame + 0x8))
#define arg_sp3C (*(u32 *)(sp_frame + 0xC))
#define arg_sp40 (*(s32 *)(sp_frame + 0x10))
#define arg_sp44 (*(s32 *)(sp_frame + 0x14))
#define arg_sp48 (*(M2C_UNK *)(sp_frame + 0x18))
#define arg_sp50 (*(u32* *)(sp_frame + 0x20))
#define arg_sp54 (*(s32 *)(sp_frame + 0x24))
#define arg_sp58 (*(u32* *)(sp_frame + 0x28))
#define arg_sp5C (*(s32 *)(sp_frame + 0x2C))
#define arg_sp60 (*(u32* *)(sp_frame + 0x30))
#define arg_sp64 (*(s32 *)(sp_frame + 0x34))
#define arg_sp68 (*(M2C_UNK *)(sp_frame + 0x38))
#define arg_sp70 (*(s32 *)(sp_frame + 0x40))
#define arg_sp74 (*(s32 *)(sp_frame + 0x44))
#define arg_sp78 (*(s32 *)(sp_frame + 0x48))
#define arg_sp7C (*(s32 *)(sp_frame + 0x4C))
#define arg_sp80 (*(s32 *)(sp_frame + 0x50))
#define arg_sp84 (*(s32 *)(sp_frame + 0x54))
#define arg_sp88 (*(s32 *)(sp_frame + 0x58))
#define arg_sp8C (*(s32 *)(sp_frame + 0x5C))
#define arg_sp90 (*(M2C_UNK *)(sp_frame + 0x60))
#define arg_sp98 (*(s32 *)(sp_frame + 0x68))
#define arg_sp9C (*(s32 *)(sp_frame + 0x6C))
#define arg_spA0 (*(s32 *)(sp_frame + 0x70))
#define arg_spA4 (*(s32 *)(sp_frame + 0x74))
#define arg_spA8 (*(f32 *)(sp_frame + 0x78))
#define arg_spAC (*(f32 *)(sp_frame + 0x7C))
#define arg_spB0 (*(f32 *)(sp_frame + 0x80))
#define arg_spC0 (*(M2C_UNK *)(sp_frame + 0x90))
#define arg_spD0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spD4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spD8 (*(f32 *)(sp_frame + 0xA8))
#define arg_spE0 (*(f32 *)(sp_frame + 0xB0))
#define arg_spE4 (*(f32 *)(sp_frame + 0xB4))
#define arg_spE8 (*(f32 *)(sp_frame + 0xB8))
#define arg_spF0 (*(M2C_UNK *)(sp_frame + 0xC0))
#define arg_sp120 (*(M2C_UNK *)(sp_frame + 0xF0))
#define arg_sp124 (*(M2C_UNK *)(sp_frame + 0xF4))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    s16 temp_r5;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r29_2;
    s32 temp_r4;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    void **temp_r29;
    u32 *phi_r31;
    f32 phi_f1;
    u8 phi_r4;
    u8 phi_r4_2;
    u32 *phi_r5;
    s32 phi_r3;
    u8 *phi_r27;
    s32 phi_r29;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    phi_r31 = M2C_FIELD(&lbl_13_bss_450, u32 **, 0);
    if (((u32 *) M2C_FIELD(&lbl_13_bss_450, u32 **, 0) != NULL) && ((u32) *M2C_FIELD(&lbl_13_bss_450, u32 **, 0) == (u32) M2C_FIELD(&lbl_13_bss_450, u32 *, 4))) {

    } else {
        phi_r31 = NULL;
    }
    if (phi_r31 == NULL) {
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
        return;
    }
    fn_8001FDE0((void *) arg0);
    arg_spD0 = M2C_FIELD(arg0, f32 *, 0x160);
    arg_spD4 = M2C_FIELD(arg0, f32 *, 0x164);
    arg_spD8 = M2C_FIELD(arg0, f32 *, 0x168);
    fn_8015E8A8(&arg_spE0, phi_r31 + 0x80, arg0 + 0x110);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) M2C_FIELD(phi_r31, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) M2C_FIELD(phi_r31, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) M2C_FIELD(phi_r31, f32 *, 0x88);
    temp_f31 = lbl_13_rodata_3A0 / lbl_80385AF8;
    fn_8015E8A8(&arg_spA8, &arg_spE0, arg0 + 0x100);
    __m2c_bw1 = (fn_80020510(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */)));
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    phi_f1 = temp_f1;
    if (temp_f1 > temp_f31) {
        phi_f1 = temp_f31;
    }
    temp_f3 = arg_spA8 * phi_f1;
    arg_spA8 = temp_f3;
    arg_spAC *= phi_f1;
    arg_spB0 *= phi_f1;
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) (M2C_FIELD(arg0, f32 *, 0x100) + temp_f3);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) + arg_spAC);
    M2C_FIELD(arg0, f32 *, 0x108) = (f32) (M2C_FIELD(arg0, f32 *, 0x108) + arg_spB0);
    M2C_FIELD(arg0, f32 *, 0x160) = (f32) (M2C_FIELD(arg0, f32 *, 0x160) + M2C_FIELD(arg0, f32 *, 0x100));
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) (M2C_FIELD(arg0, f32 *, 0x164) + M2C_FIELD(arg0, f32 *, 0x104));
    M2C_FIELD(arg0, f32 *, 0x168) = (f32) (M2C_FIELD(arg0, f32 *, 0x168) + M2C_FIELD(arg0, f32 *, 0x108));
    fn_8015D214((s32) (phi_r31 + 0x40));
    fn_80030D10(&arg_spE0, (s32) M2C_FIELD(arg0, s16 *, 0x12C), (s32) M2C_FIELD(arg0, s16 *, 0x12E), M2C_ERROR(/* Read from unset register $r6 */));
    fn_8015EA1C(&arg_spE0, &arg_spE0, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    temp_f2 = arg_spE4;
    temp_f1_2 = arg_spE8;
    arg_spE0 -= M2C_FIELD(arg0, f32 *, 0x160);
    arg_spE4 = temp_f2 - M2C_FIELD(arg0, f32 *, 0x164);
    arg_spE8 = temp_f1_2 - M2C_FIELD(arg0, f32 *, 0x168);
    __m2c_bw2 = (fn_80020510(temp_f1_2, temp_f2));
    temp_f1_3 = (*( f32 *)(void *)&__m2c_bw2);
    if ((temp_f1_3 * lbl_13_rodata_3A4) > (M2C_FIELD(arg0, f32 *, 0x15C) * lbl_80385B08)) {

    }
    fn_8015E8DC(&arg_spE0, &arg_spE0, M2C_ERROR(/* Read from unset register $r5 */));
    M2C_FIELD(arg0, f32 *, 0x160) = (f32) (M2C_FIELD(arg0, f32 *, 0x160) + arg_spE0);
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) (M2C_FIELD(arg0, f32 *, 0x164) + arg_spE4);
    M2C_FIELD(arg0, f32 *, 0x168) = (f32) (M2C_FIELD(arg0, f32 *, 0x168) + arg_spE8);
    M2C_FIELD(arg0, s16 *, 0x134) = (s16) (M2C_FIELD(arg0, s16 *, 0x134) + M2C_FIELD(arg0, s16 *, 0x13A));
    M2C_FIELD(arg0, s16 *, 0x136) = (s16) (M2C_FIELD(arg0, s16 *, 0x136) + M2C_FIELD(arg0, s16 *, 0x13C));
    M2C_FIELD(arg0, s16 *, 0x138) = (s16) (M2C_FIELD(arg0, s16 *, 0x138) + M2C_FIELD(arg0, s16 *, 0x13E));
    arg_spE0 = M2C_FIELD(arg0, f32 *, 0x16C) * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x134));
    arg_spE4 = M2C_FIELD(arg0, f32 *, 0x16C) * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x136));
    arg_spE8 = M2C_FIELD(arg0, f32 *, 0x16C) * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x138));
    fn_8015E874(arg0 + 0x80, arg0 + 0x160, &arg_spE0);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 != 2) {
        switch (temp_r0) {                          /* switch 1; irregular */
        case 0:                                     /* switch 1 */
            if (temp_f1_3 < lbl_13_rodata_3A8) {
                M2C_FIELD(arg0, f32 *, 0x15C) = (f32) lbl_13_rodata_3AC;
                M2C_FIELD(arg0, u8 *, 0x174) = 1U;
                M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
            }
            goto block_73;
        case 1:                                     /* switch 1 */
            M2C_FIELD(arg0, f32 *, 0x154) = (f32) (M2C_FIELD(arg0, f32 *, 0x154) - lbl_80385B08);
            temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x1A0);
            if (temp_f3_2 > lbl_13_rodata_360) {
                M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) (temp_f3_2 - (lbl_80385B08 / lbl_13_rodata_384));
                if (M2C_FIELD(arg0, f32 *, 0x1A0) < lbl_13_rodata_360) {
                    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) lbl_13_rodata_360;
                }
                arg_sp98 = M2C_FIELD(arg0, s32 *, 0x188);
                arg_sp9C = M2C_FIELD(arg0, s32 *, 0x18C);
                fn_800D1780((u32) &arg_sp98, 0xFFU, 0xFFU, 0xFFU, (u32) (s32) (lbl_13_rodata_3B0 * M2C_FIELD(arg0, f32 *, 0x1A0)), 1U);
            }
            if ((s16) M2C_FIELD(arg0, s16 *, 0xF6) != 0x6D) {
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0x154) == lbl_13_rodata_388) {
                    if ((s8) M2C_FIELD(arg0, u8 *, 0x175) == 0) {
                        M2C_FIELD(arg0, u8 *, 0x175) = 1U;
                        arg_spA0 = 0;
                        arg_spA4 = -1;
                        fn_800D335C((u32) &arg_sp90, (u32) &arg_spA0, arg0, 0x24AU, arg0 + 0x178, 0U, 0U, 1U, (f32) M2C_FIELD((&lbl_802A3050 + (M2C_FIELD(arg0, s16 *, 0xF6) * 0x28)), s16 *, 0x24) / lbl_13_rodata_398);
                        arg_sp88 = arg_spA0;
                        arg_sp8C = arg_spA4;
                        fn_800D2EF8(&arg_sp88, arg0 + 0x40);
                        arg_sp80 = arg_spA0;
                        arg_sp84 = arg_spA4;
                        fn_800D32DC(&arg_sp80, 0, arg_spA0, M2C_ERROR(/* Read from unset register $r6 */));
                        arg_sp78 = arg_spA0;
                        arg_sp7C = arg_spA4;
                        fn_800D20C8(&arg_sp78, 1);
                    }
                    if ((s32) M2C_FIELD(arg0, s32 *, 0xA8) == 0x60A) {
                        M2C_FIELD(arg0, f32 *, 0x184) = (f32) (M2C_FIELD(arg0, f32 *, 0x184) - lbl_80385B08);
                        if (M2C_FIELD(arg0, f32 *, 0x184) < lbl_13_rodata_360) {
                            M2C_FIELD(arg0, f32 *, 0x184) = (f32) (M2C_FIELD(arg0, f32 *, 0x184) + (lbl_13_rodata_36C + ((lbl_13_rodata_370 * (f32) fn_801F9500()) / lbl_13_rodata_374)));
                            arg_sp38 = NULL;
                            arg_sp3C = -1U;
                            fn_800D335C((u32) &arg_sp48, (u32) &arg_sp38, arg0, 0x2A0U, arg0 + 0x178, 0U, 0U, 1U, lbl_13_rodata_35C);
                            phi_r4 = 0U;
                            if ((arg_sp38 != NULL) && ((u32) *arg_sp38 == arg_sp3C)) {
                                phi_r4 = 1U;
                            }
                            if (phi_r4 != 0) {
                                arg_sp50 = arg_sp38;
                                arg_sp54 = arg_sp3C;
                                fn_800D32DC(&arg_sp50, 1, (s32) &lbl_13_rodata_360, (s32) arg_sp38);
                                arg_sp58 = arg_sp38;
                                arg_sp5C = arg_sp3C;
                                fn_800D214C(&arg_sp58, 0);
                                arg_sp60 = arg_sp38;
                                arg_sp64 = arg_sp3C;
                                fn_800D2EF8(&arg_sp60, arg0 + 0x40);
                                arg_sp40 = M2C_FIELD(&lbl_13_rodata_248, s32 *, 0);
                                arg_sp44 = M2C_FIELD(&lbl_13_rodata_248, s32 *, 4);
                                M2C_STRUCT_COPY((s32) &arg_sp120 + 4, (s32) (&lbl_13_rodata_250 - 4) + 4, 0x78);
                                phi_r4_2 = 0U;
                                phi_r5 = arg_sp38;
                                if ((arg_sp38 != NULL) && ((u32) *arg_sp38 == arg_sp3C)) {
                                    phi_r4_2 = 1U;
                                }
                                if (phi_r4_2 != 0) {

                                } else {
                                    phi_r5 = NULL;
                                }
                                temp_r29 = M2C_FIELD(phi_r5, void ***, 0x1D8);
                                fn_800EFBD0(temp_r29, 3, (s32) phi_r5, M2C_FIELD(&lbl_13_rodata_248, s32 *, 4));
                                fn_800EFAA0((u32) temp_r29, 2U, (u32) &arg_sp40, (u32) &arg_sp124, M2C_ERROR(/* Read from unset register $r7 */));
                                fn_800EF830((u32) temp_r29, lbl_13_rodata_384, lbl_13_rodata_388);
                                M2C_FIELD(*temp_r29, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK), 0x1C)(temp_r29, 0x80, 0xA0, 0xFF, 0xFF);
                            }
                        }
                    }
                }
            }
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x154) == lbl_13_rodata_360) {
                fn_80015884(&arg_spC0, arg0 + 0x178, arg0 + 0x40);
                M2C_FIELD(arg0, f32 *, 0x154) = fn_13_2560(arg0, &arg_spC0, M2C_FIELD(arg0, s16 *, 0xF6));
                fn_800CF3D0(arg0, (u32) M2C_FIELD(arg0, s16 *, 0xF6), arg0 + 0x40, arg0 + 0x178, 1U, lbl_13_rodata_35C);
                M2C_FIELD(arg0, s16 *, 0x158) = (s16) (M2C_FIELD(arg0, s16 *, 0x158) - 1);
                if ((s16) M2C_FIELD(arg0, s16 *, 0x158) <= 0) {
                    M2C_FIELD(arg0, u8 *, 0x175) = 0U;
                    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
                }
            }
            temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x170);
            switch (temp_r0_2) {                    /* switch 2; irregular */
            case 2:                                 /* switch 2 */
                break;
            case 1:                                 /* switch 2 */
                temp_r3 = fn_80031934(M2C_FIELD(arg0, u32 *, 0x1E0), fn_80030E00((s32) &lbl_13_rodata_364), 0x1AEU, 0U);
                M2C_FIELD(arg0, u32 *, 0x1E0) = temp_r3;
                temp_r3_2 = fn_80031934(M2C_FIELD(arg0, u32 *, 0x1EC), fn_80030E00((s32) temp_r3), 0x1AEU, 0U);
                M2C_FIELD(arg0, u32 *, 0x1EC) = temp_r3_2;
                temp_r3_3 = fn_80031934(M2C_FIELD(arg0, u32 *, 0x1F8), fn_80030E00((s32) temp_r3_2), 0x1AEU, 0U);
                M2C_FIELD(arg0, u32 *, 0x1F8) = temp_r3_3;
                M2C_FIELD(arg0, u32 *, 0x204) = fn_80031934(M2C_FIELD(arg0, u32 *, 0x204), fn_80030E00((s32) temp_r3_3), 0x1AEU, 0U);
                M2C_FIELD(arg0, f32 *, 0x210) = fn_800317AC(0x1AE, (s32) &lbl_13_rodata_360, (s32) &lbl_13_rodata_35C, M2C_ERROR(/* Read from unset register $r6 */));
                break;
            }
            goto block_73;
        default:                                    /* switch 1 */
            temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x170);
            switch (temp_r0_3) {                    /* switch 3; irregular */
            case 2:                                 /* switch 3 */
                break;
            case 1:                                 /* switch 3 */
                phi_r3 = (s32) &lbl_13_rodata_2C8;
                phi_r27 = (void *) arg0;
                phi_r29 = 0;
                do {
                    temp_r3_4 = fn_80031934(M2C_FIELD(phi_r27, u32 *, 0x1E0), fn_80030E00(phi_r3), 0x1AEU, 0U);
                    temp_r29_2 = phi_r29 + 1;
                    M2C_FIELD(phi_r27, u32 *, 0x1E0) = temp_r3_4;
                    phi_r3 = (s32) temp_r3_4;
                    phi_r27 += 0xC;
                    phi_r29 = temp_r29_2;
                } while (temp_r29_2 < 4);
                M2C_FIELD(arg0, f32 *, 0x210) = fn_800317AC(0x1AE, (s32) &lbl_13_rodata_360, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                break;
            }
            temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x1A0);
            if (temp_f3_3 < lbl_13_rodata_35C) {
                M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) (temp_f3_3 + (lbl_80385B08 / lbl_13_rodata_384));
                if (M2C_FIELD(arg0, f32 *, 0x1A0) > lbl_13_rodata_35C) {
                    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) lbl_13_rodata_35C;
                }
                arg_sp70 = M2C_FIELD(arg0, s32 *, 0x188);
                arg_sp74 = M2C_FIELD(arg0, s32 *, 0x18C);
                fn_800D1780((u32) &arg_sp70, 0xFFU, 0xFFU, 0xFFU, (u32) (s32) (lbl_13_rodata_3B0 * M2C_FIELD(arg0, f32 *, 0x1A0)), -1U);
            }
            temp_r5 = M2C_FIELD(arg0, s16 *, 0x12E);
            if (temp_r5 < 0x3E00) {
                M2C_FIELD(arg0, s16 *, 0x12E) = (s16) (temp_r5 + (0xBB8 / (s32) lbl_80385AF4));
            }
            temp_f3_4 = M2C_FIELD(arg0, f32 *, 0x130);
            if (temp_f3_4 < lbl_13_rodata_3BC) {
                M2C_FIELD(arg0, f32 *, 0x130) = (f32) ((lbl_13_rodata_3C0 * lbl_80385B08) + temp_f3_4);
                if (M2C_FIELD(arg0, f32 *, 0x130) > lbl_13_rodata_398) {
                    M2C_FIELD(arg0, s32 *, 0x34) = 4;
                }
                goto block_73;
            }
            fn_8003CFD0((u32) &lbl_802B2900, arg0);
            return;
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x154) = (f32) (M2C_FIELD(arg0, f32 *, 0x154) - lbl_80385B08);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0x154) == lbl_13_rodata_360) {
            M2C_FIELD(arg0, f32 *, 0x15C) = (f32) lbl_13_rodata_3B4;
            arg_sp20 = M2C_FIELD(&lbl_13_rodata_240, s32 *, 0);
            arg_sp24 = M2C_FIELD(&lbl_13_rodata_240, u16 *, 4);
            fn_800D335C((u32) &arg_sp28, arg0 + 0x188, arg0, (u32) M2C_FIELD(arg0, s16 *, 0x190), arg0 + 0x194, (u32) &arg_sp20, 2U, 1U, lbl_13_rodata_3B8);
            arg_sp30 = M2C_FIELD(arg0, s32 *, 0x188);
            arg_sp34 = M2C_FIELD(arg0, s32 *, 0x18C);
            fn_800D2EF8(&arg_sp30, arg0 + 0x40);
            M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) lbl_13_rodata_35C;
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
        }
block_73:
        if ((s32) M2C_FIELD(arg0, s32 *, 0x170) != 2) {

        } else {
            M2C_FIELD(arg0, u32 *, 0x1EC) = (u32) (M2C_FIELD(arg0, u32 *, 0x1EC) + (0x8000 / (s32) lbl_80385AF4));
            fn_8015F068((s32) M2C_FIELD(arg0, u32 *, 0x1EC));
            M2C_FIELD(arg0, s32 *, 0x1D4) = (s32) (M2C_FIELD(arg0, s32 *, 0x1D4) + (0x5555 / (s32) lbl_80385AF4));
            M2C_FIELD(arg0, u32 *, 0x1E0) = (u32) (M2C_FIELD(arg0, u32 *, 0x1E0) - (0x5555 / (s32) lbl_80385AF4));
            M2C_FIELD(arg0, s32 *, 0x1D0) = (s32) (lbl_13_rodata_358 * fn_8015F068(M2C_FIELD(arg0, u32 *, 0x1EC) * 2));
            M2C_FIELD(arg0, s32 *, 0x1D8) = (s32) (M2C_FIELD(arg0, s32 *, 0x1D8) + (0x5555 / (s32) lbl_80385AF4));
            M2C_FIELD(arg0, s32 *, 0x1DC) = (s32) (lbl_13_rodata_358 * fn_8015F068(M2C_FIELD(arg0, u32 *, 0x1EC) * 2));
            M2C_FIELD(arg0, s32 *, 0x1E4) = (s32) (M2C_FIELD(arg0, s32 *, 0x1E4) + (0x5555 / (s32) lbl_80385AF4));
        }
        __m2c_bw3 = (fn_80065284(arg0 + 0x80, (u32) &arg_spF0, arg0, 1U, M2C_FIELD(arg0, f32 *, 0x9C)));
        if (((s8) M2C_FIELD(arg0, u8 *, 0x174) != 0) && ((*( f32 *)(void *)&__m2c_bw3) > lbl_13_rodata_360)) {
            M2C_FIELD(arg0, u16 *, 0xE2) = 1U;
            M2C_FIELD(arg0, s16 *, 0xDE) = 0;
        }
        M2C_FIELD(arg0, f32 *, 0x1A4) = fn_800317AC(0x1AE, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
        temp_f30 = M2C_FIELD(arg0, f32 *, 0x1A4);
        temp_f31_2 = lbl_13_rodata_35C - temp_f30;
        if (temp_f31_2 > lbl_13_rodata_360) {
            fn_8015E8A8(&arg_spD0, arg0 + 0x160, &arg_spD0);
            fn_800319F0((u32) &arg_sp1C, (u32) &arg_sp18, (u32) &arg_spD0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            arg_sp1C = (s32) ((f32) arg_sp1C * temp_f31_2);
            arg_sp18 = (s32) ((f32) arg_sp18 * temp_f31_2);
        } else {
            arg_sp1C = 0;
            arg_sp18 = 0;
        }
        if (temp_f30 > lbl_13_rodata_360) {
            fn_8015E8A8(&arg_spE0, phi_r31 + 0x80, arg0 + 0x160);
            fn_800319F0((u32) &arg_sp14, (u32) &arg_sp10, (u32) &arg_spE0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            arg_sp14 = (s32) ((f32) arg_sp14 * temp_f30);
            arg_sp10 = (s32) ((f32) arg_sp10 * temp_f30);
        } else {
            arg_sp14 = 0;
            arg_sp10 = 0;
        }
        temp_r4 = arg_sp1C + arg_sp14;
        arg_sp1C = temp_r4;
        arg_sp18 += arg_sp10;
        M2C_FIELD(arg0, s32 *, 0x90) = temp_r4;
        M2C_FIELD(arg0, s32 *, 0x94) = arg_sp18;
        if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
            fn_800D335C((u32) &arg_sp68, 0U, 0U, 0x230U, arg0 + 0x80, 0U, 0U, 1U, lbl_13_rodata_35C);
            fn_8009145C(0x38U, arg0 + 0x80, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_13_rodata_35C, lbl_13_rodata_360);
            fn_8003CFD0((u32) &lbl_802B2900, arg0);
            return;
        }
        if ((u16) M2C_FIELD(arg0, u16 *, 0xE2) != 0) {
            fn_8009145C(0x36U, arg0 + 0x80, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_13_rodata_35C, lbl_13_rodata_360);
            M2C_FIELD(arg0, u16 *, 0xE2) = 0U;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x34) < 4) {
            fn_800FE83C(0, 2, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
        }
    }
}