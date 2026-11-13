#include "types.h"

extern M2C_UNK fn_11_3C2AC();      /* extern */
extern M2C_UNK fn_16_4EF4(); /* extern */
extern f32 fn_80020650();               /* extern */
extern M2C_UNK memcpy();         /* extern */
extern void fn_16_1DC();
__declspec(section ".data") extern M2C_UNK lbl_16_bss_0;
__declspec(section ".data") extern M2C_UNK lbl_16_data_0;
__declspec(section ".data") extern M2C_UNK lbl_16_rodata_128;
__declspec(section ".data") extern const f32 lbl_16_rodata_23C;
__declspec(section ".data") extern const f32 lbl_16_rodata_240;
__declspec(section ".data") extern const f32 lbl_16_rodata_244;
__declspec(section ".data") extern const f32 lbl_16_rodata_248;
__declspec(section ".data") extern f32 lbl_16_rodata_24C;
__declspec(section ".data") extern f64 lbl_16_rodata_250;
__declspec(section ".data") extern f32 lbl_16_rodata_258;
__declspec(section ".data") extern f32 lbl_16_rodata_25C;
__declspec(section ".data") extern f32 lbl_16_rodata_260;
__declspec(section ".data") extern f32 lbl_16_rodata_264;
__declspec(section ".data") extern f32 lbl_16_rodata_268;
__declspec(section ".data") extern f32 lbl_16_rodata_270;
__declspec(section ".data") extern f32 lbl_16_rodata_27C;
__declspec(section ".data") extern f32 lbl_16_rodata_294;
__declspec(section ".data") extern f32 lbl_16_rodata_298;
__declspec(section ".data") extern f32 lbl_16_rodata_29C;
__declspec(section ".data") extern f64 lbl_16_rodata_2C8;
__declspec(section ".data") extern f64 lbl_16_rodata_2D0;
__declspec(section ".data") extern f32 lbl_16_rodata_2D8;
__declspec(section ".data") extern f32 lbl_16_rodata_2DC;
__declspec(section ".data") extern f32 lbl_16_rodata_2E0;
__declspec(section ".data") extern f32 lbl_16_rodata_2E4;
__declspec(section ".data") extern f32 lbl_16_rodata_2E8;
__declspec(section ".data") extern f32 lbl_16_rodata_2EC;
__declspec(section ".data") extern f32 lbl_16_rodata_2F0;
__declspec(section ".data") extern f32 lbl_16_rodata_2F4;
__declspec(section ".data") extern f32 lbl_16_rodata_2F8;
__declspec(section ".data") extern f32 lbl_16_rodata_2FC;
__declspec(section ".data") extern f32 lbl_16_rodata_300;
__declspec(section ".data") extern f32 lbl_16_rodata_304;
__declspec(section ".data") extern f32 lbl_16_rodata_308;
__declspec(section ".data") extern f32 lbl_16_rodata_310;
__declspec(section ".data") extern f32 lbl_16_rodata_314;
__declspec(section ".data") extern f32 lbl_16_rodata_318;
__declspec(section ".data") extern f32 lbl_16_rodata_31C;
__declspec(section ".data") extern f32 lbl_16_rodata_320;
__declspec(section ".data") extern f32 lbl_16_rodata_324;
__declspec(section ".data") extern f32 lbl_16_rodata_328;
__declspec(section ".data") extern f32 lbl_16_rodata_32C;
__declspec(section ".data") extern f32 lbl_16_rodata_330;
__declspec(section ".data") extern f32 lbl_16_rodata_334;
__declspec(section ".data") extern M2C_UNK lbl_16_rodata_70;
__declspec(section ".data") extern M2C_UNK lbl_16_rodata_B0;
__declspec(section ".data") extern M2C_UNK lbl_16_rodata_C0;
extern M2C_UNK lbl_80223470;
extern M2C_UNK lbl_80223480;
extern M2C_UNK lbl_8025B544;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A65C0;
extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_803856E8;
extern f32 lbl_80385AA8;
extern volatile f32 lbl_80385B08;
extern u8 lbl_80385C90;

    extern M2C_UNK __m2c_bw1;
void fn_16_260C(u8 *arg0, s32 arg3) {
    f32 __m2c_bw1;
    u8 sp_frame[496] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(u32 *)(sp_frame + 0x0))
