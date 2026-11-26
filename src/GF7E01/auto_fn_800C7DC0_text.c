#include "types.h"

extern u8 lbl_803854D8;
extern const f32 lbl_80389204;
extern f32 lbl_80389208;
extern const f32 lbl_8038920C;
extern f32 lbl_8038921C;
extern const f32 lbl_80389220;
extern f32 lbl_8038922C;
extern const f32 lbl_80389230;
extern const f32 lbl_80389270;
extern const f32 lbl_8038927C;
extern f32 lbl_80389294;
extern f32 lbl_80389298;
extern const f32 lbl_8038929C;
extern const f32 lbl_803892A0;
extern f32 lbl_803892A4;
extern const f32 lbl_803892A8;
extern const f32 lbl_803892AC;
extern const f32 lbl_803892B0;
extern f32 lbl_803892B4;
extern f32 lbl_803892B8;
extern f32 lbl_803892BC;
extern const f32 lbl_803892C0;
extern const f32 lbl_803892C4;
extern const f32 lbl_803892C8;
extern const f32 lbl_803892CC;
extern const f32 lbl_803892D0;
extern f32 lbl_803892D4;
extern f32 lbl_803892D8;
extern f32 lbl_803892DC;
extern const f32 lbl_803892E0;
extern const f32 lbl_803892E4;

u32 fn_800C7DC0(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 __m2c_bw1;
    u8 sp_frame[3280] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp8 (*(s32 *)(sp_frame - 0x18))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp3C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(s32 *)(sp_frame + 0x30))
