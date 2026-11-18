#include "types.h"

extern M2C_UNK fn_12_122CC();                           /* extern */
extern M2C_UNK fn_12_E7D4();        /* extern */
extern M2C_UNK fn_801149B4();                       /* extern */
extern void fn_12_11F50();
extern void fn_12_121B4();
__declspec(section ".data") extern M2C_UNK lbl_12_data_500;
__declspec(section ".data") extern f32 lbl_12_rodata_7C0;
__declspec(section ".data") extern f32 lbl_12_rodata_7D0;
__declspec(section ".data") extern f32 lbl_12_rodata_7D4;
__declspec(section ".data") extern const f32 lbl_12_rodata_7D8;
__declspec(section ".data") extern const f32 lbl_12_rodata_7DC;
__declspec(section ".data") extern const f32 lbl_12_rodata_7E0;
__declspec(section ".data") extern f32 lbl_12_rodata_7E4;
__declspec(section ".data") extern f32 lbl_12_rodata_7E8;
__declspec(section ".data") extern f32 lbl_12_rodata_7EC;
__declspec(section ".data") extern f32 lbl_12_rodata_7F0;
__declspec(section ".data") extern f32 lbl_12_rodata_7F4;
__declspec(section ".data") extern f32 lbl_12_rodata_7F8;
__declspec(section ".data") extern f32 lbl_12_rodata_7FC;
__declspec(section ".data") extern f32 lbl_12_rodata_800;
__declspec(section ".data") extern f32 lbl_12_rodata_804;
__declspec(section ".data") extern f32 lbl_12_rodata_808;
__declspec(section ".data") extern f32 lbl_12_rodata_80C;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

    extern M2C_UNK fn_801239BC;