#define arg_sp24 (*(u32* *)(sp_frame + 0x4))
#define arg_sp28 (*(u32 *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp3C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(s32 *)(sp_frame + 0x20))
#define arg_sp44 (*(s16 *)(sp_frame + 0x24))
#define arg_sp48 (*(u16 *)(sp_frame + 0x28))
#define arg_sp4C (*(M2C_UNK *)(sp_frame + 0x2C))
#define arg_sp54 (*(s16 *)(sp_frame + 0x34))
#define arg_sp58 (*(u16 *)(sp_frame + 0x38))
#define arg_sp5C (*(M2C_UNK *)(sp_frame + 0x3C))
#define arg_sp64 (*(s32 *)(sp_frame + 0x44))
#define arg_sp68 (*(s32 *)(sp_frame + 0x48))
#define arg_sp6C (*(M2C_UNK *)(sp_frame + 0x4C))
#define arg_sp74 (*(s32 *)(sp_frame + 0x54))
#define arg_sp78 (*(s32 *)(sp_frame + 0x58))
#define arg_sp7C (*(M2C_UNK *)(sp_frame + 0x5C))
#define arg_sp84 (*(s32 *)(sp_frame + 0x64))
#define arg_sp88 (*(s32 *)(sp_frame + 0x68))
#define arg_sp8C (*(s32 *)(sp_frame + 0x6C))
#define arg_sp90 (*(s32 *)(sp_frame + 0x70))
#define arg_sp94 (*(f32 *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_sp9C (*(f32 *)(sp_frame + 0x7C))
#define arg_spA0 (*(void* *)(sp_frame + 0x80))
#define arg_spA4 (*(s32 *)(sp_frame + 0x84))
#define arg_spA8 (*(s32 *)(sp_frame + 0x88))
#define arg_spAC (*(f32 *)(sp_frame + 0x8C))
#define arg_spB0 (*(f32 *)(sp_frame + 0x90))
#define arg_spB4 (*(f32 *)(sp_frame + 0x94))
#define arg_spC0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spC8 (*(f32 *)(sp_frame + 0xA8))
#define arg_spD0 (*(f32 *)(sp_frame + 0xB0))
#define arg_spD4 (*(f32 *)(sp_frame + 0xB4))
#define arg_spD8 (*(f32 *)(sp_frame + 0xB8))
#define arg_spE0 (*(f32 *)(sp_frame + 0xC0))
#define arg_spE4 (*(f32 *)(sp_frame + 0xC4))
#define arg_spE8 (*(f32 *)(sp_frame + 0xC8))
#define arg_spF0 (*(M2C_UNK *)(sp_frame + 0xD0))
#define arg_sp100 (*(f32 *)(sp_frame + 0xE0))
#define arg_sp104 (*(f32 *)(sp_frame + 0xE4))
#define arg_sp108 (*(f32 *)(sp_frame + 0xE8))
#define arg_sp110 (*(f32 *)(sp_frame + 0xF0))
#define arg_sp114 (*(f32 *)(sp_frame + 0xF4))
#define arg_sp118 (*(f32 *)(sp_frame + 0xF8))
#define arg_sp120 (*(f32 *)(sp_frame + 0x100))
#define arg_sp124 (*(f32 *)(sp_frame + 0x104))
#define arg_sp128 (*(f32 *)(sp_frame + 0x108))
#define arg_sp130 (*(f32 *)(sp_frame + 0x110))
#define arg_sp134 (*(f32 *)(sp_frame + 0x114))
#define arg_sp138 (*(f32 *)(sp_frame + 0x118))
#define arg_sp140 (*(M2C_UNK *)(sp_frame + 0x120))
#define arg_sp17C (*(s32 *)(sp_frame + 0x15C))

    M2C_UNK *var_r24;
    M2C_UNK *var_r26_2;
    M2C_UNK *var_r5;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f27;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 var_f27;
    f32 var_f4;
    f32 var_f4_2;
    f32 var_f4_3;
    f32 var_f6;
    f64 temp_f1_5;
    f64 temp_f1_6;
    f64 temp_f1_7;
    f64 temp_f2_2;
    f64 temp_f2_3;
    f64 temp_f2_4;
    s16 temp_r3_9;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r24;
    s32 temp_r25_3;
    s32 temp_r3;
    s32 temp_r3_10;
    s32 temp_r3_4;
    s32 temp_r3_7;
    s32 temp_r7;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r25;
    s32 var_r25_2;
    s32 var_r26;
    s32 var_r27;
    s32 var_r27_2;
    s32 var_r3;
    s32 var_r4;
    s32 var_r5_2;
    s32 var_r6;
    u8 temp_r27;
    u16 var_r3_2;
    u16 var_r4_2;
    u16 var_r6_2;
    u32 temp_r0;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r25_4;
    u32 temp_r3_11;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_r24_2;
    u32 var_r4_3;
    u8 temp_r0_6;
    u8 var_r4_4;
    u8 var_r4_5;
    u8 *temp_r25;
    u8 *temp_r25_2;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_8;
    u8 *temp_r9;
    u8 *var_r8;
    u8 *var_r9;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x318);
    if (temp_f1 > lbl_16_rodata_23C) {
        M2C_FIELD(arg0, f32 *, 0x318) = (f32) (temp_f1 - lbl_80385B08);
    }
    M2C_FIELD(arg0, f32 *, 0x31C) = (f32) (M2C_FIELD(arg0, f32 *, 0x31C) + lbl_80385B08);
    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
    switch (temp_r0) {                              /* switch 1 */
    case 0:                                         /* switch 1 */
        M2C_FIELD(arg0, u32 *, 0x34) = 1U;
        M2C_FIELD(arg0, f32 *, 0x31C) = (f32) lbl_16_rodata_23C;
        M2C_FIELD(arg0, f32 *, 0x360) = (f32) lbl_16_rodata_2DC;
        /* fallthrough */
    case 1:                                         /* switch 1 */
        var_r3 = 0;
        var_r5 = &lbl_16_rodata_C0;
        var_r6 = 0;
        var_r4 = 0;
        var_ctr = 0xD;
        do {
            temp_f2 = M2C_FIELD(arg0, f32 *, 0x88) - M2C_FIELD(var_r5, f32 *, 4);
            temp_f3 = M2C_FIELD(arg0, f32 *, 0x80) - M2C_FIELD(var_r5, f32 *, 0);
            var_f6 = (temp_f3 * temp_f3) + (temp_f2 * temp_f2);
            if (var_f6 > lbl_16_rodata_23C) {
                temp_f2_2 = __frsqrte(var_f6);
                temp_f2_3 = lbl_16_rodata_2C8 * temp_f2_2 * -(((f64) var_f6 * (temp_f2_2 * temp_f2_2)) - lbl_16_rodata_2D0);
                temp_f2_4 = lbl_16_rodata_2C8 * temp_f2_3 * -(((f64) var_f6 * (temp_f2_3 * temp_f2_3)) - lbl_16_rodata_2D0);
                var_f6 = (f32) ((f64) var_f6 * (lbl_16_rodata_2C8 * temp_f2_4 * -(((f64) var_f6 * (temp_f2_4 * temp_f2_4)) - lbl_16_rodata_2D0)));
            } else if (var_f6 < lbl_16_rodata_23C) {
                var_f6 = lbl_80385AA8;
            } else {
                arg_sp10 = var_f6;
                temp_r7 = (*( s32 *)(void *)&(arg_sp10)) & 0x7F800000;
                switch (temp_r7) {                  /* switch 2; irregular */
                case 0x7F800000:                    /* switch 2 */
                    if ((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF) {
                        var_r0 = 1;
                    } else {
                        var_r0 = 2;
                    }
                    break;
                case 0x0:                           /* switch 2 */
                    if ((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF) {
                        var_r0 = 5;
                    } else {
                        var_r0 = 3;
                    }
                    break;
                default:                            /* switch 2 */
                    var_r0 = 4;
                    break;
                }
                if (var_r0 == 1) {
                    var_f6 = lbl_80385AA8;
                }
            }
            ((s32)0);
            if (var_f6 == lbl_16_rodata_264) {
                ((s32)0);
                if (var_f6 == lbl_16_rodata_270) {
                    var_r3 += 1;
                    *(&arg_sp17C + var_r6) = var_r4;
                    var_r6 += 4;
                }
            }
            var_r5 += 8;
            var_r4 += 1;
            var_ctr -= 1;
        } while (var_ctr != 0);
        if (var_r3 > 0) {
            var_r0_2 = (&arg_sp17C)[fn_800203E4(var_r3 - 1)];
        } else {
            var_r0_2 = 0;
        }
        temp_r0_2 = var_r0_2 * 8;
        M2C_FIELD(arg0, f32 *, 0x330) = (f32) *((u8 *)&lbl_16_rodata_C0 + temp_r0_2);
        M2C_FIELD(arg0, f32 *, 0x334) = (f32) lbl_16_rodata_2D8;
        M2C_FIELD(arg0, f32 *, 0x338) = (f32) M2C_FIELD(((u8 *)&lbl_16_rodata_C0 + temp_r0_2), f32 *, 4);
        M2C_FIELD(arg0, u32 *, 0x34) = 2U;
        M2C_FIELD(arg0, f32 *, 0x31C) = (f32) lbl_16_rodata_23C;
        /* fallthrough */
    case 2:                                         /* switch 1 */
        if ((s8) M2C_FIELD(&lbl_16_bss_0, u8 *, 0x2A4) == 0) {
            M2C_FIELD(&lbl_16_bss_0, u8 *, 0x2A4) = 1U;
            M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2A0) = (f32) lbl_16_rodata_2E0;
        }
        if ((s8) M2C_FIELD(&lbl_16_bss_0, u8 *, 0x2AC) == 0) {
            M2C_FIELD(&lbl_16_bss_0, u8 *, 0x2AC) = 1U;
            M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2A8) = (f32) lbl_16_rodata_260;
        }
        if ((s8) M2C_FIELD(&lbl_16_bss_0, u8 *, 0x2B4) == 0) {
            M2C_FIELD(&lbl_16_bss_0, u8 *, 0x2B4) = 1U;
            M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2B0) = (f32) lbl_16_rodata_24C;
        }
        var_f4 = (M2C_FIELD(arg0, f32 *, 0x360) - M2C_FIELD(arg0, f32 *, 0x84)) * M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2A0);
        if (var_f4 > M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2A8)) {
            var_f4 = M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2A8);
        }
        temp_f0 = -M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2A8);
        if (var_f4 < temp_f0) {
            var_f4 = temp_f0;
        }
        temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x35C);
        temp_r3 = (s32) (var_f4 - temp_f3_2);
        if ((f32) temp_r3 > M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2B0)) {
            M2C_FIELD(arg0, f32 *, 0x35C) = (f32) (temp_f3_2 + M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2B0));
        } else if ((f32) temp_r3 < -M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2B0)) {
            M2C_FIELD(arg0, f32 *, 0x35C) = (f32) (temp_f3_2 - M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2B0));
        } else {
            M2C_FIELD(arg0, f32 *, 0x35C) = var_f4;
        }
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x35C) + M2C_FIELD(arg0, f32 *, 0x84));
        M2C_FIELD(arg0, f32 *, 0x334) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
        var_r6_2 = fn_80031F94(M2C_FIELD(arg0, f32 *, 0x330) - M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x338) - M2C_FIELD(arg0, f32 *, 0x88));
        if ((s32) var_r6_2 >= 0x8000) {
            var_r6_2 += 0xFFFF0000;
        }
        var_r4_2 = var_r6_2 - M2C_FIELD(arg0, u32 *, 0x94);
        if ((s32) var_r4_2 >= 0x8000) {
            var_r4_2 += 0xFFFF0000;
        }
        var_r4_3 = var_r4_2 / 10;
        if ((s32) var_r4_3 > 0x96) {
            var_r4_3 = 0x96;
        }
        if ((s32) var_r4_3 < -0x96) {
            var_r4_3 = -0x96U;
        }
        temp_r3_2 = M2C_FIELD(arg0, u32 *, 0x344);
        temp_r0_3 = var_r4_3 - temp_r3_2;
        if (temp_r0_3 > 0x1E) {
            M2C_FIELD(arg0, u32 *, 0x344) = (u32) (temp_r3_2 + 0x1E);
        } else if (temp_r0_3 < -0x1E) {
            M2C_FIELD(arg0, u32 *, 0x344) = (u32) (temp_r3_2 - 0x1E);
        } else {
            M2C_FIELD(arg0, u32 *, 0x344) = var_r4_3;
        }
        var_r3_2 = M2C_FIELD(arg0, u32 *, 0x344) + M2C_FIELD(arg0, u32 *, 0x94);
        if ((s32) var_r3_2 >= 0x8000) {
            var_r3_2 += 0xFFFF0000;
        }
        M2C_FIELD(arg0, u32 *, 0x94) = (u32) var_r3_2;
        M2C_FIELD(arg0, f32 *, 0x314) = fn_8015EFD0(M2C_FIELD(arg0, u32 *, 0x94) - var_r6_2);
        M2C_FIELD(arg0, f32 *, 0x314) = (f32) (M2C_FIELD(arg0, f32 *, 0x314) * lbl_16_rodata_2E4);
        fn_8015D1C4();
        fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015EAE8(arg0 + 0x370, &lbl_80223480);
        fn_8015E8DC(&arg_sp130, arg0 + 0x370, ((s32)0));
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp130);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp134);
        temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x88);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (temp_f1_2 + arg_sp138);
        if (fn_80020650(arg0 + 0x80, arg0 + 0x330, temp_f1_2) < lbl_16_rodata_244) {
            M2C_FIELD(arg0, u32 *, 0x34) = 0U;
        }
        if (((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) && ((s16) M2C_FIELD(&lbl_802A2B60, s16 *, 0x18) > 0) && (fn_8001D1FC() != -1)) {
            arg_sp8C = 0;
            arg_sp90 = -1;
            fn_800D335C((u32) &arg_sp7C, (u32) &arg_sp8C, (u32) arg0, 0x231U, (u32) ((u8 *)&lbl_16_data_0 + 0x310), 0U, 0U, 1U, lbl_16_rodata_268);
            arg_sp74 = arg_sp8C;
            arg_sp78 = arg_sp90;
            fn_800D2D78(&arg_sp74, (s32) (arg0 + 0x70));
            M2C_FIELD(arg0, u32 *, 0x34) = 7U;
            M2C_FIELD(arg0, f32 *, 0x31C) = (f32) lbl_16_rodata_23C;
        } else if ((s16) M2C_FIELD(arg0, s16 *, 0x37E) >= (s32) fn_8001F4E4((s32) (u16) M2C_FIELD(&lbl_16_data_0, s16 *, 0x214))) {
            M2C_FIELD(arg0, u32 *, 0x34) = 3U;
            M2C_FIELD(arg0, f32 *, 0x31C) = (f32) lbl_16_rodata_23C;
        }
    default:                                        /* switch 1 */
block_122:
        M2C_FIELD(arg0, f32 *, 0x3AC) = fn_800317AC(0x96, ((s32)0), ((s32)0), ((s32)0));
        M2C_FIELD(arg0, f32 *, 0x3A8) = (f32) ((M2C_FIELD(arg0, f32 *, 0x3AC) * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x3A8));
        temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x3A8);
        if (temp_f1_3 > lbl_16_rodata_27C) {
            M2C_FIELD(arg0, f32 *, 0x3A8) = (f32) (temp_f1_3 - lbl_16_rodata_27C);
        }
        if (M2C_FIELD(arg0, f32 *, 0x3AC) < lbl_16_rodata_24C) {
            M2C_FIELD(arg0, f32 *, 0x3A8) = (f32) lbl_16_rodata_23C;
        }
        fn_80160D18(1, (s32) &lbl_16_rodata_298, ((s32)0));
        temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x3D0);
        if (temp_f1_4 > lbl_16_rodata_23C) {
            M2C_FIELD(arg0, f32 *, 0x3D0) = (f32) (temp_f1_4 - lbl_80385B08);
        }
        temp_r0_4 = M2C_FIELD(arg0, u32 *, 0x34);
        var_f27 = lbl_16_rodata_304;
        if (((s32) temp_r0_4 == 4) || ((s32) temp_r0_4 >= 9)) {
            var_f27 = lbl_16_rodata_308;
            M2C_FIELD(arg0, f32 *, 0x324) = (f32) lbl_16_rodata_248;
        } else {
            if ((s32) M2C_FIELD(arg0, u32 *, 0x344) != 0) {

            }
            M2C_FIELD(arg0, f32 *, 0x324) = fn_800317AC(0x1AE, (s32) &lbl_16_rodata_24C, ((s32)0), ((s32)0));
        }
        fn_16_4EF4(arg0 + 0x100, &arg_sp130, 0, var_f27, M2C_FIELD(arg0, f32 *, 0x324));
        temp_r3_3 = fn_8001DB04(0U);
        if (temp_r3_3 != 0) {
            fn_8015D1C4();
            fn_8015D214((s32) (arg0 + 0x40));
            fn_8015DE64(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015EA1C(&arg_sp110, temp_r3_3 + 0x80, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            __m2c_bw1 = (fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            M2C_FIELD(arg0, f32 *, 0x39C) = (*( f32 *)(void *)&__m2c_bw1);
            if ((arg_sp114 > lbl_16_rodata_268) && (((s32)0), ((arg_sp114 == lbl_16_rodata_240) != 0))) {
                var_f4_2 = (arg_sp110 * arg_sp110) + (arg_sp118 * arg_sp118);
                if (var_f4_2 > lbl_16_rodata_23C) {
                    temp_f1_5 = __frsqrte(var_f4_2);
                    temp_f1_6 = lbl_16_rodata_2C8 * temp_f1_5 * -(((f64) var_f4_2 * (temp_f1_5 * temp_f1_5)) - lbl_16_rodata_2D0);
                    temp_f1_7 = lbl_16_rodata_2C8 * temp_f1_6 * -(((f64) var_f4_2 * (temp_f1_6 * temp_f1_6)) - lbl_16_rodata_2D0);
                    var_f4_2 = (f32) ((f64) var_f4_2 * (lbl_16_rodata_2C8 * temp_f1_7 * -(((f64) var_f4_2 * (temp_f1_7 * temp_f1_7)) - lbl_16_rodata_2D0)));
                } else if (var_f4_2 < lbl_16_rodata_23C) {
                    var_f4_2 = lbl_80385AA8;
                } else {
                    arg_sp14 = var_f4_2;
                    temp_r3_4 = (*( s32 *)(void *)&(arg_sp14)) & 0x7F800000;
                    switch (temp_r3_4) {            /* switch 3; irregular */
                    case 0x7F800000:                /* switch 3 */
                        if ((*( s32 *)(void *)&(arg_sp14)) & 0x7FFFFF) {
                            var_r0_3 = 1;
                        } else {
                            var_r0_3 = 2;
                        }
                        break;
                    case 0x0:                       /* switch 3 */
                        if ((*( s32 *)(void *)&(arg_sp14)) & 0x7FFFFF) {
                            var_r0_3 = 5;
                        } else {
                            var_r0_3 = 3;
                        }
                        break;
                    default:                        /* switch 3 */
                        var_r0_3 = 4;
                        break;
                    }
                    if (var_r0_3 == 1) {
                        var_f4_2 = lbl_80385AA8;
                    }
                }
                if (var_f4_2 < lbl_16_rodata_310) {
                    M2C_FIELD(arg0, f32 *, 0x364) = (f32) (M2C_FIELD(arg0, f32 *, 0x364) + lbl_80385B08);
                    if (M2C_FIELD(arg0, f32 *, 0x364) > lbl_16_rodata_260) {
                        M2C_FIELD(arg0, f32 *, 0x364) = (f32) lbl_16_rodata_260;
                    }
                } else {
                    goto block_158;
                }
            } else {
block_158:
                M2C_FIELD(arg0, f32 *, 0x364) = (f32) (M2C_FIELD(arg0, f32 *, 0x364) - lbl_80385B08);
                if (M2C_FIELD(arg0, f32 *, 0x364) < lbl_16_rodata_23C) {
                    M2C_FIELD(arg0, f32 *, 0x364) = (f32) lbl_16_rodata_23C;
                }
            }
            if ((s8) M2C_FIELD(arg0, u8 *, 0x33C) != 0) {
                ((s32)0);
                if (M2C_FIELD(arg0, f32 *, 0x364) == lbl_16_rodata_23C) {
                    M2C_FIELD(arg0, u8 *, 0x33C) = 0U;
                }
            } else {
                ((s32)0);
                if (M2C_FIELD(arg0, f32 *, 0x364) == lbl_16_rodata_244) {
                    M2C_FIELD(arg0, u8 *, 0x33C) = 1U;
                }
            }
            M2C_FIELD(arg0, f32 *, 0x390) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0x80);
            M2C_FIELD(arg0, f32 *, 0x394) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0x84);
            M2C_FIELD(arg0, f32 *, 0x398) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0x88);
        } else {
            M2C_FIELD(arg0, f32 *, 0x364) = (f32) lbl_16_rodata_23C;
            M2C_FIELD(arg0, f32 *, 0x390) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
            M2C_FIELD(arg0, f32 *, 0x394) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0x398) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
            M2C_FIELD(arg0, f32 *, 0x39C) = (f32) lbl_16_rodata_314;
        }
        M2C_FIELD(arg0, s8 *, 0x340) = 0;
        M2C_FIELD(arg0, u8 *, 0x341) = 0U;
        M2C_FIELD(arg0, u8 *, 0x33F) = 0U;
        temp_r0_5 = M2C_FIELD(arg0, u32 *, 0x34);
        if ((s32) temp_r0_5 == 0xA) {
            M2C_FIELD(arg0, u8 *, 0x33F) = 4U;
        } else if ((s32) temp_r0_5 == 0xB) {
            M2C_FIELD(arg0, u8 *, 0x33F) = 5U;
        } else if ((s32) temp_r0_5 >= 0xC) {
            M2C_FIELD(arg0, u8 *, 0x33F) = 6U;
        } else if (((s8) M2C_FIELD(arg0, u8 *, 0x33C) != 0) && ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0)) {
            temp_f1_8 = M2C_FIELD(arg0, f32 *, 0x320);
            if (temp_f1_8 > lbl_16_rodata_23C) {
                M2C_FIELD(arg0, f32 *, 0x320) = (f32) (temp_f1_8 - lbl_80385B08);
                M2C_FIELD(arg0, u8 *, 0x33F) = 1U;
                M2C_FIELD(arg0, s8 *, 0x340) = 1;
            } else {
                M2C_FIELD(arg0, u8 *, 0x341) = 1U;
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0x328) = (f32) lbl_16_rodata_260;
        }
        temp_f1_9 = M2C_FIELD(arg0, f32 *, 0x328);
        if (temp_f1_9 > lbl_16_rodata_23C) {
            M2C_FIELD(arg0, f32 *, 0x328) = (f32) (temp_f1_9 - lbl_80385B08);
        }
        var_r8 = arg0;
        var_r9 = (u8 *)&lbl_16_data_0 + 0x330;
        var_ctr_2 = 2;
        do {
            M2C_FIELD(var_r9, f32 *, 4) = (f32) ((lbl_16_rodata_318 + (f32) M2C_FIELD(var_r8, s32 *, 0x170)) / lbl_16_rodata_31C);
            if (M2C_FIELD(var_r9, f32 *, 4) > lbl_16_rodata_27C) {
                M2C_FIELD(var_r9, f32 *, 4) = (f32) lbl_16_rodata_27C;
            }
            if (M2C_FIELD(var_r9, f32 *, 4) < lbl_16_rodata_25C) {
                M2C_FIELD(var_r9, f32 *, 4) = (f32) lbl_16_rodata_25C;
            }
            M2C_FIELD(var_r9, f32 *, 0x10) = (f32) ((lbl_16_rodata_318 + (f32) M2C_FIELD(var_r8, s32 *, 0x1E0)) / lbl_16_rodata_31C);
            temp_r9 = var_r9 + 0xC;
            if (M2C_FIELD(var_r9, f32 *, 0x10) > lbl_16_rodata_27C) {
                M2C_FIELD(temp_r9, f32 *, 4) = (f32) lbl_16_rodata_27C;
            }
            if (M2C_FIELD(temp_r9, f32 *, 4) < lbl_16_rodata_25C) {
                M2C_FIELD(temp_r9, f32 *, 4) = (f32) lbl_16_rodata_25C;
            }
            var_r8 += 0xE0;
            var_r9 = temp_r9 + 0xC;
            var_ctr_2 -= 1;
        } while (var_ctr_2 != 0);
        var_r26 = 0;
        var_r24 = &lbl_16_rodata_128;
        arg_sp100 = M2C_FIELD(&lbl_802A2B50, f32 *, 0);
        arg_sp104 = M2C_FIELD(&lbl_802A2B50, f32 *, 4);
        arg_sp108 = M2C_FIELD(&lbl_802A2B50, f32 *, 8);
        do {
            temp_r25 = (u8 *)&lbl_16_data_0 + 0x330;
            temp_r27 = (s8) M2C_FIELD(var_r24, u8 *, 2);
            temp_r25_2 = temp_r25 + ((s8) M2C_FIELD(var_r24, u8 *, 0) * 0xC);
            fn_8015E8A8(&arg_spE0, temp_r25_2, temp_r25 + ((s8) M2C_FIELD(var_r24, u8 *, 1) * 0xC));
            fn_8015E8A8(&arg_spF0, temp_r25_2, (u8 *)&lbl_16_data_0 + 0x330 + (temp_r27 * 0xC));
            fn_80032148(&arg_spE0, &arg_spE0, &arg_spF0);
            var_r26 += 1;
            var_r24 += 3;
            arg_sp100 += arg_spE0;
            arg_sp104 += arg_spE4;
            arg_sp108 += arg_spE8;
        } while (var_r26 < 4);
        fn_8015E904(&arg_sp100, &arg_sp100);
        M2C_FIELD(arg0, f32 *, 0x300) = arg_sp100;
        M2C_FIELD(arg0, f32 *, 0x304) = arg_sp104;
        M2C_FIELD(arg0, f32 *, 0x308) = arg_sp108;
        temp_r0_6 = M2C_FIELD(arg0, u8 *, 0x33F);
        switch ((s8) temp_r0_6) {                   /* switch 4; irregular */
        case 6:                                     /* switch 4 */
            break;
        case 1:                                     /* switch 4 */
            M2C_FIELD(arg0, f32 *, 0x3C0) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 0);
            M2C_FIELD(arg0, f32 *, 0x3C4) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0x3C8) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 8);
            M2C_FIELD(arg0, f32 *, 0x3A4) = (f32) lbl_16_rodata_320;
            break;
        case 4:                                     /* switch 4 */
            M2C_FIELD(arg0, f32 *, 0x3C0) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 0);
            M2C_FIELD(arg0, f32 *, 0x3C4) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0x3C8) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 8);
            M2C_FIELD(arg0, f32 *, 0x3C0) = (f32) (lbl_16_rodata_324 * (f32) (fn_800203E4(0x64) - 0x32));
            M2C_FIELD(arg0, f32 *, 0x3C8) = (f32) (lbl_16_rodata_324 * (f32) (fn_800203E4(0x64) - 0x32));
            fn_8015E8DC(&arg_sp130, arg0 + 0x2F0, (s32) &lbl_80385B08);
            temp_r3_5 = arg0 + 0x3C0;
            M2C_FIELD(arg0, f32 *, 0x3C0) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C0) - arg_sp130);
            M2C_FIELD(arg0, f32 *, 0x3C4) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C4) - arg_sp134);
            M2C_FIELD(arg0, f32 *, 0x3C8) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C8) - arg_sp138);
            fn_8015E904(temp_r3_5, temp_r3_5);
            M2C_FIELD(arg0, f32 *, 0x3A4) = (f32) lbl_16_rodata_328;
            break;
        case 5:                                     /* switch 4 */
            fn_8015E8DC(&arg_sp130, arg0 + 0x2F0, (s32) &lbl_16_rodata_32C);
            temp_r3_6 = arg0 + 0x3C0;
            M2C_FIELD(arg0, f32 *, 0x3C0) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C0) + arg_sp130);
            M2C_FIELD(arg0, f32 *, 0x3C4) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C4) + arg_sp134);
            M2C_FIELD(arg0, f32 *, 0x3C8) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C8) + arg_sp138);
            fn_8015E904(temp_r3_6, temp_r3_6);
            break;
        case 0:                                     /* switch 4 */
            if ((s8) M2C_FIELD(arg0, u8 *, 0x341) != 0) {
                M2C_FIELD(arg0, f32 *, 0x350) = (f32) (M2C_FIELD(arg0, f32 *, 0x350) + lbl_80385B08);
                if (M2C_FIELD(arg0, f32 *, 0x350) > lbl_16_rodata_27C) {
                    M2C_FIELD(arg0, f32 *, 0x350) = (f32) lbl_16_rodata_27C;
                }
            } else {
                M2C_FIELD(arg0, f32 *, 0x350) = (f32) -((lbl_16_rodata_260 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x350));
                if (M2C_FIELD(arg0, f32 *, 0x350) < lbl_16_rodata_23C) {
                    M2C_FIELD(arg0, f32 *, 0x350) = (f32) lbl_16_rodata_23C;
                    M2C_FIELD(arg0, s32 *, 0x348) = 0;
                }
            }
            M2C_FIELD(arg0, s32 *, 0x34C) = (s32) (lbl_16_rodata_330 * M2C_FIELD(arg0, f32 *, 0x350));
            if ((s32) M2C_FIELD(arg0, s32 *, 0x34C) > 0x1000) {
                M2C_FIELD(arg0, s32 *, 0x34C) = 0x1000;
            }
            var_r25 = (s32) (lbl_16_rodata_334 * M2C_FIELD(arg0, f32 *, 0x350));
            if (var_r25 > 0x1C00) {
                var_r25 = 0x1C00;
            }
            M2C_FIELD(arg0, s32 *, 0x348) = (s32) ((M2C_FIELD(arg0, s32 *, 0x348) + M2C_FIELD(arg0, s32 *, 0x34C)) & 0x1FFFF);
            temp_r3_7 = M2C_FIELD(arg0, s32 *, 0x348);
            temp_r24 = (s32) ((f32) var_r25 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x348)));
            temp_r25_3 = (s32) ((f32) var_r25 * fn_8015F068((s32) (((u32) temp_r3_7 >> 0x1FU) + temp_r3_7) >> 1));
            fn_8015D1C4();
            temp_ret = fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_ret_2 = fn_8015D2A4((u32) temp_r24, (u32) (u64) temp_ret, ((s32)0), (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015D660((u32) temp_r25_3, (u32) (u64) temp_ret_2, ((s32)0), (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015EAE8(&arg_spD0, &lbl_80223470);
            M2C_FIELD(arg0, f32 *, 0x3C0) = arg_spD0;
            M2C_FIELD(arg0, f32 *, 0x3C4) = arg_spD4;
            M2C_FIELD(arg0, f32 *, 0x3C8) = arg_spD8;
            if ((s8) M2C_FIELD(arg0, u8 *, 0x341) != 0) {
                M2C_FIELD(arg0, f32 *, 0x3A4) = (f32) lbl_16_rodata_320;
            } else {
                M2C_FIELD(arg0, f32 *, 0x3A4) = (f32) lbl_16_rodata_23C;
            }
            break;
        }
        M2C_FIELD(arg0, f32 *, 0x3A0) = fn_800317AC(0x96, ((s32)0), ((s32)0), ((s32)0));
        if (M2C_FIELD(arg0, f32 *, 0x3A0) < lbl_16_rodata_23C) {
            M2C_FIELD(arg0, f32 *, 0x3A0) = (f32) lbl_16_rodata_23C;
        }
        if (M2C_FIELD(arg0, f32 *, 0x3A0) > lbl_16_rodata_244) {
            M2C_FIELD(arg0, f32 *, 0x3A0) = (f32) lbl_16_rodata_244;
        }
        temp_r3_8 = arg0 + 0x300;
        fn_8015E8DC(temp_r3_8, temp_r3_8, ((s32)0));
        fn_8015E8DC(&arg_spC0, arg0 + 0x3C0, ((s32)0));
        M2C_FIELD(arg0, f32 *, 0x300) = (f32) (M2C_FIELD(arg0, f32 *, 0x300) + arg_spC0);
        M2C_FIELD(arg0, f32 *, 0x304) = (f32) (M2C_FIELD(arg0, f32 *, 0x304) + arg_spC4);
        M2C_FIELD(arg0, f32 *, 0x308) = (f32) (M2C_FIELD(arg0, f32 *, 0x308) + arg_spC8);
        M2C_FIELD(arg0, u32 *, 0x98) = fn_8015F1BC(arg_sp100, arg_sp104, ((s32)0));
        fn_8015D1C4();
        fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015EAE8(arg0 + 0x2F0, &lbl_80223480);
        fn_80032044(arg0 + 0x40, arg0 + 0x300, arg0 + 0x2F0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        M2C_FIELD(arg0, f32 *, 0x4C) = (f32) lbl_16_rodata_23C;
        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) lbl_16_rodata_23C;
        M2C_FIELD(arg0, f32 *, 0x6C) = (f32) lbl_16_rodata_23C;
        M2C_FIELD(arg0, f32 *, 0x7C) = (f32) lbl_16_rodata_244;
        M2C_FIELD(arg0, f32 *, 0x70) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
        M2C_FIELD(arg0, f32 *, 0x74) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0x78) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
        M2C_FIELD(&lbl_802A65C0, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
        M2C_FIELD(&lbl_802A65C0, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
        M2C_FIELD(&lbl_802A65C0, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
        temp_r3_9 = M2C_FIELD(arg0, s16 *, 0x37C);
        if (temp_r3_9 != 0) {
            M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) - temp_r3_9);
            if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) < 0) {
                M2C_FIELD(arg0, s16 *, 0xDE) = 0;
            }
            M2C_FIELD(arg0, s16 *, 0x37C) = 0;
        }
        if ((s16) M2C_FIELD(arg0, s16 *, 0x380) < (s16) M2C_FIELD(arg0, s16 *, 0x37E)) {
            memcpy(&arg_sp140, &lbl_8025B544 + 0x34, 0x3C);
            arg_sp1C = 0;
            arg_sp20 = -1U;
            var_r26_2 = &arg_sp140;
            var_r27 = 0;
            do {
                fn_800D335C((u32) &arg_sp24, (u32) &arg_sp1C, (u32) arg0, 0x2A0U, 0U, 0U, 0U, 1U, lbl_16_rodata_244);
                var_r4_4 = 0;
                if ((arg_sp24 != NULL) && ((u32) *arg_sp24 == arg_sp28)) {
                    var_r4_4 = 1;
                }
                if (var_r4_4 != 0) {
                    arg_sp2C = arg_sp1C;
                    arg_sp30 = arg_sp20;
                    fn_800D32DC(&arg_sp2C, 0, (s32) (&lbl_803856E8 + 8), arg_sp1C);
                    arg_sp18 = M2C_FIELD(var_r26_2, s32 *, 0);
                    arg_sp34 = arg_sp1C;
                    arg_sp38 = arg_sp20;
                    fn_800D1834(&arg_sp34, &arg_sp18, -1);
                    arg_sp3C = arg_sp1C;
                    arg_sp40 = arg_sp20;
                    fn_800D1680(&arg_sp3C, -1, arg_sp1C);
                    var_r5_2 = arg_sp1C;
                    var_r4_5 = 0;
                    if (((u32) var_r5_2 != 0U) && ((u32) M2C_FIELD(var_r5_2, M2C_UNK *, 0) == arg_sp20)) {
                        var_r4_5 = 1;
                    }
                    if (var_r4_5 != 0) {

                    } else {
                        var_r5_2 = 0;
                    }
                    temp_r25_4 = M2C_FIELD(var_r5_2, u32 *, 0x1D8);
                    fn_800EF924(temp_r25_4, 4U, (u32) &lbl_16_rodata_B0, (u32) ((u8 *)&lbl_16_bss_0 + 0x260), ((s32)0));
                    fn_800EFBD0((void *) temp_r25_4, 0, ((s32)0), ((s32)0));
                    fn_800EF830(temp_r25_4, M2C_FIELD(var_r26_2, f32 *, 0xC), M2C_FIELD(var_r26_2, f32 *, 0x10));
                }
                var_r27 += 1;
                var_r26_2 += 0x14;
            } while (var_r27 < 3);
            M2C_FIELD(arg0, f32 *, 0x3D0) = (f32) lbl_16_rodata_244;
        }
        M2C_FIELD(arg0, s16 *, 0x380) = (s16) M2C_FIELD(arg0, s16 *, 0x37E);
        if ((s16) M2C_FIELD(arg0, s16 *, 0xE0) > 0) {
            fn_800FCC9C(0x43300000);
        }
        fn_800FE83C((s32) M2C_FIELD(arg0, u32 *, 0x94), 0x15, ((s32)0), ((s32)0), ((s32)0));
        fn_11_3C2AC(M2C_FIELD(arg0, u32 *, 0x34), (s8) M2C_FIELD(arg0, u8 *, 0x33C), &lbl_16_rodata_250, (f32) M2C_FIELD(arg0, s16 *, 0xDE) / (f32) M2C_FIELD(arg0, s16 *, 0xE0), (f32) M2C_FIELD(arg0, s16 *, 0x37E) / (f32) M2C_FIELD(&lbl_16_data_0, s16 *, 0x214));
        return;
    case 3:                                         /* switch 1 */
        M2C_FIELD(arg0, f32 *, 0x374) = (f32) lbl_16_rodata_240;
        M2C_FIELD(arg0, f32 *, 0x318) = (f32) M2C_FIELD(((u8 *)&lbl_16_rodata_70 + (lbl_80385C90 * 0x10)), f32 *, 0xC);
        M2C_FIELD(arg0, s16 *, 0x382) = (s16) (M2C_FIELD(arg0, s16 *, 0x382) + 1);
        M2C_FIELD(arg0, f32 *, 0x3B0) = (f32) lbl_16_rodata_23C;
        M2C_FIELD(arg0, u32 *, 0x34) = 4U;
        M2C_FIELD(arg0, f32 *, 0x31C) = (f32) lbl_16_rodata_23C;
        /* fallthrough */
    case 4:                                         /* switch 1 */
        M2C_FIELD(arg0, f32 *, 0x374) = (f32) -((lbl_16_rodata_2E8 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x374));
        fn_8015E8DC(&arg_sp120, arg0 + 0x370, (s32) &lbl_80385B08);
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp120);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp124);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp128);
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0x84) == lbl_16_rodata_29C) {
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) lbl_16_rodata_29C;
            M2C_FIELD(arg0, f32 *, 0x374) = (f32) -M2C_FIELD(arg0, f32 *, 0x374);
            M2C_FIELD(arg0, f32 *, 0x370) = (f32) (M2C_FIELD(arg0, f32 *, 0x370) * lbl_16_rodata_248);
            M2C_FIELD(arg0, f32 *, 0x374) = (f32) (M2C_FIELD(arg0, f32 *, 0x374) * lbl_16_rodata_248);
            M2C_FIELD(arg0, f32 *, 0x378) = (f32) (M2C_FIELD(arg0, f32 *, 0x378) * lbl_16_rodata_248);
            if (M2C_FIELD(arg0, f32 *, 0x374) > lbl_16_rodata_27C) {
                arg_spAC = M2C_FIELD(arg0, f32 *, 0x80);
                arg_spB0 = lbl_16_rodata_23C;
                arg_spB4 = M2C_FIELD(arg0, f32 *, 0x88);
                arg_sp54 = 0;
                arg_sp54 = (s16) M2C_FIELD(arg0, u32 *, 0x94);
                arg_sp58 = 0;
                fn_800D335C((u32) &arg_sp5C, 0U, (u32) arg0, 0xC2U, (u32) &arg_spAC, (u32) &arg_sp54, 0U, 1U, lbl_16_rodata_244);
            }
        }
        ((s32)0);
        if ((M2C_FIELD(arg0, f32 *, 0x318) == lbl_16_rodata_23C) || ((s8) M2C_FIELD(arg0, u8 *, 0x33C) != 0)) {
            M2C_FIELD(arg0, f32 *, 0x318) = (f32) lbl_16_rodata_298;
            M2C_FIELD(arg0, u32 *, 0x34) = 5U;
            M2C_FIELD(arg0, f32 *, 0x31C) = (f32) lbl_16_rodata_23C;
        }
        goto block_122;
    case 5:                                         /* switch 1 */
        M2C_FIELD(arg0, f32 *, 0x318) = (f32) lbl_16_rodata_244;
        M2C_FIELD(arg0, f32 *, 0x35C) = (f32) lbl_16_rodata_23C;
        M2C_FIELD(arg0, f32 *, 0x360) = (f32) lbl_16_rodata_2DC;
        M2C_FIELD(arg0, f32 *, 0x320) = (f32) M2C_FIELD(&lbl_16_data_0, f32 *, 0x218);
        M2C_FIELD(arg0, f32 *, 0x3B0) = (f32) lbl_16_rodata_244;
        M2C_FIELD(arg0, s16 *, 0x37E) = 0;
        M2C_FIELD(arg0, u32 *, 0x34) = 6U;
        M2C_FIELD(arg0, f32 *, 0x31C) = (f32) lbl_16_rodata_23C;
        goto block_122;
    case 6:                                         /* switch 1 */
        M2C_FIELD(arg0, f32 *, 0x318) = (f32) (M2C_FIELD(arg0, f32 *, 0x318) - lbl_80385B08);
        if ((s8) M2C_FIELD(&lbl_16_bss_0, u8 *, 0x2A4) == 0) {
            M2C_FIELD(&lbl_16_bss_0, u8 *, 0x2A4) = 1U;
            M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2A0) = (f32) lbl_16_rodata_2E0;
        }
        if ((s8) M2C_FIELD(&lbl_16_bss_0, u8 *, 0x2AC) == 0) {
            M2C_FIELD(&lbl_16_bss_0, u8 *, 0x2AC) = 1U;
            M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2A8) = (f32) lbl_16_rodata_260;
        }
        if ((s8) M2C_FIELD(&lbl_16_bss_0, u8 *, 0x2B4) == 0) {
            M2C_FIELD(&lbl_16_bss_0, u8 *, 0x2B4) = 1U;
            M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2B0) = (f32) lbl_16_rodata_24C;
        }
        var_f4_3 = (M2C_FIELD(arg0, f32 *, 0x360) - M2C_FIELD(arg0, f32 *, 0x84)) * M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2A0);
        if (var_f4_3 > M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2A8)) {
            var_f4_3 = M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2A8);
        }
        temp_f0_2 = -M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2A8);
        if (var_f4_3 < temp_f0_2) {
            var_f4_3 = temp_f0_2;
        }
        temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x35C);
        temp_r3_10 = (s32) (var_f4_3 - temp_f3_3);
        if ((f32) temp_r3_10 > M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2B0)) {
            M2C_FIELD(arg0, f32 *, 0x35C) = (f32) (temp_f3_3 + M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2B0));
        } else if ((f32) temp_r3_10 < -M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2B0)) {
            M2C_FIELD(arg0, f32 *, 0x35C) = (f32) (temp_f3_3 - M2C_FIELD(&lbl_16_bss_0, f32 *, 0x2B0));
        } else {
            M2C_FIELD(arg0, f32 *, 0x35C) = var_f4_3;
        }
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x35C) + M2C_FIELD(arg0, f32 *, 0x84));
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0x318) == lbl_16_rodata_23C) {
            M2C_FIELD(arg0, u32 *, 0x34) = 0U;
            M2C_FIELD(arg0, f32 *, 0x31C) = (f32) lbl_16_rodata_23C;
        }
        goto block_122;
    case 7:                                         /* switch 1 */
        M2C_FIELD(arg0, f32 *, 0x318) = (f32) lbl_16_rodata_260;
        M2C_FIELD(arg0, u32 *, 0x34) = 8U;
        M2C_FIELD(arg0, f32 *, 0x31C) = (f32) lbl_16_rodata_23C;
        /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
        temp_r3_11 = temp_ret_3;
        if (temp_r3_11 != 0) {
            fn_8002010C(temp_r3_11, 1U, (*( f32 *)(void *)&(temp_ret_3)), ((s32)0));
            M2C_FIELD(temp_r3_11, M2C_UNK **, 0x20) = (int *) (&fn_16_1DC);
            var_r25_2 = 0;
            M2C_FIELD(temp_r3_11, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_11, u8 *, 0xB0) | 0x80);
            var_r27_2 = 0;
            temp_f29 = lbl_16_rodata_24C;
            var_r24_2 = temp_r3_11;
            temp_f30 = lbl_16_rodata_258;
            temp_f31 = lbl_16_rodata_25C;
            do {
                var_r25_2 += (u16) (fn_800203E4(0x4000) + 0x2000);
                temp_f27 = (temp_f29 * (f32) fn_800203E4(0x1F4)) + temp_f30;
                M2C_FIELD(var_r24_2, f32 *, 0xD0) = (f32) (temp_f27 * fn_8015EFD0(var_r25_2));
                M2C_FIELD(var_r24_2, f32 *, 0xD4) = temp_f31;
                var_r27_2 += 1;
                M2C_FIELD(var_r24_2, f32 *, 0xD8) = (f32) (temp_f27 * fn_8015F068(var_r25_2));
                var_r24_2 += 0xC;
            } while (var_r27_2 < 4);
            M2C_FIELD(temp_r3_11, void **, 0x100) = arg0;
            if (arg0 != NULL) {
                M2C_FIELD(temp_r3_11, s32 *, 0x104) = (s32) M2C_FIELD(arg0, s32 *, 0);
            }
            M2C_FIELD(temp_r3_11, f32 *, 0xC0) = (f32) lbl_16_rodata_260;
        }
        goto block_122;
    case 8:                                         /* switch 1 */
        M2C_FIELD(arg0, f32 *, 0x318) = (f32) (M2C_FIELD(arg0, f32 *, 0x318) - lbl_80385B08);
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0x318) == lbl_16_rodata_23C) {
            M2C_FIELD(arg0, f32 *, 0x374) = (f32) lbl_16_rodata_268;
            fn_8001CEEC();
            arg_spA4 = (int) (arg0 + 0x80);
            arg_spA0 = arg0;
            arg_spA8 = (int) (arg0 + 0x90);
            fn_8003E14C(0U, (u32) ((u8 *)&lbl_16_data_0 + 0x478), (u32) &arg_spA0, lbl_16_rodata_23C);
            M2C_FIELD(arg0, u32 *, 0x34) = 9U;
            M2C_FIELD(arg0, f32 *, 0x31C) = (f32) lbl_16_rodata_23C;
            M2C_FIELD(arg0, f32 *, 0x3D4) = (f32) lbl_16_rodata_294;
        }
        goto block_122;
    case 9:                                         /* switch 1 */
        M2C_FIELD(arg0, f32 *, 0x374) = (f32) -((lbl_16_rodata_2EC * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x374));
        if (M2C_FIELD(arg0, f32 *, 0x84) < lbl_16_rodata_2F0) {
            M2C_FIELD(arg0, u32 *, 0x34) = 0xAU;
            M2C_FIELD(arg0, f32 *, 0x31C) = (f32) lbl_16_rodata_23C;
            M2C_FIELD(arg0, f32 *, 0x3B0) = (f32) lbl_16_rodata_294;
        }
        fn_8015E8DC(&arg_sp130, arg0 + 0x370, (s32) &lbl_80385B08);
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp130);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp134);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp138);
        goto block_122;
    case 10:                                        /* switch 1 */
        M2C_FIELD(arg0, f32 *, 0x374) = fn_800317AC(0xDC, (s32) &lbl_16_rodata_2F4, (s32) &lbl_80385B08, arg3);
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0x374) == lbl_16_rodata_2F8) {
            arg_sp84 = 0;
            arg_sp88 = -1;
            fn_800D335C((u32) &arg_sp6C, (u32) &arg_sp84, (u32) arg0, 0x233U, (u32) ((u8 *)&lbl_16_data_0 + 0x31C), 0U, 0U, 1U, lbl_16_rodata_27C);
            arg_sp64 = arg_sp84;
            arg_sp68 = arg_sp88;
            fn_800D2D78(&arg_sp64, (s32) (arg0 + 0x70));
            M2C_FIELD(arg0, f32 *, 0x374) = (f32) lbl_16_rodata_23C;
            M2C_FIELD(arg0, f32 *, 0x3B0) = (f32) lbl_16_rodata_23C;
            M2C_FIELD(arg0, u32 *, 0x34) = 0xBU;
            M2C_FIELD(arg0, f32 *, 0x31C) = (f32) lbl_16_rodata_23C;
            fn_8009145C(0x60U, (u32) (arg0 + 0x70), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_16_rodata_244, lbl_16_rodata_23C);
        }
        fn_8015E8DC(&arg_sp130, arg0 + 0x370, (s32) &lbl_80385B08);
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp130);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp134);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp138);
        goto block_122;
    case 13:                                        /* switch 1 */
        if (M2C_FIELD(arg0, f32 *, 0x31C) > lbl_16_rodata_244) {
            fn_8001CECC();
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 8U) {
                fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                return;
            }
        }
    case 11:                                        /* switch 1 */
        M2C_FIELD(arg0, f32 *, 0x374) = (f32) -((lbl_16_rodata_2FC * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x374));
        fn_8015E8DC(&arg_sp130, arg0 + 0x370, (s32) &lbl_80385B08);
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp130);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp134);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp138);
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0x84) == lbl_16_rodata_29C) {
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) lbl_16_rodata_29C;
            M2C_FIELD(arg0, f32 *, 0x374) = (f32) -M2C_FIELD(arg0, f32 *, 0x374);
            M2C_FIELD(arg0, f32 *, 0x370) = (f32) (M2C_FIELD(arg0, f32 *, 0x370) * lbl_16_rodata_300);
            M2C_FIELD(arg0, f32 *, 0x374) = (f32) (M2C_FIELD(arg0, f32 *, 0x374) * lbl_16_rodata_300);
            M2C_FIELD(arg0, f32 *, 0x378) = (f32) (M2C_FIELD(arg0, f32 *, 0x378) * lbl_16_rodata_300);
            if ((s32) M2C_FIELD(arg0, u32 *, 0x34) == 0xB) {
                fn_800211C0((u32) arg0, 0U, 0x22U);
                M2C_FIELD(arg0, u32 *, 0x34) = 0xDU;
                M2C_FIELD(arg0, f32 *, 0x31C) = (f32) lbl_16_rodata_23C;
            }
            if (M2C_FIELD(arg0, f32 *, 0x374) > lbl_16_rodata_27C) {
                arg_sp94 = M2C_FIELD(arg0, f32 *, 0x80);
                arg_sp98 = lbl_16_rodata_23C;
                arg_sp9C = M2C_FIELD(arg0, f32 *, 0x88);
                arg_sp44 = 0;
                arg_sp44 = (s16) M2C_FIELD(arg0, u32 *, 0x94);
                arg_sp48 = 0;
                fn_800D335C((u32) &arg_sp4C, 0U, (u32) arg0, 0xC2U, (u32) &arg_sp94, (u32) &arg_sp44, 0U, 1U, lbl_16_rodata_244);
            }
        }
        goto block_122;
    }
}
