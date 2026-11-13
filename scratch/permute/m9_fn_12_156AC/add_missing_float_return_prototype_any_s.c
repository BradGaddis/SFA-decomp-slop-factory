#include "types.h"

extern M2C_UNK fn_12_1B894(); /* extern */
extern M2C_UNK fn_12_E7D4();                 /* extern */
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_8E8;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_8F0;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_8F8;
__declspec(section ".data") extern f32 lbl_12_rodata_93C;
__declspec(section ".data") extern f32 lbl_12_rodata_944;
__declspec(section ".data") extern f32 lbl_12_rodata_950;
__declspec(section ".data") extern f32 lbl_12_rodata_968;
__declspec(section ".data") extern f32 lbl_12_rodata_96C;
__declspec(section ".data") extern f32 lbl_12_rodata_974;
__declspec(section ".data") extern f32 lbl_12_rodata_978;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;

    extern M2C_UNK __m2c_bw2;
    extern M2C_UNK __m2c_bw1;
void fn_12_156AC(u8 *arg0) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    u8 sp_frame[392] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(s32 *)(sp_frame + 0x28))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))
#define arg_sp90 (*(M2C_UNK *)(sp_frame + 0x70))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spB0 (*(M2C_UNK *)(sp_frame + 0x90))
#define arg_spBC (*(u16 *)(sp_frame + 0x9C))
#define arg_spC0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spC8 (*(f32 *)(sp_frame + 0xA8))
#define arg_spD0 (*(s32 *)(sp_frame + 0xB0))
#define arg_spD4 (*(s32 *)(sp_frame + 0xB4))
#define arg_spD8 (*(s32 *)(sp_frame + 0xB8))
#define arg_spDC (*(u16 *)(sp_frame + 0xBC))
#define arg_spF0 (*(s32 *)(sp_frame + 0xD0))
#define arg_spF4 (*(s32 *)(sp_frame + 0xD4))
#define arg_spF8 (*(s32 *)(sp_frame + 0xD8))
#define arg_spFC (*(s32 *)(sp_frame + 0xDC))
#define arg_sp100 (*(s32 *)(sp_frame + 0xE0))
#define arg_sp104 (*(s32 *)(sp_frame + 0xE4))
#define arg_sp108 (*(s32 *)(sp_frame + 0xE8))
#define arg_sp10C (*(s32 *)(sp_frame + 0xEC))
#define arg_sp110 (*(s32 *)(sp_frame + 0xF0))
#define arg_sp114 (*(s32 *)(sp_frame + 0xF4))
#define arg_sp118 (*(s32 *)(sp_frame + 0xF8))
#define arg_sp11C (*(s32 *)(sp_frame + 0xFC))
#define arg_sp120 (*(s32 *)(sp_frame + 0x100))
#define arg_sp124 (*(s32 *)(sp_frame + 0x104))
#define arg_sp128 (*(s32 *)(sp_frame + 0x108))
#define arg_sp130 (*(f32 *)(sp_frame + 0x110))
#define arg_sp134 (*(f32 *)(sp_frame + 0x114))
#define arg_sp138 (*(f32 *)(sp_frame + 0x118))
#define arg_sp19C (*(s32 *)(sp_frame + 0x17C))
#define arg_sp1A0 (*(f32 *)(sp_frame + 0x180))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r3_9;
    s16 temp_r7;
    s32 temp_r3_5;
    s32 temp_r4;
    s32 temp_r7_2;
    s32 temp_r8;
    u16 temp_r3_8;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u8 *temp_r31;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r4_2;
    s32 phi_r30;
    s32 phi_r25;
    s32 phi_r27;
    s32 *phi_r24;
    s16 phi_r3;

    fn_801243BC(arg0 + 0xE8);
    fn_80106FBC(&arg_sp130);
    if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) != 1) {
        M2C_FIELD(arg0, f32 *, 0x1D0) = arg_sp130;
        M2C_FIELD(arg0, f32 *, 0x1D4) = arg_sp134;
        M2C_FIELD(arg0, f32 *, 0x1D8) = arg_sp138;
        goto block_137;
    }
    fn_8001DA20(0U, (u32) &arg_sp80);
    fn_8015E8A8(arg0 + 0x1F0, &arg_sp80, arg0 + 0x200);
    M2C_FIELD(arg0, f32 *, 0x200) = arg_sp80;
    M2C_FIELD(arg0, f32 *, 0x204) = arg_sp84;
    M2C_FIELD(arg0, f32 *, 0x208) = arg_sp88;
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x2F0);
    temp_r31 = (unsigned char *) (M2C_FIELD(arg0, s32 *, 0x154) + (temp_r4 * 0x14));
    switch (temp_r4) {                              /* switch 1; irregular */
    case 0x10B:                                     /* switch 1 */
        phi_r30 = 0x105;
        break;
    case 0x10C:                                     /* switch 1 */
        phi_r30 = 0x106;
        break;
    case 0x10D:                                     /* switch 1 */
        phi_r30 = 0x107;
        break;
    case 0x10E:                                     /* switch 1 */
        phi_r30 = 0x108;
        break;
    case 0x10F:                                     /* switch 1 */
        phi_r30 = 0x109;
        break;
    default:                                        /* switch 1 */
        phi_r30 = M2C_FIELD(temp_r31, s32 *, 0);
        break;
    }
    switch (phi_r30) {                              /* switch 2 */
    case 0x100:                                     /* switch 2 */
        if ((s32) M2C_FIELD(arg0, s32 *, 0x304) == 0) {
            M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) lbl_12_rodata_93C;
            if ((s16) M2C_FIELD(temp_r31, s16 *, 8) == 0) {
                fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), M2C_FIELD(temp_r31, s32 *, 0xC), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            }
        }
        M2C_FIELD(arg0, s32 *, 0x304) = (s32) (M2C_FIELD(arg0, s32 *, 0x304) + 1);
        temp_r7 = M2C_FIELD(temp_r31, s16 *, 6);
        if (temp_r7 != 0) {
            temp_r8 = M2C_FIELD(arg0, s32 *, 0x304);
            if (temp_r8 >= temp_r7) {
                M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) ((lbl_12_rodata_944 / (f32) (M2C_FIELD(temp_r31, s16 *, 4) - temp_r7)) * (f32) (temp_r8 - temp_r7));
            } else {
                M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) lbl_12_rodata_93C;
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) ((lbl_12_rodata_944 / (f32) M2C_FIELD(temp_r31, s16 *, 4)) * (f32) M2C_FIELD(arg0, s32 *, 0x304));
        }
        temp_r3 = M2C_FIELD(temp_r31, s16 *, 8);
        if ((temp_r3 != 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x304) <= temp_r3)) {
            fn_80094A80(M2C_FIELD(arg0, s32 *, 0x150));
        } else {
            temp_r3_2 = M2C_FIELD(temp_r31, s16 *, 0xA);
            if ((temp_r3_2 != 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x304) == temp_r3_2)) {
                fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), M2C_FIELD(temp_r31, s32 *, 0x10), ((s32)0), ((s32)0), (s32) temp_r7, ((s32)0));
            }
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x304) >= (s16) M2C_FIELD(temp_r31, s16 *, 4)) {
            M2C_FIELD(arg0, s32 *, 0x304) = 0;
            M2C_FIELD(arg0, u8 *, 0x2E0) = (u8) (M2C_FIELD(arg0, u8 *, 0x2E0) + 1);
            M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) lbl_12_rodata_93C;
            M2C_FIELD(arg0, s32 *, 0x2F0) = (s32) (M2C_FIELD(arg0, s32 *, 0x2F0) + 1);
            temp_f1 = (f32) arg_sp19C + arg_sp1A0;
            if ((u32) M2C_FIELD(arg0, s32 *, 0x2F0) >= (u32) M2C_FIELD(arg0, u32 *, 0x2F4)) {
                M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10B;
            } else {
                temp_r0 = M2C_FIELD(arg0, s16 *, 0xDE);
                if (temp_r0 <= 0x12C) {
                    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10B;
                } else if (temp_r0 <= 0x258) {
                    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
                }
            }
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0) {
                ((s32)0);
                if (temp_f1 == lbl_12_rodata_968) {
                    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
                }
            } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0xF) {
                ((s32)0);
                if (temp_f1 == lbl_12_rodata_96C) {
                    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
                }
            }
        }
    default:                                        /* switch 2 */
