#include "types.h"

extern M2C_UNK fn_11_14B8(); /* extern */
extern M2C_UNK fn_11_3607C(); /* extern */
extern u16 fn_11_38B9C();                            /* extern */
extern f32 fn_11_38D38();            /* extern */
extern M2C_UNK fn_11_3A658();                           /* extern */
extern M2C_UNK fn_11_3B74C();                   /* extern */
extern s32 fn_11_3BD3C();                       /* extern */
extern M2C_UNK fn_11_3C120();                   /* extern */
extern M2C_UNK fn_11_3C948();         /* extern */
extern M2C_UNK fn_11_3C9B4();              /* extern */
extern s32 fn_11_3D880(); /* extern */
extern s16 fn_11_3D8E0();                            /* extern */
extern f32 fn_80020650();           /* extern */
extern f32 memset();              /* extern */
extern void fn_11_4028();
__declspec(section ".data") extern f32 lbl_11_rodata_4B8;
__declspec(section ".data") extern f32 lbl_11_rodata_4BC;
__declspec(section ".data") extern f32 lbl_11_rodata_4C0;
__declspec(section ".data") extern f32 lbl_11_rodata_4C4;
__declspec(section ".data") extern f32 lbl_11_rodata_4C8;
__declspec(section ".data") extern f32 lbl_11_rodata_4CC;
__declspec(section ".data") extern f32 lbl_11_rodata_4D0;
__declspec(section ".data") extern f32 lbl_11_rodata_4D4;
__declspec(section ".data") extern f32 lbl_11_rodata_4D8;
__declspec(section ".data") extern f32 lbl_11_rodata_4DC;
__declspec(section ".data") extern f32 lbl_11_rodata_4E0;
__declspec(section ".data") extern f32 lbl_11_rodata_4E4;
__declspec(section ".data") extern f32 lbl_11_rodata_4E8;
__declspec(section ".data") extern f32 lbl_11_rodata_4EC;
__declspec(section ".data") extern f32 lbl_11_rodata_4F0;
__declspec(section ".data") extern f32 lbl_11_rodata_4F4;
__declspec(section ".data") extern f32 lbl_11_rodata_4F8;
__declspec(section ".data") extern f32 lbl_11_rodata_4FC;
__declspec(section ".data") extern f32 lbl_11_rodata_500;
__declspec(section ".data") extern f32 lbl_11_rodata_504;
__declspec(section ".data") extern f32 lbl_11_rodata_508;
__declspec(section ".data") extern f32 lbl_11_rodata_50C;
__declspec(section ".data") extern f32 lbl_11_rodata_518;
__declspec(section ".data") extern f32 lbl_11_rodata_51C;
__declspec(section ".data") extern f32 lbl_11_rodata_520;
__declspec(section ".data") extern f32 lbl_11_rodata_524;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AE4;
extern f32 lbl_80385B08;