#define arg_sp54 (*(s32 *)(sp_frame + 0x34))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spC0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spCE0 (*(s32 *)(sp_frame + 0xCC0))
#define arg_spCE4 (*(s32 *)(sp_frame + 0xCC4))
#define arg_spCE8 (*(s32 *)(sp_frame + 0xCC8))
#define arg_spCEC (*(s32 *)(sp_frame + 0xCCC))

    f32 *var_r5;
    f32 *var_r5_3;
    f32 *var_r5_5;
    f32 *var_r5_6;
    f32 *var_r5_7;
    f32 *var_r5_8;
    f32 *var_r5_9;
    f32 *var_r6;
    f32 *var_r7;
    f32 *var_r7_2;
    f32 *var_r8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f9;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r29;
    s32 temp_r30;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r4_10;
    s32 temp_r4_11;
    s32 temp_r4_12;
    s32 temp_r4_13;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r4_6;
    s32 temp_r4_7;
    s32 temp_r4_8;
    s32 temp_r4_9;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_3;
    s32 temp_r6_4;
    s32 temp_r6_5;
    s32 var_ctr;
    s32 var_ctr_10;
    s32 var_ctr_11;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_ctr_5;
    s32 var_ctr_6;
    s32 var_ctr_7;
    s32 var_ctr_8;
    s32 var_ctr_9;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r4_3;
    s32 var_r4_4;
    s32 var_r4_5;
    s32 var_r4_6;
    s32 var_r5_2;
    s32 var_r5_4;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r7_3;
    u8 *temp_r27;
    u8 *temp_r28;
    u8 *temp_p;

    fn_800A16B4(1);
    arg_sp8 = 0x01000714;
    fn_800A1460(0x10003A28U, 0x140U, 0xF0U, 4U, 0x24U, 0x26U, 0x8000U, 4U, lbl_8038922C, lbl_80389208, lbl_80389294, lbl_80389298, lbl_8038920C, lbl_8038920C, lbl_8038921C, lbl_8038921C);
    arg_sp10 = lbl_8038920C;
    var_r5 = &arg_sp60;
    arg_sp14 = lbl_8038920C;
    arg_sp18 = lbl_80389220;
    arg_sp20 = lbl_8038920C;
    arg_sp24 = lbl_8038920C;
    arg_sp28 = lbl_8038921C;
    arg_sp2C = lbl_8038921C;
    arg_sp30 = lbl_80389208;
    arg_sp34 = lbl_80389208;
    arg_sp38 = 0;
    arg_sp3C = 0;
    arg_sp40 = lbl_80389208;
    arg_sp44 = lbl_80389208;
    arg_sp48 = lbl_80389208;
    arg_sp50 = 0x01020714;
    var_ctr = 0xA;
    do {
        M2C_FIELD(var_r5, f32 *, 0x10) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0xC) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 8) = (f32) lbl_8038922C;
        M2C_FIELD(var_r5, f32 *, 0x30) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0x2C) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0x28) = (f32) lbl_8038922C;
        M2C_FIELD(var_r5, f32 *, 0x50) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0x4C) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0x48) = (f32) lbl_8038922C;
        M2C_FIELD(var_r5, f32 *, 0x70) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0x6C) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0x68) = (f32) lbl_8038922C;
        M2C_FIELD(var_r5, f32 *, 0x90) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0x8C) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0x88) = (f32) lbl_8038922C;
        M2C_FIELD(var_r5, f32 *, 0xB0) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0xAC) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0xA8) = (f32) lbl_8038922C;
        M2C_FIELD(var_r5, f32 *, 0xD0) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0xCC) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0xC8) = (f32) lbl_8038922C;
        M2C_FIELD(var_r5, f32 *, 0xF0) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0xEC) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0xE8) = (f32) lbl_8038922C;
        M2C_FIELD(var_r5, f32 *, 0x110) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0x10C) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0x108) = (f32) lbl_8038922C;
        M2C_FIELD(var_r5, f32 *, 0x130) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0x12C) = (f32) lbl_80389208;
        M2C_FIELD(var_r5, f32 *, 0x128) = (f32) lbl_8038922C;
        var_r5 += 0x50;
    } while (--var_ctr);
    arg_sp3C = 0;
    arg_sp54 = 0x10003A26;
    arg_sp38 = 0;
    arg_sp60 = lbl_8038929C;
    arg_sp64 = lbl_8038929C;
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 1);
    arg_sp28 = lbl_8038921C;
    var_r6 = &arg_sp60;
    arg_sp2C = lbl_8038921C;
    arg_sp40 = lbl_80389208;
    arg_sp44 = lbl_80389208;
    arg_sp48 = lbl_80389208;
    arg_sp4C = lbl_80389204;
    arg_sp54 = 0x10003A26;
    arg_sp3C = arg_sp38 = var_r5_2 = 0;
    for (var_ctr_2 = 0x49; var_ctr_2 > 0; var_ctr_2--) {
        temp_r5 = var_r5_2;
        var_r5_2 += 8;
        M2C_FIELD(var_r6, f32 *, 0) = (f32) temp_r5;
        M2C_FIELD(var_r6, f32 *, 4) = (f32) lbl_803892A0;
        var_r6 += 0x20;
    }
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 0x49);
    arg_sp3C = 4;
    var_r5_3 = &arg_sp60;
    arg_sp38 = 0x4000;
    var_r4 = 0x3C;
    for (var_ctr_3 = 7; var_ctr_3 > 0; var_ctr_3--) {
        M2C_FIELD(var_r5_3, f32 *, 0) = lbl_803892A4;
        temp_f0 = (f32) var_r4;
        M2C_FIELD(var_r5_3, f32 *, 4) = temp_f0;
        var_r4 += 8;
        M2C_FIELD(var_r5_3, f32 *, 32) = lbl_803892A4;
        temp_f0 = (f32) var_r4;
        M2C_FIELD(var_r5_3, f32 *, 36) = temp_f0;
        var_r4 += 8;
        M2C_FIELD(var_r5_3, f32 *, 64) = lbl_803892A4;
        temp_f0 = (f32) var_r4;
        M2C_FIELD(var_r5_3, f32 *, 68) = temp_f0;
        var_r4 += 8;
        M2C_FIELD(var_r5_3, f32 *, 96) = lbl_803892A4;
        temp_f0 = (f32) var_r4;
        M2C_FIELD(var_r5_3, f32 *, 100) = temp_f0;
        var_r4 += 8;
        M2C_FIELD(var_r5_3, f32 *, 128) = lbl_803892A4;
        temp_f0 = (f32) var_r4;
        M2C_FIELD(var_r5_3, f32 *, 132) = temp_f0;
        var_r4 += 8;
        M2C_FIELD(var_r5_3, f32 *, 160) = lbl_803892A4;
        temp_f0 = (f32) var_r4;
        M2C_FIELD(var_r5_3, f32 *, 164) = temp_f0;
        var_r4 += 8;
        M2C_FIELD(var_r5_3, f32 *, 192) = lbl_803892A4;
        temp_f0 = (f32) var_r4;
        M2C_FIELD(var_r5_3, f32 *, 196) = temp_f0;
        var_r4 += 8;
        var_r5_3 += 0xE0;
    }
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 0x31);
    arg_sp54 = 0x10003A27;
    arg_sp3C = 0;
    arg_sp38 = 0;
    {
        s32 i;
        f32 *b;
        b = &arg_sp60;
        for (i = 0; i != 4; i++) {
            b[4] = (f32) (0x248 + i * 8);
            b[1] = (f32) (0x18 + i * 8);
            b += 8;
        }
    }
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 4);
    arg_sp3C = 4;
    var_r7 = &arg_sp60;
    var_r5_4 = 0x244;
    arg_sp38 = 0x8000;
    var_r6_2 = 0x1C;
    for (var_ctr_4 = 5; var_ctr_4 > 0; var_ctr_4--) {
        temp_r5_2 = var_r5_4;
        temp_r6 = var_r6_2;
        var_r5_4 += 8;
        var_r6_2 += 8;
        M2C_FIELD(var_r7, f32 *, 0) = (f32) temp_r5_2;
        M2C_FIELD(var_r7, f32 *, 4) = (f32) temp_r6;
        var_r7 += 0x20;
    }
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 5);
    arg_sp3C = 4;
    arg_sp38 = 0;
    {
        s32 i;
        f32 *b;
        b = &arg_sp60;
        for (i = 0; i != 1; i++) {
            b[0] = (f32) (0x26C + i * 8);
            b[1] = (f32) (0x11C + i * 8);
            b += 8;
        }
    }
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 1);
    arg_sp38 = 0x4000;
    {
        s32 i;
        f32 *b;
        b = &arg_sp60;
        for (i = 0; i != 1; i++) {
            b[0] = (f32) (0x26C + i * 8);
            b += 8;
        }
    }
    arg_sp64 = lbl_803892A8;
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 1);
    fn_800A0EEC(0x268U, 0x120U, 8U, 0x60U, lbl_803892AC, lbl_803892AC, lbl_803892AC, lbl_80389204);
    arg_sp40 = lbl_80389208;
    var_r7_2 = &arg_sp60;
    var_r6_3 = 0x140;
    arg_sp44 = lbl_80389208;
    arg_sp48 = lbl_80389208;
    arg_sp4C = lbl_803892B0;
    arg_sp28 = lbl_80389270;
    arg_sp2C = lbl_80389230;
    arg_sp54 = 0x10003A1B;
    arg_sp3C = 0;
    arg_sp38 = 0;
    var_ctr_5 = 2;
    do {
        M2C_FIELD(var_r7_2, f32 *, 0) = lbl_8038920C;
        temp_f0 = (f32) var_r6_3;
        M2C_FIELD(var_r7_2, f32 *, 4) = temp_f0;
        var_r6_3 += 0x10;
        M2C_FIELD(var_r7_2, f32 *, 32) = lbl_8038920C;
        temp_f0 = (f32) var_r6_3;
        M2C_FIELD(var_r7_2, f32 *, 36) = temp_f0;
        var_r6_3 += 0x10;
        M2C_FIELD(var_r7_2, f32 *, 64) = lbl_8038920C;
        temp_f0 = (f32) var_r6_3;
        M2C_FIELD(var_r7_2, f32 *, 68) = temp_f0;
        var_r6_3 += 0x10;
        M2C_FIELD(var_r7_2, f32 *, 96) = lbl_8038920C;
        temp_f0 = (f32) var_r6_3;
        M2C_FIELD(var_r7_2, f32 *, 100) = temp_f0;
        var_r6_3 += 0x10;
        var_r7_2 += 0x80;
        var_ctr_5 -= 1;
    } while (var_ctr_5);
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 1);
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 8);
    arg_sp3C = 2;
    var_r5_5 = &arg_sp60;
    arg_sp38 = 0x4000;
    var_r4_2 = 0x200;
    var_ctr_6 = 2;
    do {
        temp_f1 = (f32) var_r4_2;
        M2C_FIELD(var_r5_5, f32 *, 0) = temp_f1;
        var_r4_2 += 0x10;
        M2C_FIELD(var_r5_5, f32 *, 4) = lbl_803892B4;
        temp_f1 = (f32) var_r4_2;
        M2C_FIELD(var_r5_5, f32 *, 32) = temp_f1;
        var_r4_2 += 0x10;
        M2C_FIELD(var_r5_5, f32 *, 36) = lbl_803892B4;
        temp_f1 = (f32) var_r4_2;
        M2C_FIELD(var_r5_5, f32 *, 64) = temp_f1;
        var_r4_2 += 0x10;
        M2C_FIELD(var_r5_5, f32 *, 68) = lbl_803892B4;
        temp_f1 = (f32) var_r4_2;
        M2C_FIELD(var_r5_5, f32 *, 96) = temp_f1;
        var_r4_2 += 0x10;
        M2C_FIELD(var_r5_5, f32 *, 100) = lbl_803892B4;
        var_r5_5 += 0x80;
        var_ctr_6 -= 1;
    } while (var_ctr_6);
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 8);
    fn_800A0EEC(0x28U, 0U, 8U, 0x30U, lbl_803892B8, lbl_803892BC, lbl_803892C0, lbl_80389208);
    fn_800A0EEC(0x48U, 0U, 0x38U, 0x28U, lbl_803892B8, lbl_803892BC, lbl_803892C0, lbl_80389208);
    fn_800A0EEC(0x48U, 0x88U, 0x38U, 0xA8U, lbl_803892B8, lbl_803892BC, lbl_803892C0, lbl_80389208);
    fn_800A0EEC(0x48U, 0x130U, 0x30U, 8U, lbl_803892B8, lbl_803892BC, lbl_803892C0, lbl_80389208);
    fn_800A0EEC(0x48U, 0x138U, 0x28U, 8U, lbl_803892B8, lbl_803892BC, lbl_803892C0, lbl_80389208);
    fn_800A0EEC(0x48U, 0x140U, 0x20U, 0x80U, lbl_803892B8, lbl_803892BC, lbl_803892C0, lbl_80389208);
    fn_800A0EEC(0x28U, 0x80U, 8U, 0x10U, lbl_803892B8, lbl_803892BC, lbl_803892C0, lbl_80389208);
    fn_800A0EEC(0x38U, 0xA0U, 8U, 0x120U, lbl_803892B8, lbl_803892BC, lbl_803892C0, lbl_80389208);
    fn_800A0EEC(0x30U, 0x110U, 8U, 0xB0U, lbl_803892B8, lbl_803892BC, lbl_803892C0, lbl_80389208);
    fn_800A0EEC(0x150U, 0x78U, 0x18U, 8U, lbl_803892B8, lbl_803892BC, lbl_803892C0, lbl_80389208);
    fn_800A0EEC(0x150U, 0xA8U, 0x18U, 8U, lbl_803892B8, lbl_803892BC, lbl_803892C0, lbl_80389208);
    fn_800A0EEC(0x150U, 0xD8U, 0x18U, 8U, lbl_803892B8, lbl_803892BC, lbl_803892C0, lbl_80389208);
    fn_800A12A8(0x10003A22U, 0x70U, 0x148U, 0xAU, 0x32U, 0x3CU, 0U, 0U, lbl_80389208, lbl_80389208, lbl_80389208);
    fn_800A12A8(0x10003A23U, 0x78U, 0x148U, 0xAU, 0x32U, 0x3CU, 0U, 0U, lbl_80389208, lbl_80389208, lbl_80389208);
    fn_800A12A8(0x10003A23U, 0x80U, 0x150U, 0xAU, 0x32U, 0x3CU, 0U, 0U, lbl_80389208, lbl_80389208, lbl_80389208);
    fn_800A12A8(0x10003A24U, 0x78U, 0x150U, 0xAU, 0x32U, 0x3CU, 0U, 0U, lbl_80389208, lbl_80389208, lbl_80389208);
    arg_sp28 = lbl_8038921C;
    var_r8 = &arg_sp60;
    arg_sp2C = lbl_8038921C;
    var_r7_3 = 0x98;
    arg_sp40 = lbl_803892B8;
    arg_sp44 = lbl_803892BC;
    arg_sp48 = lbl_803892C0;
    arg_sp4C = lbl_80389208;
    arg_sp3C = 4;
    arg_sp38 = 0xC000;
    arg_sp54 = 0x10003A25;
    for (var_ctr_7 = 9; var_ctr_7 > 0; var_ctr_7--) {
        temp_f0 = (f32) (var_r7_3 + 4);
        M2C_FIELD(var_r8, f32 *, 0) = temp_f0;
        M2C_FIELD(var_r8, f32 *, 4) = lbl_803892C4;
        temp_f0 = (f32) (var_r7_3 + 0xC);
        M2C_FIELD(var_r8, f32 *, 32) = temp_f0;
        M2C_FIELD(var_r8, f32 *, 36) = lbl_803892C4;
        temp_f0 = (f32) (var_r7_3 + 0x14);
        M2C_FIELD(var_r8, f32 *, 64) = temp_f0;
        M2C_FIELD(var_r8, f32 *, 68) = lbl_803892C4;
        temp_f0 = (f32) (var_r7_3 + 0x1C);
        M2C_FIELD(var_r8, f32 *, 96) = temp_f0;
        M2C_FIELD(var_r8, f32 *, 100) = lbl_803892C4;
        temp_f0 = (f32) (var_r7_3 + 0x24);
        M2C_FIELD(var_r8, f32 *, 128) = temp_f0;
        M2C_FIELD(var_r8, f32 *, 132) = lbl_803892C4;
        temp_f0 = (f32) (var_r7_3 + 0x2C);
        M2C_FIELD(var_r8, f32 *, 160) = temp_f0;
        M2C_FIELD(var_r8, f32 *, 164) = lbl_803892C4;
        var_r7_3 += 0x30;
        var_r8 += 0xC0;
        var_r8 += 0xC0;
    }
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 1);
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 0x35);
    var_r5_6 = &arg_sp60;
    var_r4_3 = 0x150;
    for (var_ctr_8 = 0x1F; var_ctr_8 > 0; var_ctr_8--) {
        temp_r0_3 = var_r4_3 + 4;
        var_r4_3 += 8;
        M2C_FIELD(var_r5_6, f32 *, 0) = (f32) temp_r0_3;
        M2C_FIELD(var_r5_6, f32 *, 4) = (f32) lbl_803892C8;
        var_r5_6 += 0x20;
    }
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 0x1E);
    var_r5_7 = &arg_sp60;
    var_r4_4 = 0x150;
    for (var_ctr_9 = 0x1F; var_ctr_9 > 0; var_ctr_9--) {
        temp_r0_4 = var_r4_4 + 4;
        var_r4_4 += 8;
        M2C_FIELD(var_r5_7, f32 *, 0) = (f32) temp_r0_4;
        M2C_FIELD(var_r5_7, f32 *, 4) = (f32) lbl_803892CC;
        var_r5_7 += 0x20;
    }
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 0x1E);
    var_r5_8 = &arg_sp60;
    var_r4_5 = 0x150;
    for (var_ctr_10 = 0x1F; var_ctr_10 > 0; var_ctr_10--) {
        temp_r0_5 = var_r4_5 + 4;
        var_r4_5 += 8;
        M2C_FIELD(var_r5_8, f32 *, 0) = (f32) temp_r0_5;
        M2C_FIELD(var_r5_8, f32 *, 4) = (f32) lbl_803892D0;
        var_r5_8 += 0x20;
    }
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 0x1E);
    arg_sp3C = 0;
    var_r5_9 = &arg_sp60;
    var_r4_6 = 0x158;
    arg_sp38 = 0;
    for (var_ctr_11 = 0xD; var_ctr_11 > 0; var_ctr_11--) {
        temp_r4_13 = var_r4_6;
        var_r4_6 += 8;
        M2C_FIELD(var_r5_9, f32 *, 0) = lbl_803892D4;
        M2C_FIELD(var_r5_9, f32 *, 4) = (f32) temp_r4_13;
        var_r5_9 += 0x20;
    }
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 0xD);
    arg_sp54 = 0x10003A21;
    arg_sp3C = 4;
    arg_sp38 = 0x4000;
    {
        s32 i;
        f32 *b;
        b = &arg_sp60;
        for (i = 0; i != 3; i++) {
            b[0] = (f32) (0x6C + i * 8);
            b[1] = (f32) (0x144 - i * 8);
            b += 8;
        }
    }
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 3);
    arg_spA4 += lbl_80389230;
    fn_80170124((s32) &arg_sp10, (s32) &arg_spA0, 1);
    arg_sp3C = 4;
    arg_sp38 = 0xC000;
    {
        s32 i;
        f32 *b;
        b = &arg_sp60;
        for (i = 0; i != 2; i++) {
            b[0] = (f32) (0x74 + i * 8);
            b[1] = (f32) (0x144 - i * 8);
            b += 8;
        }
    }
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 2);
    arg_sp3C = 4;
    arg_sp38 = 0x8000;
    {
        s32 i;
        f32 *b;
        b = &arg_sp60;
        for (i = 0; i != 2; i++) {
            b[0] = (f32) (0x2C + i * 8);
            b[1] = (f32) (0x94 + i * 8);
            b += 8;
        }
    }
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 2);
    arg_sp3C = 0;
    arg_sp38 = 0;
    {
        s32 i;
        f32 *b;
        b = &arg_sp60;
        for (i = 0; i != 2; i++) {
            b[0] = (f32) (0x30 + i * 8);
            b[1] = (f32) (0x90 + i * 8);
            b += 8;
        }
    }
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 2);
    {
        s32 i;
        f32 *b;
        b = &arg_sp60;
        for (i = 0; i != 3; i++) {
            b[0] = lbl_8038927C;
            b[1] = (f32) (0x78 + i * 0x30);
            b += 8;
        }
    }
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 3);
    arg_sp3C = 4;
    arg_sp38 = 0xC000;
    {
        s32 i;
        f32 *b;
        b = &arg_sp60;
        for (i = 0; i != 1; i++) {
            b[0] = (f32) (0x34 + i * 8);
            b[1] = (f32) (0x10C + i * 8);
            b += 8;
        }
    }
    fn_80170124((s32) &arg_sp10, (s32) &arg_sp60, 1);
    fn_800A12A8(0x10003A1CU, 0x58U, 0x58U, 0xAU, 0x32U, 0x3CU, 0U, 8U, lbl_80389208, lbl_80389208, lbl_80389208);
    fn_800A12A8(0x10003A1CU, 0x58U, 0x58U, 0xAU, 0x32U, 0x3CU, 0x4000U, 8U, lbl_80389208, lbl_80389208, lbl_80389208);
    fn_800A12A8(0x10003A1CU, 0x58U, 0x58U, 0xAU, 0x32U, 0x3CU, 0x8000U, 8U, lbl_80389208, lbl_80389208, lbl_80389208);
    fn_800A12A8(0x10003A1CU, 0x58U, 0x58U, 0xAU, 0x32U, 0x3CU, 0xC000U, 8U, lbl_80389208, lbl_80389208, lbl_80389208);
    fn_800A12A8(0x10003A1EU, 0x30U, 0x39U, 0xAU, 0x32U, 0x3CU, 0U, 0U, lbl_80389208, lbl_80389208, lbl_80389208);
    fn_800A1160(0x10003A30U, 0x64U, 0x98U, lbl_80389208);
    if (M2C_FIELD(arg0, f32 *, 0x44) >= lbl_80389208) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    temp_r30 = var_r0 * 3;
    temp_p = (u8 *)&lbl_803854D8;
    temp_r27 = temp_p + 1;
    temp_r28 = temp_p + 2;
    fn_800A12A8(0x10003A2BU, 0x50U, 0x98U, (u32) *(temp_p + temp_r30), (u32) *(temp_r27 + temp_r30), (u32) *(temp_r28 + temp_r30), 0U, 0U, lbl_80389208, lbl_80389208, lbl_80389208);
    fn_800A12A8(0x10003A2BU, 0x60U, 0x98U, (u32) *(temp_p + temp_r30), (u32) *(temp_r27 + temp_r30), (u32) *(temp_r28 + temp_r30), 0U, 0U, lbl_80389208, lbl_803892D8, lbl_80389208);
    if (M2C_FIELD(arg0, f32 *, 0x44) >= lbl_8038920C) {
        var_r0_2 = 1;
    } else {
        var_r0_2 = 0;
    }
    temp_r29 = var_r0_2 * 3;
    fn_800A12A8(0x10003A2DU, 0x50U, 0x1A0U, (u32) *((u8 *)&lbl_803854D8 + temp_r29), (u32) *(temp_r27 + temp_r29), (u32) *(temp_r28 + temp_r29), 0U, 0U, lbl_80389208, lbl_80389208, lbl_80389208);
    fn_800A12A8(0x10003A2DU, 0x60U, 0x1A0U, (u32) *((u8 *)&lbl_803854D8 + temp_r29), (u32) *(temp_r27 + temp_r29), (u32) *(temp_r28 + temp_r29), 0U, 0U, lbl_80389208, lbl_803892D8, lbl_80389208);
    temp_f5_2 = lbl_803892DC * (lbl_80389208 - M2C_FIELD(arg0, f32 *, 0x44));
    fn_800A0EEC(0x50U, 0xA0U, 0x10U, (u32) (s32) temp_f5_2,
                (f32) (u32) lbl_803854D8 / lbl_803892E0,
                (f32) (u32) *(temp_r27) / lbl_803892E0,
                (f32) (u32) *(temp_r28) / lbl_803892E0,
                lbl_80389208);
    temp_f9 = M2C_FIELD(arg0, f32 *, 0x44);
    fn_800A0EEC(0x50U,
                (u32) (s32) ((lbl_803892DC * (lbl_80389208 - temp_f9)) + lbl_803892E4),
                0x10U,
                (u32) (s32) ((lbl_803892DC * temp_f9) + lbl_80389208),
                (f32) (u32) M2C_FIELD(temp_p, u8 *, 3) / lbl_803892E0,
                (f32) (u32) M2C_FIELD(temp_p, u8 *, 4) / lbl_803892E0,
                (f32) (u32) M2C_FIELD(temp_p, u8 *, 5) / lbl_803892E0,
                lbl_80389208);
}

/* v12: cache-key distinct copy of v11 for post-chain measurement */