block_91:
        fn_80124060((s32) arg0, (s32) (arg0 + 0x80), M2C_FIELD(arg0, s32 *, 0x30C), ((s32)0));
        switch (phi_r30) {                          /* switch 3; irregular */
        case 0x109:                                 /* switch 3 */
            fn_800315D8((u32) (arg0 + 0x190), (u32) &lbl_802A2B50, 0x44CU, ((s32)0), lbl_12_rodata_944, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            if (lbl_12_rodata_93C == M2C_FIELD(arg0, f32 *, 0x194)) {
                M2C_FIELD(arg0, f32 *, 0x1D0) = arg_sp130;
                M2C_FIELD(arg0, f32 *, 0x1D4) = arg_sp134;
                M2C_FIELD(arg0, f32 *, 0x1D8) = arg_sp138;
                M2C_FIELD(arg0, s32 *, 0x2F0) = 1;
                M2C_FIELD(arg0, u8 *, 0x2E0) = 1U;
            }
            arg_sp70 = M2C_FIELD(arg0, f32 *, 0x190);
            arg_sp74 = M2C_FIELD(arg0, f32 *, 0x194);
            arg_sp78 = M2C_FIELD(arg0, f32 *, 0x198);
            fn_800131C4(&arg_sp70, &arg_sp70, arg0 + 0x120);
            M2C_FIELD(arg0, f32 *, 0x190) = arg_sp70;
            M2C_FIELD(arg0, f32 *, 0x194) = arg_sp74;
            M2C_FIELD(arg0, f32 *, 0x198) = arg_sp78;
            fn_8015E874(arg0 + 0x80, arg0 + 0x1A0, arg0 + 0x190);
            break;
        default:                                    /* switch 3 */
            temp_r4_2 = (unsigned char *) (M2C_FIELD(arg0, s32 *, 0x2E8) + (M2C_FIELD(arg0, u8 *, 0x2E0) * 0x44));
            fn_800FA944(&arg_spA0, temp_r4_2, temp_r4_2 + 0xC, temp_r4_2 + 0x18, temp_r4_2 + 0x24, ((s32)0));
            arg_sp70 = arg_spA0;
            arg_sp74 = arg_spA4;
            arg_sp78 = arg_spA8;
            fn_800131C4(&arg_sp70, &arg_sp70, arg0 + 0x120);
            arg_spA0 = arg_sp70;
            arg_spA4 = arg_sp74;
            arg_spA8 = arg_sp78;
            fn_8015E874(arg0 + 0x80, arg0 + 0x1A0, &arg_spA0);
            fn_8015E8A8(arg0 + 0x1E0, &arg_sp130, arg0 + 0x1D0);
            temp_r3_3 = arg0 + 0x80;
            fn_8015E874(temp_r3_3, temp_r3_3, arg0 + 0x1E0);
            break;
        case 0x108:                                 /* switch 3 */
        case 0x106:                                 /* switch 3 */
            temp_r3_4 = arg0 + 0x80;
            fn_8015E874(temp_r3_4, temp_r3_4, arg0 + 0x1B0);
            break;
        }
        fn_8001DA20(0U, (u32) &arg_sp80);
        if (phi_r30 != 0x107) {
            if (phi_r30 < 0x107) {
                if (phi_r30 < 0x106) {
                    goto block_107;
                }
            } else if (phi_r30 < 0x109) {

            } else {
                goto block_107;
            }
        } else {
block_107:
            fn_8015E8A8(&arg_sp90, &arg_sp80, arg0 + 0x80);
            fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015E904(&arg_sp90, &arg_sp90);
            fn_80123F20((s32) (arg0 + 0x90), (s32) &arg_sp90);
            M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) * -1);
        }
        switch (phi_r30) {                          /* switch 4; irregular */
        case 0x103:                                 /* switch 4 */
            break;
        case 0x102:                                 /* switch 4 */
            temp_r7_2 = M2C_FIELD(arg0, s32 *, 0x304);
            arg_sp28 = M2C_FIELD(&lbl_12_rodata_8E8, s32 *, 0);
            arg_sp2C = M2C_FIELD(&lbl_12_rodata_8E8, s32 *, 4);
            arg_sp20 = M2C_FIELD(&lbl_12_rodata_8F0, s32 *, 0);
            arg_sp24 = M2C_FIELD(&lbl_12_rodata_8F0, s32 *, 4);
            if ((s32) M2C_FIELD(&lbl_12_rodata_8E8, s32 *, 0) == temp_r7_2) {
                fn_800F9B10(arg0 + 0x2D0, (void *) M2C_FIELD(arg0, s32 *, 0x150), arg0 + 0x40, 0xD);
                fn_800D335C((u32) &arg_sp18, (u32) (arg0 + 0x29C), (u32) arg0, M2C_FIELD(arg0, u32 *, 0x284), (u32) (arg0 + 0x2D0), 0U, 0U, 1U, lbl_12_rodata_974);
                M2C_FIELD(arg0, s8 *, 0x2DC) = 1;
            } else if ((s32) M2C_FIELD(&lbl_12_rodata_8E8, s32 *, 4) == temp_r7_2) {
                fn_800F9B10(arg0 + 0x2D0, (void *) M2C_FIELD(arg0, s32 *, 0x150), arg0 + 0x40, 0xC);
                fn_800D335C((u32) &arg_sp10, (u32) (arg0 + 0x29C), (u32) arg0, M2C_FIELD(arg0, u32 *, 0x284), (u32) (arg0 + 0x2D0), 0U, 0U, 1U, lbl_12_rodata_974);
                M2C_FIELD(arg0, s8 *, 0x2DC) = 2;
            }
            temp_r3_5 = M2C_FIELD(arg0, s32 *, 0x304);
            if (arg_sp20 == temp_r3_5) {
                fn_8009145C(0x42U, (u32) (arg0 + 0x80), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_12_rodata_944, lbl_12_rodata_93C);
                fn_800F9B10(&arg_sp60, (void *) M2C_FIELD(arg0, s32 *, 0x150), arg0 + 0x40, 0xD);
                temp_r3_6 = fn_8001DB04(0U);
                if (temp_r3_6 != 0) {
                    __m2c_bw1 = (fn_80026E48((s32) arg0, (s32) &arg_sp60, (s32) &arg_sp90, M2C_FIELD(arg0, s32 *, 0x20C), (s32) temp_r3_6));
                    M2C_FIELD(arg0, f32 *, 0x11C) = (*( f32 *)(void *)&__m2c_bw1);
                } else {
                    M2C_FIELD(arg0, f32 *, 0x11C) = fn_80028700((s32) arg0, (s32) &arg_sp60, (s32) &arg_sp90, M2C_FIELD(arg0, s32 *, 0x20C));
                }
                fn_800CF3D0((u32) arg0, (u32) M2C_FIELD(arg0, s32 *, 0x20C), 0U, (u32) &arg_sp60, 1U, lbl_12_rodata_944);
            } else if (arg_sp24 == temp_r3_5) {
                fn_8009145C(0x42U, (u32) (arg0 + 0x80), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_12_rodata_944, lbl_12_rodata_93C);
                fn_800F9B10(&arg_sp60, (void *) M2C_FIELD(arg0, s32 *, 0x150), arg0 + 0x40, 0xC);
                /* add `extern f32 fn_8001DB04(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_r3_7 = fn_8001DB04(0U);
                if (temp_r3_7 != 0) {
                    __m2c_bw2 = (fn_80026E48((s32) arg0, (s32) &arg_sp60, (s32) &arg_sp90, M2C_FIELD(arg0, s32 *, 0x20C), (s32) temp_r3_7));
                    M2C_FIELD(arg0, f32 *, 0x11C) = (*( f32 *)(void *)&__m2c_bw2);
                } else {
                    M2C_FIELD(arg0, f32 *, 0x11C) = fn_80028700((s32) arg0, (s32) &arg_sp60, (s32) &arg_sp90, M2C_FIELD(arg0, s32 *, 0x20C));
                }
                fn_800CF3D0((u32) arg0, (u32) M2C_FIELD(arg0, s32 *, 0x20C), 0U, (u32) &arg_sp60, 1U, lbl_12_rodata_944);
            }
            break;
        case 0x104:                                 /* switch 4 */
            arg_spF0 = M2C_FIELD(&lbl_12_rodata_8F8, s32 *, 0);
            arg_spF4 = M2C_FIELD(&lbl_12_rodata_8F8, s32 *, 4);
            arg_spF8 = M2C_FIELD(&lbl_12_rodata_8F8, s32 *, 8);
            arg_spFC = M2C_FIELD(&lbl_12_rodata_8F8, s32 *, 0xC);
            arg_sp100 = M2C_FIELD(&lbl_12_rodata_8F8, s32 *, 0x10);
            arg_sp104 = M2C_FIELD(&lbl_12_rodata_8F8, s32 *, 0x14);
            arg_sp108 = M2C_FIELD(&lbl_12_rodata_8F8, s32 *, 0x18);
            arg_sp10C = M2C_FIELD(&lbl_12_rodata_8F8, s32 *, 0x1C);
            arg_sp110 = M2C_FIELD(&lbl_12_rodata_8F8, s32 *, 0x20);
            arg_sp114 = M2C_FIELD(&lbl_12_rodata_8F8, s32 *, 0x24);
            arg_sp118 = M2C_FIELD(&lbl_12_rodata_8F8, s32 *, 0x28);
            arg_sp11C = M2C_FIELD(&lbl_12_rodata_8F8, s32 *, 0x2C);
            arg_sp120 = M2C_FIELD(&lbl_12_rodata_8F8, s32 *, 0x30);
            arg_sp124 = M2C_FIELD(&lbl_12_rodata_8F8, s32 *, 0x34);
            arg_sp128 = M2C_FIELD(&lbl_12_rodata_8F8, s32 *, 0x38);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x304) == (s32) (M2C_FIELD(temp_r31, s16 *, 0xA) + 0x1E)) {
                fn_8015D1C4();
                fn_8015D840(((s32)0), ((s32)0), ((s32)0));
                arg_sp30 = M2C_FIELD(arg0, s32 *, 0x90);
                arg_sp34 = M2C_FIELD(arg0, s32 *, 0x94);
                arg_sp38 = M2C_FIELD(arg0, s32 *, 0x98);
                fn_800FB8C0(&arg_sp30);
                fn_8009145C(0x43U, (u32) (arg0 + 0x80), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_12_rodata_944, lbl_12_rodata_93C);
                phi_r27 = 5;
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0) {
                    phi_r27 = 3;
                }
                phi_r25 = 0;
                phi_r24 = &arg_spF0;