void fn_11_2D48(u8 *arg0) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    s32 __m2c_bw4;
    s32 __m2c_bw5;
    s32 __m2c_bw6;
    s32 __m2c_bw7;
    s32 __m2c_bw8;
    u8 sp_frame[160] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(void* *)(sp_frame + 0x30))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp94 (*(void* *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_sp9C (*(f32 *)(sp_frame + 0x7C))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spB4 (*(u8 *)(sp_frame + 0x94))
#define arg_spB8 (*(s32 *)(sp_frame + 0x98))
#define arg_spBC (*(u16 *)(sp_frame + 0x9C))

    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f30;
    f32 temp_f31;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r4_4;
    s32 *temp_r3;
    s32 temp_r29;
    s32 temp_r6;
    u32 *temp_r29_2;
    u32 *temp_r4;
    u32 *temp_r4_3;
    u8 temp_r3_2;
    u8 *temp_r4_2;
    u32 *phi_r4;
    u32 phi_r28;
    u32 phi_r29;
    f32 phi_f0;
    f32 phi_f30;
    f32 phi_f31;
    s32 phi_r4_2;
    s32 phi_r5;
    s32 phi_r29_2;
    u32 *phi_r4_3;
    f32 phi_f1;

    temp_r3 = fn_8001FF80();
    temp_r4 = M2C_FIELD(temp_r3, u32 **, 0xC);
    phi_r4 = temp_r4;
    phi_r29_2 = saved_reg_r29;
    if ((temp_r4 != NULL) && ((u32) *temp_r4 == (u32) M2C_FIELD(temp_r3, u32 *, 0x10))) {

    } else {
        phi_r4 = NULL;
    }
    phi_r28 = (u32) phi_r4;
    if ((phi_r4 != NULL) && ((u8) M2C_FIELD(phi_r4, u8 *, 4) != 6)) {
        phi_r28 = 0U;
    }
    if (phi_r28 == 0) {
        M2C_FIELD(arg0, s16 *, 0x190) = 0;
        temp_f31 = lbl_11_rodata_4B8;
        temp_f30 = lbl_11_rodata_4BC;
        memset(&arg_sp50, 0, 0xC);
        phi_f30 = temp_f30;
        phi_f31 = temp_f31;
        phi_r29_2 = 1;
    } else {
        fn_8015E8A8(&arg_sp50, temp_r3 + 0x14, arg0 + 0x80);
        __m2c_bw1 = (fn_80020510());
        temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
        phi_f31 = temp_f1;
        if (temp_f1 > lbl_11_rodata_4C4) {
            phi_f1 = fn_8015ECBC(&arg_sp50, arg0 + 0x140);
        } else {
            phi_f1 = lbl_11_rodata_4C0;
        }
        phi_f30 = phi_f1;
        if ((s16) M2C_FIELD(arg0, s16 *, 0x190) != 2) {
            fn_8015E8DC(&arg_sp40, temp_r3 + 0x20, (s32) &lbl_11_rodata_4C8);
            temp_f2 = arg_sp44;
            temp_f1_2 = arg_sp48;
            arg_sp40 += M2C_FIELD(temp_r3, f32 *, 0x14);
            arg_sp44 = temp_f2 + M2C_FIELD(temp_r3, f32 *, 0x18);
            arg_sp48 = temp_f1_2 + M2C_FIELD(temp_r3, f32 *, 0x1C);
            if (fn_80020650(&arg_sp40, arg0 + 0x80, temp_f1_2, temp_f2) < lbl_11_rodata_4CC) {
                M2C_FIELD(arg0, s16 *, 0x190) = 1;
            }
        }
    }
    if (phi_r28 != 0) {
        temp_f1_3 = M2C_FIELD(temp_r3, f32 *, 0x24);
        if ((temp_f1_3 > lbl_11_rodata_4D0) || (temp_f1_3 < lbl_11_rodata_4D4)) {
            phi_r29_2 = 1;
        } else {
            phi_r29_2 = 0;
        }
    }
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) M2C_FIELD(arg0, f32 *, 0x184);
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) M2C_FIELD(arg0, f32 *, 0x188);
    temp_r6 = M2C_FIELD(arg0, s32 *, 0x18C);
    M2C_FIELD(arg0, s16 *, 0x160) = (s16) temp_r6;
    M2C_FIELD(arg0, s32 *, 0x14C) = 0x3000;
    M2C_FIELD(arg0, s32 *, 0x150) = 0x200;
    M2C_FIELD(arg0, s32 *, 0x154) = 0x10;
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) (M2C_FIELD(arg0, f32 *, 0x180) - lbl_80385B08);
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x190);
    phi_r4_2 = 0x200;
    phi_r5 = 0x3000;
    switch (temp_r0) {                              /* switch 1 */
    default:                                        /* switch 1 */
        if (M2C_FIELD(arg0, f32 *, 0x180) <= lbl_11_rodata_4D8) {
            M2C_FIELD(arg0, f32 *, 0x180) = (f32) (lbl_11_rodata_4DC + ((f32) fn_800203E4(0xBB8) / lbl_11_rodata_4E0));
            temp_r29 = fn_800203E4(0x1000) * 0x10;
            M2C_FIELD(arg0, f32 *, 0x120) = (f32) (M2C_FIELD(arg0, f32 *, 0x20C) * fn_8015EFD0(temp_r29));
            M2C_FIELD(arg0, f32 *, 0x128) = (f32) (M2C_FIELD(arg0, f32 *, 0x20C) * fn_8015F068(temp_r29));
            M2C_FIELD(arg0, f32 *, 0x124) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) * ((f32) fn_800203E4(0x2710) / lbl_11_rodata_4E4));
            M2C_FIELD(arg0, f32 *, 0x120) = (f32) (M2C_FIELD(arg0, f32 *, 0x120) + M2C_FIELD(arg0, f32 *, 0x200));
            M2C_FIELD(arg0, f32 *, 0x124) = (f32) (M2C_FIELD(arg0, f32 *, 0x124) + M2C_FIELD(arg0, f32 *, 0x204));
            M2C_FIELD(arg0, f32 *, 0x128) = (f32) (M2C_FIELD(arg0, f32 *, 0x128) + M2C_FIELD(arg0, f32 *, 0x208));
        }
        if (phi_r28 != 0) {
            fn_8015E8A8(&arg_sp30, temp_r3 + 0x14, arg0 + 0x80);
            __m2c_bw2 = (fn_80020510());
            if (((*( f32 *)(void *)&__m2c_bw2) < M2C_FIELD(arg0, f32 *, 0x194)) && (fn_8015ECBC(&arg_sp30, arg0 + 0x140) >= M2C_FIELD(arg0, f32 *, 0x198))) {
                M2C_FIELD(arg0, s16 *, 0x190) = 3;
            }
        }
        break;
    case 5:                                         /* switch 1 */
        M2C_FIELD(arg0, f32 *, 0x180) = (f32) lbl_11_rodata_4C0;
        M2C_FIELD(arg0, f32 *, 0x120) = (f32) ((lbl_11_rodata_4E8 * M2C_FIELD(arg0, f32 *, 0x140)) + M2C_FIELD(arg0, f32 *, 0x80));
        M2C_FIELD(arg0, f32 *, 0x124) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0x128) = (f32) ((lbl_11_rodata_4E8 * M2C_FIELD(arg0, f32 *, 0x140)) + M2C_FIELD(arg0, f32 *, 0x88));
        M2C_FIELD(arg0, s16 *, 0x190) = 6;
        /* fallthrough */
    case 6:                                         /* switch 1 */
        if (M2C_FIELD(arg0, f32 *, 0x180) > lbl_11_rodata_4D8) {
            M2C_FIELD(arg0, s16 *, 0x190) = 0;
        }
        break;
    case 1:                                         /* switch 1 */
        M2C_FIELD(arg0, f32 *, 0x180) = (f32) lbl_11_rodata_4DC;
        if ((s8) M2C_FIELD(arg0, u8 *, 0x215) != 0) {
            temp_r29_2 = M2C_FIELD(arg0, u32 **, 0x220);
            phi_r29 = (u32) temp_r29_2;
            if ((temp_r29_2 != NULL) && ((u32) *temp_r29_2 == (u32) M2C_FIELD(arg0, u32 *, 0x224))) {

            } else {
                phi_r29 = 0U;
            }
            if (phi_r29 != 0) {
                fn_80045AA8(phi_r29, fn_800203E4(1));
            }
        }
        if (fn_800203E4(1) != 0) {
            phi_f0 = lbl_11_rodata_4EC;
        } else {
            phi_f0 = lbl_11_rodata_4F0;
        }
        M2C_FIELD(arg0, f32 *, 0x1E0) = phi_f0;
        M2C_FIELD(arg0, f32 *, 0x1E4) = (f32) lbl_11_rodata_4F4;
        M2C_FIELD(arg0, f32 *, 0x1E8) = (f32) lbl_11_rodata_4D8;
        M2C_FIELD(arg0, s16 *, 0x190) = 2;
        /* fallthrough */
    case 2:                                         /* switch 1 */
        M2C_FIELD(arg0, s32 *, 0x14C) = 0x4000;
        M2C_FIELD(arg0, s32 *, 0x150) = 0x400;
        M2C_FIELD(arg0, s16 *, 0x160) = 0x1AE;
        if (M2C_FIELD(arg0, f32 *, 0x180) > lbl_11_rodata_4D8) {
            fn_8015D1C4();
            fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94));
            fn_8015EAE8(arg0 + 0x120, arg0 + 0x1E0);
            M2C_FIELD(arg0, f32 *, 0x120) = (f32) (M2C_FIELD(arg0, f32 *, 0x120) + M2C_FIELD(arg0, f32 *, 0x80));
            M2C_FIELD(arg0, f32 *, 0x124) = (f32) (M2C_FIELD(arg0, f32 *, 0x124) + M2C_FIELD(arg0, f32 *, 0x84));
            M2C_FIELD(arg0, f32 *, 0x128) = (f32) (M2C_FIELD(arg0, f32 *, 0x128) + M2C_FIELD(arg0, f32 *, 0x88));
        } else {
            M2C_FIELD(arg0, s16 *, 0x190) = 0;
        }
        break;
    case 7:                                         /* switch 1 */
        M2C_FIELD(arg0, s16 *, 0x190) = 8;
        break;
    case 3:                                         /* switch 1 */
        M2C_FIELD(arg0, f32 *, 0x1F0) = (f32) lbl_11_rodata_4E8;
        M2C_FIELD(arg0, f32 *, 0x180) = (f32) M2C_FIELD(arg0, f32 *, 0x1EC);
        M2C_FIELD(arg0, f32 *, 0x17C) = (f32) lbl_11_rodata_4F8;
        M2C_FIELD(arg0, s16 *, 0x190) = 4;
        M2C_FIELD(arg0, s16 *, 0x23E) = 1;
        M2C_FIELD(&lbl_802A2B60, u8 *, 0x44) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x44) + 1);
        phi_r4_2 = (s32) &lbl_802A2B60;
        phi_r5 = 4;
        /* fallthrough */
    case 4:                                         /* switch 1 */
        temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x1F0);
        if (temp_f2_2 > lbl_11_rodata_4F4) {
            M2C_FIELD(arg0, f32 *, 0x1F0) = (f32) -((lbl_80385B08 * lbl_11_rodata_4FC) - temp_f2_2);
            phi_r4_2 = (s32) &lbl_80385B08;
        }
        M2C_FIELD(arg0, s32 *, 0x14C) = 0x4000;
        M2C_FIELD(arg0, s32 *, 0x150) = 0x400;
        M2C_FIELD(arg0, s16 *, 0x160) = 0x1AE;
        if (phi_f30 > lbl_11_rodata_4D8) {
            temp_f2_3 = (lbl_11_rodata_4F8 * (phi_f31 - M2C_FIELD(arg0, f32 *, 0x1F0))) + M2C_FIELD(temp_r3, f32 *, 0x2C);
            if (temp_f2_3 > M2C_FIELD(arg0, f32 *, 0x184)) {

            } else if (temp_f2_3 < M2C_FIELD(arg0, f32 *, 0x188)) {

            }
            M2C_FIELD(arg0, f32 *, 0x130) = fn_800317AC(0x1AE, phi_r4_2, phi_r5, temp_r6);
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x130);
            M2C_FIELD(arg0, f32 *, 0x138) = temp_f0;
            M2C_FIELD(arg0, f32 *, 0x134) = temp_f0;
        } else {
            M2C_FIELD(arg0, f32 *, 0x134) = (f32) M2C_FIELD(arg0, f32 *, 0x184);
            M2C_FIELD(arg0, f32 *, 0x138) = (f32) M2C_FIELD(arg0, f32 *, 0x188);
        }
        M2C_FIELD(arg0, f32 *, 0x120) = (f32) M2C_FIELD(temp_r3, f32 *, 0x14);
        M2C_FIELD(arg0, f32 *, 0x124) = (f32) M2C_FIELD(temp_r3, f32 *, 0x18);
        M2C_FIELD(arg0, f32 *, 0x128) = (f32) M2C_FIELD(temp_r3, f32 *, 0x1C);
        if (phi_r29_2 != 0) {
            M2C_FIELD(arg0, f32 *, 0x124) = (f32) M2C_FIELD(arg0, u32 *, 0x94);
            M2C_FIELD(arg0, s16 *, 0x190) = 5;
        }
        M2C_FIELD(arg0, f32 *, 0x218) = (f32) (M2C_FIELD(arg0, f32 *, 0x218) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x218) <= lbl_11_rodata_4D8) {
            temp_f1_4 = memset(&arg_sp94, 0, 0x2C);
            arg_spB4 = 1;
            arg_sp94 = arg0;
            arg_spA4 = lbl_11_rodata_4C8;
            arg_sp98 = M2C_FIELD(arg0, f32 *, 0x80);
            arg_sp9C = M2C_FIELD(arg0, f32 *, 0x84);
            arg_spA0 = M2C_FIELD(arg0, f32 *, 0x88);
            arg_spB8 = 0x100;
            arg_spBC = 0;
            arg_spBC = 5;
            if (fn_8002516C((u32) &arg_sp94, temp_f1_4) != 0) {
                M2C_FIELD(arg0, s16 *, 0x190) = 5;
                M2C_FIELD(arg0, s16 *, 0x190) = 1;
            }
            M2C_FIELD(arg0, f32 *, 0x218) = (f32) (lbl_11_rodata_4DC + ((f32) fn_800203E4(0x1F4) / lbl_11_rodata_500));
        }
        if (phi_f30 < lbl_11_rodata_4FC) {
            M2C_FIELD(arg0, f32 *, 0x17C) = (f32) (M2C_FIELD(arg0, f32 *, 0x17C) - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x17C) <= lbl_11_rodata_4D8) {
                M2C_FIELD(arg0, s16 *, 0x190) = 5;
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0x17C) = (f32) lbl_11_rodata_4F8;
        }
        break;
    }
    if (((s16) M2C_FIELD(arg0, s16 *, 0x190) != 4) && ((s16) M2C_FIELD(arg0, s16 *, 0x23E) != 0)) {
        M2C_FIELD(arg0, s16 *, 0x23E) = 0;
        M2C_FIELD(&lbl_802A2B60, u8 *, 0x44) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x44) - 1);
    }
    if (phi_r28 != 0) {
        temp_r3_2 = M2C_FIELD(arg0, u8 *, 0x215);
        if ((s8) temp_r3_2 != 0) {
            temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x192);
            switch (temp_r0_2) {                    /* switch 2; irregular */
            case 0:                                 /* switch 2 */
                if (((s8) temp_r3_2 != 0) && (phi_f30 > M2C_FIELD(arg0, f32 *, 0x1A4))) {
                    M2C_FIELD(arg0, s16 *, 0x192) = 2;
                } else {
                    M2C_FIELD(arg0, s16 *, 0x192) = 1;
                    M2C_FIELD(arg0, s16 *, 0x1C0) = 3;
                }
                break;
            case 1:                                 /* switch 2 */
                M2C_FIELD(arg0, f32 *, 0x19C) = (f32) (M2C_FIELD(arg0, f32 *, 0x19C) - lbl_80385B08);
                if (M2C_FIELD(arg0, f32 *, 0x19C) <= lbl_11_rodata_4D8) {
                    if ((phi_f30 > M2C_FIELD(arg0, f32 *, 0x1A8)) && (phi_f31 < M2C_FIELD(arg0, f32 *, 0x1AC))) {
                        fn_800261E4((u32) arg0, (u32) (arg0 + 0x80), phi_r28, (u32) M2C_FIELD(arg0, s16 *, 0xF6));
                        fn_800208A0((s32) arg0, (s32) &arg_sp20, (s32) M2C_FIELD(arg0, s16 *, 0xF6));
                        fn_800CF3D0((u32) arg0, (u32) M2C_FIELD(arg0, s16 *, 0xF6), (u32) (arg0 + 0x40), (u32) &arg_sp20, 1U, lbl_11_rodata_4C0);
                        M2C_FIELD(arg0, f32 *, 0x19C) = (f32) M2C_FIELD(arg0, f32 *, 0x1A0);
                    }
                    M2C_FIELD(arg0, s16 *, 0x1C0) = (s16) (M2C_FIELD(arg0, s16 *, 0x1C0) - 1);
                    if ((s16) M2C_FIELD(arg0, s16 *, 0x1C0) <= 0) {
                        M2C_FIELD(arg0, s16 *, 0x192) = 0;
                    }
                }
                break;
            case 2:                                 /* switch 2 */
                M2C_FIELD(arg0, s16 *, 0x192) = 3;
                fn_8001F520((s32) arg0, 0);
                M2C_FIELD(arg0, s16 *, 0x23C) = (s16) M2C_ERROR(/* Read from unset register $r3 */);
                M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_11_rodata_4D8;
                /* fallthrough */
            case 3:                                 /* switch 2 */
                M2C_FIELD(arg0, s16 *, 0x192) = 4;
                if ((phi_f30 > M2C_FIELD(arg0, f32 *, 0x1B0)) && (phi_f31 < M2C_FIELD(arg0, f32 *, 0x1B4))) {
                    M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) (M2C_FIELD(arg0, f32 *, 0x1BC) + lbl_80385B08);
                    if (M2C_FIELD(arg0, f32 *, 0x1BC) > M2C_FIELD(arg0, f32 *, 0x1B8)) {
                        fn_80026DFC((s32) arg0, (s32) (arg0 + 0x80), (s32) (arg0 + 0x140), (s32) M2C_FIELD(arg0, s16 *, 0xFA), (s32) phi_r28);
                    } else {
                        M2C_FIELD(arg0, s16 *, 0x192) = 3;
                    }
                }
                break;
            case 4:                                 /* switch 2 */
                if ((s16) M2C_FIELD(arg0, s16 *, 0x23C) >= 0) {
                    fn_8001F500();
                    M2C_FIELD(arg0, s16 *, 0x23C) = -1;
                }
                M2C_FIELD(arg0, s16 *, 0x192) = 0;
                break;
            }
        } else {
            fn_8003B274(1);
            fn_8003B208(0xFF, 0xFF, 0xFF);
            fn_8003B25C(0x14, 0xA);
            M2C_FIELD(arg0, f32 *, 0x19C) = (f32) (M2C_FIELD(arg0, f32 *, 0x19C) - lbl_80385B08);
            if ((M2C_FIELD(arg0, f32 *, 0x19C) <= lbl_11_rodata_4D8) && (phi_f30 > lbl_11_rodata_504) && (phi_f31 < lbl_11_rodata_508)) {
                temp_f2_4 = (lbl_11_rodata_500 * ((lbl_11_rodata_4C0 - fn_8015ECBC(arg0 + 0x140, &arg_sp50)) * lbl_11_rodata_4FC)) + lbl_11_rodata_4EC;
                if ((M2C_FIELD(arg0, f32 *, 0x1D0) > lbl_11_rodata_4D8) && (phi_f31 > (temp_f2_4 - lbl_11_rodata_4F4))) {
                    fn_11_14B8(arg0, arg0 + 0x80, arg0 + 0x140, phi_r28, M2C_FIELD(arg0, s16 *, 0xF8));
                    M2C_FIELD(arg0, f32 *, 0x19C) = (f32) M2C_FIELD(arg0, f32 *, 0x1D0);
                } else {
                    fn_800261E4((u32) arg0, (u32) (arg0 + 0x80), phi_r28, (u32) M2C_FIELD(arg0, s16 *, 0xF6));
                    fn_800CF3D0((u32) arg0, (u32) M2C_FIELD(arg0, s16 *, 0xF6), (u32) (arg0 + 0x40), (u32) &lbl_802A2B50, 1U, lbl_11_rodata_4C0);
                    M2C_FIELD(arg0, f32 *, 0x19C) = (f32) M2C_FIELD(arg0, f32 *, 0x1A0);
                }
            }
        }
    }
    temp_r4_2 = arg0 + 0x120;
    fn_800208FC((u32) arg0, (u32) temp_r4_2, (u32) temp_r4_2, (u32) &arg_sp10);
    fn_8001F770((u32) arg0);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x215) != 0) {
        temp_r4_3 = M2C_FIELD(arg0, u32 **, 0x220);
        phi_r4_3 = temp_r4_3;
        if ((temp_r4_3 != NULL) && ((u32) *temp_r4_3 == (u32) M2C_FIELD(arg0, u32 *, 0x224))) {

        } else {
            phi_r4_3 = NULL;
        }
        if (phi_r4_3 != NULL) {
            M2C_FIELD(phi_r4_3, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
            M2C_FIELD(phi_r4_3, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
            M2C_FIELD(phi_r4_3, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
            M2C_FIELD(phi_r4_3, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0x90);
            M2C_FIELD(phi_r4_3, u32 *, 0x94) = (u32) M2C_FIELD(arg0, u32 *, 0x94);
            M2C_FIELD(phi_r4_3, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x98);
        }
    }
    __m2c_bw3 = (fn_80061F84((u32) (arg0 + 0x80), (u32) (arg0 + 0x140), (u32) &arg_sp60, phi_r28, 0x10U, lbl_11_rodata_50C, lbl_11_rodata_4EC));
    if (((s16) M2C_FIELD(arg0, s16 *, 0x190) != 2) && ((u32) (lbl_80385AE4 & 3) == (u32) (M2C_FIELD(arg0, s32 *, 0) & 3)) && ((*( f32 *)(void *)&__m2c_bw3) >= lbl_11_rodata_4D8)) {
        M2C_FIELD(arg0, s16 *, 0x190) = 1;
    }
    if ((phi_r28 != 0) && (phi_f31 < lbl_11_rodata_50C)) {
        fn_8001F548((u32) arg0, 0U);
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 0xE2) != 0) {
        M2C_FIELD(arg0, f32 *, 0x178) = (f32) lbl_11_rodata_4FC;
        M2C_FIELD(arg0, u16 *, 0xE2) = 0U;
        if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
            if ((s16) M2C_FIELD(arg0, s16 *, 0x23E) != 0) {
                M2C_FIELD(&lbl_802A2B60, u8 *, 0x44) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x44) - 1);
            }
            fn_11_3607C(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg0, s16 *, 0xF4), arg0 + 0x80, arg0 + 0x90, 0);
            fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x108));
            fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
            return;
        }
        fn_8009145C(0x36U, (u32) (arg0 + 0x80), 0U, 0U, lbl_11_rodata_4C0, lbl_11_rodata_4D8);
        if ((s16) M2C_FIELD(arg0, s16 *, 0x190) != 2) {
            M2C_FIELD(arg0, s16 *, 0x190) = 1;
        }
        goto block_126;
    }