void fn_12_10AB8(u8 *arg0) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    u8 sp_frame[432] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp3C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp48 (*(s32 *)(sp_frame + 0x28))
#define arg_sp4C (*(s32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(s32 *)(sp_frame + 0x30))
#define arg_sp54 (*(s32 *)(sp_frame + 0x34))
#define arg_sp58 (*(s16 *)(sp_frame + 0x38))
#define arg_sp5C (*(u16 *)(sp_frame + 0x3C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp6C (*(f32 *)(sp_frame + 0x4C))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp7C (*(f32 *)(sp_frame + 0x5C))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))
#define arg_sp94 (*(f32 *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spB0 (*(M2C_UNK *)(sp_frame + 0x90))
#define arg_spC0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spC8 (*(f32 *)(sp_frame + 0xA8))
#define arg_spD0 (*(M2C_UNK *)(sp_frame + 0xB0))
#define arg_spDC (*(u16 *)(sp_frame + 0xBC))
#define arg_spE0 (*(f32 *)(sp_frame + 0xC0))
#define arg_spE4 (*(f32 *)(sp_frame + 0xC4))
#define arg_spE8 (*(f32 *)(sp_frame + 0xC8))
#define arg_spF0 (*(s32 *)(sp_frame + 0xD0))
#define arg_spF4 (*(s32 *)(sp_frame + 0xD4))
#define arg_spF8 (*(s32 *)(sp_frame + 0xD8))
#define arg_spFC (*(u16 *)(sp_frame + 0xDC))
#define arg_sp110 (*(M2C_UNK *)(sp_frame + 0xF0))
#define arg_sp140 (*(f32 *)(sp_frame + 0x120))
#define arg_sp144 (*(f32 *)(sp_frame + 0x124))
#define arg_sp148 (*(f32 *)(sp_frame + 0x128))
#define arg_sp168 (*(s32 *)(sp_frame + 0x148))
#define arg_sp1AC (*(s32 *)(sp_frame + 0x18C))
#define arg_sp1B0 (*(f32 *)(sp_frame + 0x190))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f3;
    f32 temp_f4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 var_r29_3;
    s8 var_r31;
    s8 var_r31_2;
    u16 temp_r3_8;
    u16 temp_r3_9;
    u32 *temp_r4;
    u32 *temp_r4_2;
    u32 *temp_r4_3;
    u32 *temp_r4_4;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_ret;
    u32 temp_ret_2;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 *temp_r4_5;
    u8 *temp_r5;
    u8 *var_r29;
    u8 *var_r29_2;

    fn_80106FBC(&arg_sp140);
    arg_sp14 = lbl_12_rodata_7D0;
    if ((u8) M2C_FIELD(arg0, u8 *, 0x1F0) != 8) {
        temp_r4 = M2C_FIELD(arg0, u32 **, 0x218);
        if ((temp_r4 != NULL) && ((u32) *temp_r4 != (u32) M2C_FIELD(arg0, u32 *, 0x228))) {
            M2C_FIELD(arg0, u32 **, 0x218) = NULL;
            M2C_FIELD(arg0, u32 *, 0x228) = -1U;
        }
        temp_r4_2 = M2C_FIELD(arg0, u32 **, 0x21C);
        if ((temp_r4_2 != NULL) && ((u32) *temp_r4_2 != (u32) M2C_FIELD(arg0, u32 *, 0x22C))) {
            M2C_FIELD(arg0, u32 **, 0x21C) = NULL;
            M2C_FIELD(arg0, u32 *, 0x22C) = -1U;
        }
        temp_r4_3 = M2C_FIELD(arg0, u32 **, 0x220);
        if ((temp_r4_3 != NULL) && ((u32) *temp_r4_3 != (u32) M2C_FIELD(arg0, u32 *, 0x230))) {
            M2C_FIELD(arg0, u32 **, 0x220) = NULL;
            M2C_FIELD(arg0, u32 *, 0x230) = -1U;
        }
        temp_r4_4 = M2C_FIELD(arg0, u32 **, 0x224);
        if ((temp_r4_4 != NULL) && ((u32) *temp_r4_4 != (u32) M2C_FIELD(arg0, u32 *, 0x234))) {
            M2C_FIELD(arg0, u32 **, 0x224) = NULL;
            M2C_FIELD(arg0, u32 *, 0x234) = -1U;
        }
        if (((u16) M2C_FIELD(arg0, u16 *, 8) == 0) && ((u8) M2C_FIELD(arg0, u8 *, 0x1F0) > 2U)) {
            M2C_FIELD(arg0, s32 *, 0x1F4) = 0;
            M2C_FIELD(arg0, u8 *, 0x1F0) = 4U;
        }
        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1D) && ((arg_sp1AC > 0x16) || ((arg_sp1AC == 0x16) && (arg_sp1B0 >= lbl_12_rodata_7D4)))) {
            M2C_FIELD(arg0, u8 *, 0x1F0) = 8U;
        }
        goto block_23;
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x100)) {
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        return;
    }