loop_133:
                if (phi_r25 < phi_r27) {
                    fn_8015CD34();
                    fn_8015EAE8(&arg_sp50, phi_r24);
                    fn_12_1B894(arg0, arg0 + 0x308, arg0 + 0x80, arg0 + 0x90, &arg_sp50, &arg_sp90, lbl_12_rodata_978, lbl_12_rodata_944);
                    fn_8015CD98();
                    phi_r25 += 1;
                    phi_r24 += 0xC;
                    goto loop_133;
                }
            }
            break;
        }
        if (phi_r30 == 0x102) {
            fn_80094624(M2C_FIELD(arg0, s32 *, 0x150));
        } else {
            fn_80094624(M2C_FIELD(arg0, s32 *, 0x150));
        }
block_137:
        fn_8008C92C((u32) (arg0 + 0x80), (u32) (arg0 + 0x260), (u32) (arg0 + 0x278), (u32) (arg0 + 0x250), 0U, 6U, 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_r3_8 = M2C_FIELD(arg0, u16 *, 0x100);
        if (temp_r3_8 & 0x4000) {
            if (temp_r3_8 & 0x2000) {
  arg_sp40 = M2C_FIELD(arg0, f32 *, 0x80);
                 arg_sp44 = M2C_FIELD(arg0, f32 *, 0x84);
                arg_sp48 = M2C_FIELD(arg0, f32 *, 0x88);
                arg_sp44 += lbl_12_rodata_950;
                fn_80112F24(M2C_FIELD(arg0, u32 *, 0x10), (u32) &arg_sp40, 0x1EU, (u32) (arg0 + 0x1F0));
                fn_8009145C(0x39U, (u32) (arg0 + 0x80), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_12_rodata_944, lbl_12_rodata_93C);
                fn_80121C0C((u32) (arg0 + 0x80), (u32) (arg0 + 0x1F0), 0U);
                M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
                if ((u16) M2C_FIELD(arg0, u16 *, 8) == 0) {
                    arg_spD0 = 0;
                    arg_spC0 = lbl_12_rodata_93C;
                    arg_spC4 = lbl_12_rodata_93C;
                    arg_spC8 = lbl_12_rodata_93C;
                    arg_spD4 = 0;
                    arg_spD8 = 0;
                    arg_spDC = (s16) arg_sp19C;
                    phi_r3 = 3;
                    if ((s32) M2C_FIELD(arg0, s32 *, 0xA8) == 0x5E8) {
                        phi_r3 = 1;
                    }
                    arg_spBC = phi_r3;
                    fn_12_E7D4(M2C_FIELD(arg0, u32 *, 0x10), &arg_spB0);
                }
                goto block_144;
            }
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
            return;
        }
block_144:
        M2C_FIELD(arg0, f32 *, 0x160) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
        M2C_FIELD(arg0, f32 *, 0x164) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0x168) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
        return;
    case 0x104:                                     /* switch 2 */
        if (((s32) M2C_FIELD(arg0, s32 *, 0x304) == 0) && ((s16) M2C_FIELD(temp_r31, s16 *, 8) == 0)) {
            fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), M2C_FIELD(temp_r31, s32 *, 0xC), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        M2C_FIELD(arg0, s32 *, 0x304) = (s32) (M2C_FIELD(arg0, s32 *, 0x304) + 1);
        temp_r3_9 = M2C_FIELD(temp_r31, s16 *, 0xA);
        if ((temp_r3_9 != 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x304) == temp_r3_9)) {
            fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), M2C_FIELD(temp_r31, s32 *, 0x10), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x304) >= (s16) M2C_FIELD(temp_r31, s16 *, 4)) {
            M2C_FIELD(arg0, s32 *, 0x304) = 0;
            M2C_FIELD(arg0, s32 *, 0x2F0) = (s32) (M2C_FIELD(arg0, s32 *, 0x2F0) + 1);
            temp_f1_2 = (f32) arg_sp19C + arg_sp1A0;
            if ((u32) M2C_FIELD(arg0, s32 *, 0x2F0) >= (u32) M2C_FIELD(arg0, u32 *, 0x2F4)) {
                M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10B;
            } else {
                temp_r0_2 = M2C_FIELD(arg0, s16 *, 0xDE);
                if (temp_r0_2 <= 0x12C) {
                    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10B;
                } else if (temp_r0_2 <= 0x258) {
                    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
                }
            }
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0) {
                ((s32)0);
                if (temp_f1_2 == lbl_12_rodata_968) {
                    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
                }
            } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0xF) {
                ((s32)0);
                if (temp_f1_2 == lbl_12_rodata_96C) {
                    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
                }
            }
        }
        goto block_91;
    case 0x102:                                     /* switch 2 */
        if (((s32) M2C_FIELD(arg0, s32 *, 0x304) == 0) && ((s16) M2C_FIELD(temp_r31, s16 *, 8) == 0) && ((s16) M2C_FIELD(temp_r31, s16 *, 0xA) == 0)) {
            fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), M2C_FIELD(temp_r31, s32 *, 0xC), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        M2C_FIELD(arg0, s32 *, 0x304) = (s32) (M2C_FIELD(arg0, s32 *, 0x304) + 1);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x304) >= (s16) M2C_FIELD(temp_r31, s16 *, 4)) {
            M2C_FIELD(arg0, s32 *, 0x304) = 0;
            M2C_FIELD(arg0, s32 *, 0x2F0) = (s32) (M2C_FIELD(arg0, s32 *, 0x2F0) + 1);
            temp_f1_3 = (f32) arg_sp19C + arg_sp1A0;
            if ((u32) M2C_FIELD(arg0, s32 *, 0x2F0) >= (u32) M2C_FIELD(arg0, u32 *, 0x2F4)) {
                M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10B;
            } else {
                temp_r0_3 = M2C_FIELD(arg0, s16 *, 0xDE);
                if (temp_r0_3 <= 0x12C) {
                    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10B;
                } else if (temp_r0_3 <= 0x258) {
                    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
                }
            }
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0) {
                ((s32)0);
                if (temp_f1_3 == lbl_12_rodata_968) {
                    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
                }
            } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0xF) {
                ((s32)0);
                if (temp_f1_3 == lbl_12_rodata_96C) {
                    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
                }
            }
        }
        goto block_91;
    case 0x105:                                     /* switch 2 */
        if ((s32) M2C_FIELD(arg0, s32 *, 0x304) == 0) {
            M2C_FIELD(arg0, s32 *, 0x308) = (s32) (M2C_FIELD(arg0, s32 *, 0x308) | 1);
            fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), 5, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        M2C_FIELD(arg0, s32 *, 0x304) = (s32) (M2C_FIELD(arg0, s32 *, 0x304) + 1);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x304) >= 0x30) {
            fn_800F9780(arg0 + 0x1B0, arg0 + 0x80, &arg_sp80, arg0 + 0x1F0, ((s32)0), ((s32)0));
            fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), 6, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10C;
            M2C_FIELD(arg0, s32 *, 0x304) = 0;
        }
        goto block_91;
    case 0x107:                                     /* switch 2 */
        if ((s32) M2C_FIELD(arg0, s32 *, 0x304) == 0) {
            M2C_FIELD(arg0, s32 *, 0x308) = (s32) (M2C_FIELD(arg0, s32 *, 0x308) | 1);
            fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), 3, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        M2C_FIELD(arg0, s32 *, 0x304) = (s32) (M2C_FIELD(arg0, s32 *, 0x304) + 1);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x304) >= 0x54) {
            fn_800F9780(arg0 + 0x1B0, arg0 + 0x80, &arg_sp80, arg0 + 0x1F0, ((s32)0), ((s32)0));
            fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), 4, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10E;
            M2C_FIELD(arg0, s32 *, 0x304) = 0;
        }
        goto block_91;
    case 0x106:                                     /* switch 2 */
    case 0x108:                                     /* switch 2 */
        M2C_FIELD(arg0, s32 *, 0x304) = (s32) (M2C_FIELD(arg0, s32 *, 0x304) + 1);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x304) >= 0xF0) {
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
            return;
        }
        goto block_91;
    }
}