block_126:
    if (fn_11_3BD3C(arg0, M2C_FIELD(arg0, s32 *, 0x108)) < 0) {
        if ((s16) M2C_FIELD(arg0, s16 *, 0x23E) != 0) {
            M2C_FIELD(&lbl_802A2B60, u8 *, 0x44) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x44) - 1);
        }
        fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x108));
        fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        return;
    }
    fn_8001FDE0(arg0);
    fn_11_3C120(arg0, M2C_FIELD(arg0, s32 *, 0x108));
    temp_r4_4 = M2C_FIELD(arg0, s16 *, 0x21C);
    if (temp_r4_4 >= 0) {
        fn_8010B150(arg0 + 0x80, (s32) temp_r4_4);
    }
}

u32 fn_11_3B04(s32 arg0, void *arg1, void *arg2) {
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r9;
    s32 temp_cr0_eq;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 phi_r6;

    if (arg1 == NULL) {
        return 0U;
    }
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x240);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)));
        M2C_FIELD(temp_r3, void **, 0x108) = arg1;
        temp_r0 = M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x108), s16 *, 8);
        switch (temp_r0) {                          /* switch 1; irregular */
        case 0x59:                                  /* switch 1 */
        case 0xD:                                   /* switch 1 */
            M2C_FIELD(temp_r3, s16 *, 0x21C) = 3;
            break;
        case 0x5A:                                  /* switch 1 */
        case 0xE:                                   /* switch 1 */
            M2C_FIELD(temp_r3, s16 *, 0x21C) = 4;
            break;
        case 0x5B:                                  /* switch 1 */
        case 0xF:                                   /* switch 1 */
            M2C_FIELD(temp_r3, s16 *, 0x21C) = 5;
            break;
        default:                                    /* switch 1 */
            M2C_FIELD(temp_r3, s16 *, 0x21C) = -1;
            break;
        }
        M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0xC000);
        fn_8001F4C0((void *) temp_r3, (s32) fn_11_38B9C(M2C_FIELD(temp_r3, void **, 0x108)));
        M2C_FIELD(temp_r3, s16 *, 0xE4) = (s16) fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 0xF);
        M2C_FIELD(temp_r3, u8 *, 0x215) = (u8) M2C_FIELD(arg2, u8 *, 0);
        if ((s8) M2C_FIELD(temp_r3, u8 *, 0x215) != 0) {
            temp_r0_2 = M2C_FIELD(temp_r3, s16 *, 0x21C);
            switch (temp_r0_2) {                    /* switch 2; irregular */
            case 4:                                 /* switch 2 */
                phi_r6 = 6U;
                break;
            case 5:                                 /* switch 2 */
                phi_r6 = 7U;
                break;
            default:                                /* switch 2 */
                phi_r6 = 5U;
                break;
            }
            temp_r3_2 = fn_800554C8(temp_r3, 1U, 1U, phi_r6);
            temp_cr0_eq = temp_r3_2 == 0;
            if (temp_cr0_eq == 0) {
                M2C_FIELD(temp_r3, u32 *, 0x220) = temp_r3_2;
                if (temp_cr0_eq == 0) {
                    M2C_FIELD(temp_r3, s32 *, 0x224) = (s32) M2C_FIELD(temp_r3_2, s32 *, 0);
                }
                M2C_FIELD(temp_r3_2, f32 *, 0x19C) = (f32) M2C_FIELD(temp_r3, f32 *, 0xF0);
            }
            M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
            M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = &fn_11_4028;
        }
        M2C_FIELD(temp_r3, void (**)(void *, void *, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32, f32, void *, M2C_UNK, void *), 0x20) = fn_11_2D48;
        M2C_FIELD(temp_r3, f32 *, 0xEC) = (f32) lbl_11_rodata_518;
        M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) lbl_11_rodata_51C;
        fn_11_3C9B4(M2C_FIELD(temp_r3, void **, 0x108), temp_r3 + 0x80, lbl_11_rodata_518);
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) M2C_FIELD(temp_r3, f32 *, 0x80);
        M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) M2C_FIELD(temp_r3, f32 *, 0x84);
        M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) M2C_FIELD(temp_r3, f32 *, 0x88);
        M2C_FIELD(temp_r3, s32 *, 0x100) = 0;
        fn_80020BC4(temp_r3 + 0x120);
        M2C_FIELD(temp_r3, f32 *, 0x130) = (f32) lbl_11_rodata_520;
        M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x128) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x134) = (f32) (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 6, &lbl_11_rodata_520) / lbl_11_rodata_524);
        M2C_FIELD(temp_r3, f32 *, 0x138) = (f32) (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 7) / lbl_11_rodata_524);
        M2C_FIELD(temp_r3, f32 *, 0x194) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 4);
        __m2c_bw4 = (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 5));
        fn_80030DB8((*( s32 *)(void *)&__m2c_bw4));
        M2C_FIELD(temp_r3, f32 *, 0x198) = (f32) M2C_ERROR(/* Read from unset register $f1 */);
        __m2c_bw5 = (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 3));
        fn_80030DB8((*( s32 *)(void *)&__m2c_bw5));
        M2C_FIELD(temp_r3, f32 *, 0x1C4) = (f32) M2C_ERROR(/* Read from unset register $f1 */);
        M2C_FIELD(temp_r3, f32 *, 0x1A0) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 1);
        if ((s8) M2C_FIELD(temp_r3, u8 *, 0x215) != 0) {
            __m2c_bw6 = (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 8));
            fn_80030DB8((*( s32 *)(void *)&__m2c_bw6));
            M2C_FIELD(temp_r3, f32 *, 0x1A4) = (f32) M2C_ERROR(/* Read from unset register $f1 */);
            M2C_FIELD(temp_r3, f32 *, 0x1AC) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 9);
            __m2c_bw7 = (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 0xA));
            fn_80030DB8((*( s32 *)(void *)&__m2c_bw7));
            M2C_FIELD(temp_r3, f32 *, 0x1A8) = (f32) M2C_ERROR(/* Read from unset register $f1 */);
            M2C_FIELD(temp_r3, f32 *, 0x1B4) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 0xB);
            __m2c_bw8 = (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 0xC));
            fn_80030DB8((*( s32 *)(void *)&__m2c_bw8));
            M2C_FIELD(temp_r3, f32 *, 0x1B0) = (f32) M2C_ERROR(/* Read from unset register $f1 */);
            M2C_FIELD(temp_r3, f32 *, 0x1B8) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 0xD);
        } else {
            M2C_FIELD(temp_r3, f32 *, 0x1D0) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 2);
        }
        M2C_FIELD(temp_r3, s16 *, 0xF6) = (s16) M2C_FIELD(arg2, s16 *, 2);
        M2C_FIELD(temp_r3, s16 *, 0xF8) = (s16) M2C_FIELD(arg2, s16 *, 4);
        temp_r9 = M2C_FIELD(arg2, s16 *, 8);
        M2C_FIELD(temp_r3, s16 *, 0xFA) = (s16) M2C_FIELD(arg2, s16 *, 6);
        M2C_FIELD(temp_r3, s16 *, 0xFC) = temp_r9;
        M2C_FIELD(temp_r3, s32 *, 0x14C) = 0x3000;
        M2C_FIELD(temp_r3, s32 *, 0x158) = 0x2000;
        M2C_FIELD(temp_r3, s32 *, 0x15C) = -0x2000;
        M2C_FIELD(temp_r3, f32 *, 0x1C8) = (f32) lbl_11_rodata_4E8;
        M2C_FIELD(temp_r3, f32 *, 0x1CC) = (f32) lbl_11_rodata_4EC;
        M2C_FIELD(temp_r3, f32 *, 0x1EC) = (f32) lbl_11_rodata_4F4;
        M2C_FIELD(temp_r3, s16 *, 0x23C) = -1;
        M2C_FIELD(temp_r3, f32 *, 0x184) = (f32) M2C_FIELD(temp_r3, f32 *, 0x134);
        M2C_FIELD(temp_r3, f32 *, 0x188) = (f32) M2C_FIELD(temp_r3, f32 *, 0x138);
        M2C_FIELD(temp_r3, s32 *, 0x18C) = (s32) M2C_FIELD(temp_r3, s16 *, 0x160);
        M2C_FIELD(temp_r3, s32 *, 0xA8) = fn_11_3D880(M2C_FIELD(temp_r3, void **, 0x108), 0, &lbl_11_rodata_4EC, -0x2000, 0x2000, 0x3000, temp_r9, lbl_11_rodata_4EC, lbl_11_rodata_4E8);
        fn_8001F4C0((void *) temp_r3, (s32) fn_11_38B9C(M2C_FIELD(temp_r3, void **, 0x108)));
        M2C_FIELD(temp_r3, s16 *, 0xF4) = fn_11_3D8E0(M2C_FIELD(temp_r3, void **, 0x108));
        fn_11_3C948(M2C_FIELD(temp_r3, void **, 0x108), temp_r3 + 0x200, temp_r3 + 0x20C, temp_r3 + 0x210);
        fn_800572A4(temp_r3);
        fn_11_3A658(temp_r3);
    }
    return temp_r3;
}