block_23:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x23B) >= 4) {
        M2C_FIELD(arg0, u8 *, 0x23B) = -1U;
    }
    fn_801243BC(arg0 + 0xE8);
    if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) == 1) {
        fn_8001DA20(0U, (u32) &arg_spB0);
        fn_8015E8A8(&arg_spB0, &arg_spB0, arg0 + 0x80);
        __m2c_bw1 = (fn_8015ECE4());
        temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x1F0);
        switch (temp_r0) {
        case 0:
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 2);
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x1000);
            arg_sp58 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
            arg_sp58 = (s16) M2C_FIELD(arg0, s32 *, 0x94);
            arg_sp5C = (s16) M2C_FIELD(arg0, s32 *, 0x98);
            fn_8001295C((s32) &arg_sp110, (s32) &arg_sp58, 4);
            arg_spC0 = lbl_12_rodata_7D8;
            arg_spC4 = lbl_12_rodata_7D8;
            __m2c_bw2 = (fn_80068B94(0U));
            arg_spC8 = (*( f32 *)(void *)&__m2c_bw2);
            fn_800131C4(&arg_spC0, &arg_spC0, &arg_sp110);
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) (arg_spC0 + arg_sp140);
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) (arg_spC4 + arg_sp144);
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) (arg_spC8 + arg_sp148);
            fn_80123D10((s32) arg0);
            M2C_FIELD(arg0, u8 *, 0x1F0) = 1U;
            break;
        case 1:
            if (temp_f1 > lbl_12_rodata_7D0) {
                M2C_FIELD(arg0, f32 *, 0x180) = (f32) ((lbl_12_rodata_7DC * M2C_FIELD(arg0, f32 *, 0x20C) * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x180));
                temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x20C);
                if (M2C_FIELD(arg0, f32 *, 0x180) > temp_f1_2) {
                    M2C_FIELD(arg0, f32 *, 0x180) = temp_f1_2;
                }
                temp_f2 = M2C_FIELD(arg0, f32 *, 0x180) * lbl_80385B08;
                temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x110) * temp_f2;
                arg_spC0 = temp_f1_3;
                arg_spC4 = M2C_FIELD(arg0, f32 *, 0x114) * temp_f2;
                arg_spC8 = M2C_FIELD(arg0, f32 *, 0x118) * temp_f2;
                M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + temp_f1_3);
                M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_spC4);
                M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_spC8);
            } else {
                M2C_FIELD(arg0, u8 *, 0x1F0) = 2U;
            }
            break;
        case 2:
            temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x180);
            if (temp_f1_4 > lbl_12_rodata_7D8) {
                temp_f3 = temp_f1_4 * lbl_80385B08;
                temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x110) * temp_f3;
                arg_spC0 = temp_f1_5;
                arg_spC4 = M2C_FIELD(arg0, f32 *, 0x114) * temp_f3;
                arg_spC8 = M2C_FIELD(arg0, f32 *, 0x118) * temp_f3;
                M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + temp_f1_5);
                M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_spC4);
                M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_spC8);
                M2C_FIELD(arg0, f32 *, 0x180) = (f32) -((lbl_12_rodata_7E0 * M2C_FIELD(arg0, f32 *, 0x20C) * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x180));
                if (M2C_FIELD(arg0, f32 *, 0x180) <= lbl_12_rodata_7D8) {
                    M2C_FIELD(arg0, f32 *, 0x180) = (f32) lbl_12_rodata_7D8;
                }
            } else {
                if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x4000)) {
                    var_r31 = 0;
                    var_r29 = arg0;
                    do {
                        if ((u32) M2C_FIELD(var_r29, u32 *, 0x218) == 0) {
                            temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x190);
                            temp_r3 = temp_ret;
                            if (temp_r3 != 0) {
                                fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)));
                                M2C_FIELD(temp_r3, s16 *, 0xC8) = 0x100;
                                M2C_FIELD(temp_r3, u32 (**)(void *, void *, void *), 0xC4) = (unsigned int (*)(void *, void *, void *)) (fn_801239BC);
                                M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_11F50);
                                M2C_FIELD(temp_r3, s32 *, 0x24) = 0;
                                M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_12_121B4);
                                M2C_FIELD(temp_r3, s16 *, 0x100) = 0x9080;
                                M2C_FIELD(temp_r3, s8 *, 0x102) = (s8) M2C_FIELD(arg0, s16 *, 0x24C);
                                M2C_FIELD(temp_r3, s8 *, 0x103) = (s8) M2C_FIELD(arg0, s16 *, 0x24E);
                                M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x250);
                                M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x254);
                                M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x258);
                                M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0x260);
                                M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s32 *, 0x264);
                                M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x268);
                                M2C_FIELD(temp_r3, u8 *, 0xAC) = 2U;
                                fn_80123974(temp_r3 + 0x120, (s32) (arg0 + 0x260), (s32) M2C_FIELD(temp_r3, u8 *, 0xAC));
                                M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x8B2;
                                fn_8001F4C0((void *) temp_r3, 0x64);
                                M2C_FIELD(temp_r3, s16 *, 0xE4) = 1;
                                arg_sp6C = lbl_12_rodata_7D8;
                                arg_sp70 = lbl_12_rodata_7D8;
                                arg_sp74 = lbl_12_rodata_7E4;
                                fn_800131C4(&arg_sp6C, &arg_sp6C, temp_r3 + 0x120);
                                M2C_FIELD(temp_r3, f32 *, 0x110) = arg_sp6C;
                                M2C_FIELD(temp_r3, f32 *, 0x114) = arg_sp70;
                                M2C_FIELD(temp_r3, f32 *, 0x118) = arg_sp74;
                                M2C_FIELD(temp_r3, void **, 0x184) = arg0;
                                M2C_FIELD(temp_r3, s32 *, 0x188) = (s32) M2C_FIELD(arg0, s32 *, 0);
                                M2C_FIELD(temp_r3, s8 *, 0x150) = var_r31;
                                fn_12_122CC(temp_r3);
                            }
                            M2C_FIELD(var_r29, u32 *, 0x218) = temp_r3;
                            temp_r3_2 = M2C_FIELD(var_r29, u32 *, 0x218);
                            if (temp_r3_2 != 0) {
                                M2C_FIELD(var_r29, u8 ***, 0x228) = (unsigned char **) ((s32) M2C_FIELD(temp_r3_2, M2C_UNK *, 0));
                            }
                        }
                        var_r31 += 1;
                        var_r29 += 4;
                    } while (var_r31 < 4);
                }
                M2C_FIELD(arg0, u8 *, 0x1F0) = 4U;
                if ((s32) M2C_FIELD(arg0, s32 *, 0x208) < 0) {
                    M2C_FIELD(arg0, s32 *, 0x208) = fn_800911D4(0x26U, (u32) (arg0 + 0x80), 0U, (u32) arg0, lbl_12_rodata_7E4, lbl_12_rodata_7D8);
                }
            }
            break;
        case 3:
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x11C) <= lbl_12_rodata_7D8) {
                M2C_FIELD(arg0, u8 *, 0x1F0) = 4U;
            }
            break;
        case 4:
            M2C_FIELD(arg0, s32 *, 0x1F4) = (s32) -((lbl_12_rodata_7E8 * lbl_80385B08) - (f32) M2C_FIELD(arg0, s32 *, 0x1F4));
            if ((s32) M2C_FIELD(arg0, s32 *, 0x1F4) <= 0) {
                if (((u16) M2C_FIELD(arg0, u16 *, 8) < 4U) || (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000)) {
                    M2C_FIELD(arg0, u8 *, 0x1F0) = 7U;
                    if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x4000)) {
                        var_r31_2 = 0;
                        var_r29_2 = arg0;
                        do {
                            if ((u32) M2C_FIELD(var_r29_2, u32 *, 0x218) == 0) {
                                /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                                temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x190);
                                temp_r3_3 = temp_ret_2;
                                if (temp_r3_3 != 0) {
                                    fn_8002010C(temp_r3_3, 4U, (*( f32 *)(void *)&(temp_ret_2)));
                                    M2C_FIELD(temp_r3_3, s16 *, 0xC8) = 0x100;
                                    M2C_FIELD(temp_r3_3, u32 (**)(void *, void *, void *), 0xC4) = (unsigned int (*)(void *, void *, void *)) (fn_801239BC);
                                    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *) (&fn_12_11F50);
                                    M2C_FIELD(temp_r3_3, s32 *, 0x24) = 0;
                                    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x2C) = (int *) (&fn_12_121B4);
                                    M2C_FIELD(temp_r3_3, s16 *, 0x100) = 0x9080;
                                    M2C_FIELD(temp_r3_3, s8 *, 0x102) = (s8) M2C_FIELD(arg0, s16 *, 0x24C);
                                    M2C_FIELD(temp_r3_3, s8 *, 0x103) = (s8) M2C_FIELD(arg0, s16 *, 0x24E);
                                    M2C_FIELD(temp_r3_3, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x250);
                                    M2C_FIELD(temp_r3_3, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x254);
                                    M2C_FIELD(temp_r3_3, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x258);
                                    M2C_FIELD(temp_r3_3, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0x260);
                                    M2C_FIELD(temp_r3_3, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s32 *, 0x264);
                                    M2C_FIELD(temp_r3_3, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x268);
                                    M2C_FIELD(temp_r3_3, u8 *, 0xAC) = 2U;
                                    fn_80123974(temp_r3_3 + 0x120, (s32) (arg0 + 0x260), (s32) M2C_FIELD(temp_r3_3, u8 *, 0xAC));
                                    M2C_FIELD(temp_r3_3, s32 *, 0xA8) = 0x8B2;
                                    fn_8001F4C0((void *) temp_r3_3, 0x64);
                                    M2C_FIELD(temp_r3_3, s16 *, 0xE4) = 1;
                                    arg_sp60 = lbl_12_rodata_7D8;
                                    arg_sp64 = lbl_12_rodata_7D8;
                                    arg_sp68 = lbl_12_rodata_7E4;
                                    fn_800131C4(&arg_sp60, &arg_sp60, temp_r3_3 + 0x120);
                                    M2C_FIELD(temp_r3_3, f32 *, 0x110) = arg_sp60;
                                    M2C_FIELD(temp_r3_3, f32 *, 0x114) = arg_sp64;
                                    M2C_FIELD(temp_r3_3, f32 *, 0x118) = arg_sp68;
                                    M2C_FIELD(temp_r3_3, void **, 0x184) = arg0;
                                    M2C_FIELD(temp_r3_3, s32 *, 0x188) = (s32) M2C_FIELD(arg0, s32 *, 0);
                                    M2C_FIELD(temp_r3_3, s8 *, 0x150) = var_r31_2;
                                    fn_12_122CC(temp_r3_3);
                                }
                                M2C_FIELD(var_r29_2, u32 *, 0x218) = temp_r3_3;
                                temp_r3_4 = M2C_FIELD(var_r29_2, u32 *, 0x218);
                                if (temp_r3_4 != 0) {
                                    M2C_FIELD(var_r29_2, u8 ***, 0x228) = (unsigned char **) ((s32) M2C_FIELD(temp_r3_4, M2C_UNK *, 0));
                                }
                            }
                            var_r31_2 += 1;
                            var_r29_2 += 4;
                        } while (var_r31_2 < 4);
                    }
                } else {
                    temp_r3_5 = M2C_FIELD(arg0, s32 *, 0x208);
                    if (temp_r3_5 >= 0) {
                        fn_80091020((u32) temp_r3_5, lbl_12_rodata_7D8);
                        M2C_FIELD(arg0, s32 *, 0x208) = -1;
                    }
                    arg_sp50 = 0;
                    arg_sp54 = -1;
                    fn_800D335C((u32) &arg_sp40, (u32) &arg_sp50, (u32) arg0, 0xB9U, 0U, 0U, 0U, 1U, lbl_12_rodata_7E0);
                    arg_sp38 = arg_sp50;
                    arg_sp3C = arg_sp54;
                    fn_800D2EF8(&arg_sp38, (s32) (arg0 + 0x40));
                    M2C_FIELD(arg0, u8 *, 0x1F0) = 5U;
                    M2C_FIELD(arg0, s8 *, 0x1F1) = 0;
                    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_7DC;
                    M2C_FIELD(arg0, s32 *, 0xA8) = 0x8B3;
                    fn_8009145C(0x80U, (u32) (arg0 + 0x80), 0U, 0U, lbl_12_rodata_7E4, lbl_12_rodata_7D8);
                }
            }
            temp_r3_6 = M2C_FIELD(arg0, s32 *, 0x1F4);
            temp_f31 = ((lbl_12_rodata_7EC * (f32) temp_r3_6) / lbl_12_rodata_7F0) * lbl_12_rodata_7F4;
            temp_f30 = temp_f31 * fn_8015EFD0(temp_r3_6);
            temp_f0 = temp_f31 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x1F4));
            M2C_FIELD(arg0, f32 *, 0x1FC) = temp_f30;
            M2C_FIELD(arg0, f32 *, 0x200) = temp_f0;
            M2C_FIELD(arg0, f32 *, 0x204) = temp_f31;
            if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x4000)) {
                fn_8012270C(arg0, &lbl_12_data_500);
            }
            break;
        case 5:
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x11C) <= lbl_12_rodata_7D8) {
                M2C_FIELD(arg0, u8 *, 0x1F0) = 6U;
                M2C_FIELD(arg0, u8 *, 0x23C) = 0U;
                M2C_FIELD(arg0, s32 *, 0x1F8) = 0;
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_7F8;
            }
            break;
        case 6:
            arg_sp14 = lbl_12_rodata_7C0;
            if (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) {
                M2C_FIELD(arg0, u8 *, 0x1F0) = 0xAU;
            }
            temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x11C);
            temp_f31_2 = lbl_12_rodata_7D8;
            if (temp_f1_6 <= temp_f31_2) {
                if ((s8) M2C_FIELD(arg0, u8 *, 0x23C) < 4) {
                    M2C_FIELD(arg0, s32 *, 0x1F8) = (s32) ((lbl_12_rodata_7F0 * lbl_80385B08) + (f32) M2C_FIELD(arg0, s32 *, 0x1F8));
                    if ((s32) M2C_FIELD(arg0, s32 *, 0x1F8) >= (s32) (((s8) M2C_FIELD(arg0, u8 *, 0x23C) + 1) << 0xE)) {
                        var_r29_3 = 0;
                        arg_sp10 = M2C_FIELD(arg0, s32 *, 0x98);
                        do {
                            arg_spA0 = fn_8015EFD0(arg_sp10);
                            arg_spA4 = fn_8015F068(arg_sp10);
                            arg_spA8 = temp_f31_2;
                            fn_8015E904(&arg_spA0, &arg_spA0);
                            fn_80125C0C((u32) arg0, (u32) (arg0 + 0x80), (u32) &arg_spA0, 0x35U);
                            var_r29_3 += 1;
                            arg_sp10 += 0x2000;
                        } while (var_r29_3 < 8);
                        M2C_FIELD(arg0, u8 *, 0x23C) = (u8) (M2C_FIELD(arg0, u8 *, 0x23C) + 1);
                        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_7F8;
                    }
                } else {
                    arg_sp48 = 0;
                    arg_sp4C = -1;
                    fn_800D335C((u32) &arg_sp30, (u32) &arg_sp48, (u32) arg0, 0xB9U, 0U, 0U, 0U, 1U, lbl_12_rodata_7E0);
                    arg_sp28 = arg_sp48;
                    arg_sp2C = arg_sp4C;
                    fn_800D2EF8(&arg_sp28, (s32) (arg0 + 0x40));
                    M2C_FIELD(arg0, u8 *, 0x1F0) = 7U;
                    M2C_FIELD(arg0, s8 *, 0x1F1) = 1;
                    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_7D8;
                    M2C_FIELD(arg0, s32 *, 0xA8) = 0x8B1;
                    M2C_FIELD(arg0, s32 *, 0x1F4) = 0x4000;
                    if ((s32) M2C_FIELD(arg0, s32 *, 0x208) < 0) {
                        M2C_FIELD(arg0, s32 *, 0x208) = fn_800911D4(0x26U, (u32) (arg0 + 0x80), 0U, (u32) arg0, lbl_12_rodata_7E4, lbl_12_rodata_7D8);
                    }
                    fn_8009145C(0x2FU, (u32) (arg0 + 0x80), 0U, 0U, lbl_12_rodata_7E4, lbl_12_rodata_7D8);
                }
            } else {
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (temp_f1_6 - lbl_80385B08);
            }
            break;
        case 7:
            M2C_FIELD(arg0, s32 *, 0x1F4) = (s32) ((lbl_12_rodata_7E8 * lbl_80385B08) + (f32) M2C_FIELD(arg0, s32 *, 0x1F4));
            if ((s32) M2C_FIELD(arg0, s32 *, 0x1F4) >= 0x24000) {
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_7FC;
                M2C_FIELD(arg0, u8 *, 0x1F0) = 3U;
            }
            temp_r3_7 = M2C_FIELD(arg0, s32 *, 0x1F4);
            temp_f30_2 = ((lbl_12_rodata_7EC * (f32) temp_r3_7) / lbl_12_rodata_7F0) * lbl_12_rodata_7F4;
            temp_f31_3 = temp_f30_2 * fn_8015EFD0(temp_r3_7);
            temp_f0_2 = temp_f30_2 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x1F4));
            M2C_FIELD(arg0, f32 *, 0x1FC) = temp_f31_3;
            M2C_FIELD(arg0, f32 *, 0x200) = temp_f0_2;
            M2C_FIELD(arg0, f32 *, 0x204) = temp_f30_2;
            if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x4000)) {
                fn_8012270C(arg0, &lbl_12_data_500);
            }
            break;
        case 8:
            M2C_FIELD(arg0, f32 *, 0x180) = (f32) ((lbl_12_rodata_7DC * M2C_FIELD(arg0, f32 *, 0x20C) * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x180));
            temp_f1_7 = M2C_FIELD(arg0, f32 *, 0x20C);
            if (M2C_FIELD(arg0, f32 *, 0x180) > temp_f1_7) {
                M2C_FIELD(arg0, f32 *, 0x180) = temp_f1_7;
            }
            temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x180) * lbl_80385B08;
            temp_f1_8 = M2C_FIELD(arg0, f32 *, 0x110) * temp_f2_2;
            arg_spC0 = temp_f1_8;
            arg_spC4 = M2C_FIELD(arg0, f32 *, 0x114) * temp_f2_2;
            arg_spC8 = M2C_FIELD(arg0, f32 *, 0x118) * temp_f2_2;
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + temp_f1_8);
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_spC4);
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_spC8);
            break;
        }
        temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x1F0);
        if ((temp_r0_2 > 3U) && (temp_r0_2 < 8U)) {
            arg_sp58 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
            arg_sp58 = (s16) M2C_FIELD(arg0, s32 *, 0x94);
            arg_sp5C = (s16) M2C_FIELD(arg0, s32 *, 0x98);
            fn_8001295C((s32) &arg_sp110, (s32) &arg_sp58, 4);
            arg_spC8 = arg_sp14;
            arg_spC0 = lbl_12_rodata_7D8;
            arg_spC4 = lbl_12_rodata_7D8;
            fn_800131C4(&arg_spC0, &arg_spC0, &arg_sp110);
            temp_f4 = arg_spC0 + arg_sp140;
            temp_f2_3 = arg_spC4 + arg_sp144;
            arg_sp90 = temp_f4;
            arg_sp94 = temp_f2_3;
            arg_sp98 = arg_spC8 + arg_sp148;
            fn_800315D8((u32) (arg0 + 0x80), (u32) &arg_sp90, 0x96U, lbl_12_rodata_800, temp_f2_3, arg_spC4, temp_f4);
        }
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x1F0) != 8) {
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) -arg_sp168;
    } else {
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) -((lbl_12_rodata_7F0 * lbl_80385B08) - (f32) M2C_FIELD(arg0, s32 *, 0x98));
    }
    __m2c_bw3 = (fn_80124060((s32) arg0, (s32) (arg0 + 0x80), 0x40));
    fn_8008C92C((u32) (arg0 + 0x80), (u32) (arg0 + 0x1A0), (u32) (arg0 + 0x1B8), (u32) (arg0 + 0x190), (u32) arg0, 6U, 0U, (*( f32 *)(void *)&__m2c_bw3));
    temp_r3_8 = M2C_FIELD(arg0, u16 *, 0x100);
    if (temp_r3_8 & 0x4000) {
        if (temp_r3_8 & 0x2000) {
            if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
                temp_f1_9 = M2C_FIELD(arg0, f32 *, 0x210);
                if (temp_f1_9 < lbl_12_rodata_7DC) {
                    M2C_FIELD(arg0, f32 *, 0x210) = (f32) (temp_f1_9 + lbl_80385B08);
                } else {
                    temp_r4_5 = arg0 + (M2C_FIELD(arg0, s16 *, 0x238) * 4);
                    temp_r5 = M2C_FIELD(temp_r4_5, void **, 0x218);
                    if ((temp_r5 != NULL) && ((u32) M2C_FIELD(temp_r5, u32 *, 0) == (u32) M2C_FIELD(temp_r4_5, u32 *, 0x228))) {
                        temp_r3_9 = M2C_FIELD(temp_r5, u16 *, 0x100);
                        if (!(temp_r3_9 & 0x4000)) {
                            M2C_FIELD(temp_r5, u16 *, 0x100) = (u16) (temp_r3_9 | 0x6000);
                            M2C_FIELD(arg0, u8 *, 0x23B) = 0U;
                        }
                        M2C_FIELD(arg0, f32 *, 0x210) = (f32) lbl_12_rodata_7D8;
                    }
                    M2C_FIELD(arg0, s16 *, 0x238) = (s16) (M2C_FIELD(arg0, s16 *, 0x238) + 1);
                }
                temp_f1_10 = M2C_FIELD(arg0, f32 *, 0x214);
                if (temp_f1_10 > lbl_12_rodata_804) {
                    arg_sp78 = M2C_FIELD(arg0, f32 *, 0x80);
                    arg_sp7C = M2C_FIELD(arg0, f32 *, 0x84);
                    arg_sp80 = M2C_FIELD(arg0, f32 *, 0x88);
                    arg_sp78 += lbl_12_rodata_808 * (f32) (fn_80015AFC(1) - 0x7F);
                    arg_sp7C += lbl_12_rodata_7F4 * (f32) (fn_80015AFC(1) - 0x7F);
                    arg_sp80 += lbl_12_rodata_80C * (f32) (fn_80015AFC(1) - 0x7F);
                    fn_8009145C(0x38U, (u32) &arg_sp78, 0U, 0U, lbl_12_rodata_7E4, lbl_12_rodata_7D8);
                    fn_800D335C((u32) &arg_sp20, 0U, 0U, 0x234U, (u32) &arg_sp78, 0U, 0U, 1U, lbl_12_rodata_7FC);
                    M2C_FIELD(arg0, f32 *, 0x214) = (f32) lbl_12_rodata_7D8;
                    fn_80121C0C((u32) &arg_sp78, (u32) (arg0 + 0x110), 2U);
                    return;
                }
                M2C_FIELD(arg0, f32 *, 0x214) = (f32) (temp_f1_10 + lbl_12_rodata_7E4);
                return;
            }
            fn_8009145C(0x3AU, (u32) (arg0 + 0x80), 0U, 0U, lbl_12_rodata_7E4, lbl_12_rodata_7D8);
            fn_800D335C((u32) &arg_sp18, 0U, 0U, 0x231U, (u32) (arg0 + 0x80), 0U, 0U, 1U, lbl_12_rodata_7E0);
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
            fn_80121C0C((u32) (arg0 + 0x80), (u32) (arg0 + 0x110), 2U);
            if ((s8) M2C_FIELD(arg0, u8 *, 0x23B) < 0) {
                arg_spF0 = 0;
                arg_spE0 = lbl_12_rodata_7D8;
                arg_spE4 = lbl_12_rodata_7D8;
                arg_spE8 = lbl_12_rodata_7D8;
                arg_spF4 = 0;
                arg_spF8 = 0;
                arg_spFC = (s16) arg_sp1AC;
                arg_spDC = 5;
                fn_12_E7D4(M2C_FIELD(arg0, s32 *, 0x10), &arg_spD0);
                fn_801149B4(0xB);
                return;
            }
            fn_801149B4(0xC);
            return;
        }
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        return;
    }
    M2C_FIELD(arg0, u8 *, 0x23B) = 0U;
}
