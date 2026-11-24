#include "types.h"

typedef struct S_auto_fn_800F7914_text_0 {
    u8 pad_000[0x8];
    s32 f_008;
    s32 f_00C;
    u8 pad_010[0x30];
    s16 f_040;
    s16 f_042;
    s16 f_044;
    u8 pad_046[0x3A];
    f32 f_080;
    f32 f_084;
    f32 f_088;
    u8 pad_08C[0x4];
    s32 f_090;
    s32 f_094;
    s32 f_098;
    u8 pad_09C[0x84];
    u8 * f_120;
    s32 f_124;
    u8 pad_128[0x2B];
    u8 f_153;
    u8 pad_154[0x48];
    f32 f_19C;
    u8 f_1A0;
    u8 f_1A1;
    u8 f_1A2;
    u8 pad_1A3[0x1];
    f32 f_1A4;
    f32 f_1A8;
    f32 f_1AC;
    s32 f_1B0;
    s32 f_1B4;
    s32 f_1B8;
    u8 pad_1BC[0x4];
    s32 f_1C0;
    s32 f_1C4;
    s32 f_1C8;
    u8 pad_1CC[0x1C];
    f32 f_1E8;
    s32 f_1EC;
    s32 f_1F0;
    u8 pad_1F4[0xC];
    s32 f_200;
    s32 f_204;
    s32 f_208;
    s32 f_20C;
    s32 f_210;
    s32 f_214;
    u8 pad_218[0x4];
    f32 f_21C;
    f32 f_220;
    u8 pad_224[0x4];
    f32 f_228;
    f32 f_22C;
    u8 pad_230[0x4];
    f32 f_234;
    f32 f_238;
    f32 f_23C;
    f32 f_240;
    f32 f_244;
    s32 f_248;
    s32 f_24C;
    s32 f_250;
    s32 f_254;
    s32 f_258;
    u8 pad_25C[0x44];
    u16 f_2A0;
    u16 f_2A2;
    u16 f_2A4;
} S_auto_fn_800F7914_text_0;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
} Out;

extern f32 fn_800FA400(void *, void *, void *, void *, f32);
extern f32 fn_800FA5C8(void *, void *, void *, void *);
extern f64 fn_8015ECE4(void *);
extern u32 fn_800911D4(s32, void *, s32, s32, f32, f32);
extern void fn_800159AC(void *, void *);
extern void fn_80067D2C(s32, void *, s32, void *, s32);
extern void fn_800F9378(void *);
extern void fn_800F98F0(void *, void *);
extern void fn_800FB840(void *);
extern void fn_8015D1C4(void);
extern void fn_8015D25C(void *);
extern void fn_8015D840(f32, f32, f32);
extern void fn_8015E8A8(void *, void *, void *);
extern void fn_8015E904(void *, void *);
extern const f32 lbl_80389BA8;
extern const f32 lbl_80389BAC;
extern const f32 lbl_80389BB0;
extern const f32 lbl_80389BB4;
extern const f32 lbl_80389BB8;
extern const f32 lbl_80389BBC;
extern const f32 lbl_80389BC0;
extern const f32 lbl_80389BC4;
extern const f64 lbl_80389BC8;
extern f32 lbl_80385AF8;
extern f32 lbl_803862D0;
extern f32 lbl_803862D4;
extern s32 lbl_80385AF4;
extern s32 lbl_8025B8A0[];
extern s32 lbl_8025B90C[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802D7B80[];
extern s32 lbl_80385708;

s32 fn_800F7914(S_auto_fn_800F7914_text_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    Vec3 m;
    Vec3 c;
    Vec3 a;
    Out out __attribute__((aligned(16)));
    Vec3 tv __attribute__((aligned(16)));
#define arg_sp10 (tv.x)
#define arg_sp14 (tv.y)
#define arg_sp18 (tv.z)
#define arg_sp20 (out.unk0)
#define arg_sp24 (out.unk4)
#define arg_sp28 (out.unk8)
#define arg_sp30 (a.x)
#define arg_sp34 (a.y)
#define arg_sp38 (a.z)
#define arg_sp3C (c.x)
#define arg_sp40 (c.y)
#define arg_sp44 (c.z)
#define arg_sp48 (m.x)
#define arg_sp4C (m.y)
#define arg_sp50 (m.z)

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f9;
    f32 temp_f10;
    f32 temp_f6;
    f64 temp_f1_5;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 var_r28;
    s32 var_r28_2;
    s32 var_s;
    s32 var_r29;
    s32 var_r30;
    s32 var_r31;
    s32 var_r4;
    u32 temp_r3;
    u8 temp_r0;
    u8 *temp_r28;
    u8 *temp_r29;
    u8 *temp_r30;
    u8 *temp_r31;
    u8 *temp_r5;
    u8 *var_r31_2;
    u8 *var_r5;
    u32 var_o0;
    u32 var_o1;
    u32 var_o2;

    arg0->f_20C = M2C_FIELD(arg0->f_120, s32 *, 0xC);
    lbl_803862D4 = M2C_FIELD(arg0->f_120, f32 *, 0x38);
    arg0->f_1F0 = 1;
    arg0->f_1EC = 0;
    arg0->f_1E8 = lbl_80389BAC;
    arg0->f_1A0 = M2C_FIELD(arg0->f_120, u8 *, 0x14);
    arg0->f_1A1 = M2C_FIELD(arg0->f_120, u8 *, 0x15);
    arg0->f_2A2 = 1;
    arg0->f_2A4 = 0;
    arg0->f_1A2 = M2C_FIELD(arg0->f_120, u8 *, 0x16);
    arg0->f_1A4 = M2C_FIELD(arg0->f_120, f32 *, 0x24);
    arg0->f_1A8 = M2C_FIELD(arg0->f_120, f32 *, 0x28);
    arg0->f_1AC = M2C_FIELD(arg0->f_120, f32 *, 0x2C);
    arg0->f_1B0 = (s32) M2C_FIELD(arg0->f_120, s16 *, 0x40);
    arg0->f_1B4 = (s32) M2C_FIELD(arg0->f_120, s16 *, 0x42);
    arg0->f_1B8 = (s32) M2C_FIELD(arg0->f_120, s16 *, 0x44);
    arg0->f_1C0 = (s32) (M2C_FIELD(arg0->f_120, s16 *, 0x30) * 0x3C) / (s32) lbl_80385AF4;
    arg0->f_1C4 = (s32) (M2C_FIELD(arg0->f_120, s16 *, 0x32) * 0x3C) / (s32) lbl_80385AF4;
    arg0->f_1C8 = (s32) (M2C_FIELD(arg0->f_120, s16 *, 0x34) * 0x3C) / (s32) lbl_80385AF4;
    arg0->f_19C = M2C_FIELD(arg0->f_120, f32 *, 0x3C);
    arg0->f_228 = lbl_80389BA8;
    arg0->f_238 = M2C_FIELD(arg0->f_120, f32 *, 0x48);
    arg0->f_23C = M2C_FIELD(arg0->f_120, f32 *, 0x4C);
    arg0->f_240 = M2C_FIELD(arg0->f_120, f32 *, 0x50);
    arg0->f_244 = M2C_FIELD(arg0->f_120, f32 *, 0x54);
    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x153) == 4) {
        arg0->f_248 = lbl_8025B8A0[M2C_FIELD(arg0->f_120, s32 *, 0x6C)];
        arg0->f_24C = lbl_8025B8A0[M2C_FIELD(arg0->f_120, s32 *, 0x70)];
        arg0->f_250 = lbl_8025B8A0[M2C_FIELD(arg0->f_120, s32 *, 0x74)];
        arg0->f_254 = lbl_8025B90C[M2C_FIELD(arg0->f_120, s32 *, 0x78)];
        arg0->f_258 = ((s32 *)&lbl_80385708)[M2C_FIELD(arg0->f_120, s32 *, 0x7C)];
    } else {
        arg0->f_248 = lbl_8025B8A0[M2C_FIELD(arg0->f_120, s32 *, 0x58)];
        arg0->f_24C = lbl_8025B8A0[M2C_FIELD(arg0->f_120, s32 *, 0x5C)];
        arg0->f_250 = lbl_8025B8A0[M2C_FIELD(arg0->f_120, s32 *, 0x60)];
        arg0->f_254 = lbl_8025B90C[M2C_FIELD(arg0->f_120, s32 *, 0x64)];
        arg0->f_258 = ((s32 *)&lbl_80385708)[M2C_FIELD(arg0->f_120, s32 *, 0x68)];
    }
    var_r30 = 0;
    var_r31 = 0;
    goto loop_test;
loop_16:
    {
        temp_r4_2 = arg0->f_124;
        temp_r29 = (unsigned char *)(temp_r4_2 + var_r31);
        temp_r28 = (unsigned char *)(temp_r4_2 + ((var_r30 + 1) * 0x50));
        if (var_r30 < (s32) (M2C_FIELD(arg0->f_120, s32 *, 8) - 1)) {
            temp_f1 = M2C_FIELD(temp_r29, f32 *, 0x18);
            arg_sp3C = temp_f1;
            temp_f4 = M2C_FIELD(temp_r29, f32 *, 0x1C);
            arg_sp40 = temp_f4;
            temp_f5 = M2C_FIELD(temp_r29, f32 *, 0x20);
            arg_sp44 = temp_f5;
            temp_f0 = M2C_FIELD(temp_r28, f32 *, 0xC);
            arg_sp30 = temp_f0;
            temp_f1_2 = M2C_FIELD(temp_r28, f32 *, 0x10);
            temp_f2 = (temp_f1 + temp_f0) * lbl_80389BB0;
            arg_sp34 = temp_f1_2;
            temp_f4_2 = M2C_FIELD(temp_r28, f32 *, 0x14);
            arg_sp38 = temp_f4_2;
            arg_sp48 = temp_f2;
            arg_sp4C = (temp_f4 + temp_f1_2) * lbl_80389BB0;
            arg_sp50 = (temp_f5 + temp_f4_2) * lbl_80389BB0;
            M2C_FIELD(temp_r29, f32 *, 0x24) = temp_f2;
            M2C_FIELD(temp_r29, f32 *, 0x28) = arg_sp4C;
            M2C_FIELD(temp_r29, f32 *, 0x2C) = arg_sp50;
            M2C_FIELD(temp_r28, f32 *, 0) = arg_sp48;
            M2C_FIELD(temp_r28, f32 *, 4) = arg_sp4C;
            M2C_FIELD(temp_r28, f32 *, 8) = arg_sp50;
        }
        if (((s8) arg0->f_1A0 != 0) && (var_r30 == (s32) (M2C_FIELD(arg0->f_120, s32 *, 8) - 1))) {
            temp_f1_3 = M2C_FIELD(temp_r29, f32 *, 0x18);
            arg_sp3C = temp_f1_3;
            temp_f4_3 = M2C_FIELD(temp_r29, f32 *, 0x1C);
            arg_sp40 = temp_f4_3;
            temp_f5_2 = M2C_FIELD(temp_r29, f32 *, 0x20);
            arg_sp44 = temp_f5_2;
            temp_f0_2 = M2C_FIELD(temp_r4_2, f32 *, 0xC);
            arg_sp30 = temp_f0_2;
            temp_f1_4 = M2C_FIELD(temp_r4_2, f32 *, 0x10);
            temp_f2_2 = (temp_f1_3 + temp_f0_2) * lbl_80389BB0;
            arg_sp34 = temp_f1_4;
            temp_f4_4 = M2C_FIELD(temp_r4_2, f32 *, 0x14);
            arg_sp38 = temp_f4_4;
            arg_sp48 = temp_f2_2;
            arg_sp4C = (temp_f4_3 + temp_f1_4) * lbl_80389BB0;
            arg_sp50 = (temp_f5_2 + temp_f4_4) * lbl_80389BB0;
            M2C_FIELD(temp_r29, f32 *, 0x24) = temp_f2_2;
            M2C_FIELD(temp_r29, f32 *, 0x28) = arg_sp4C;
            M2C_FIELD(temp_r29, f32 *, 0x2C) = arg_sp50;
            M2C_FIELD(temp_r4_2, f32 *, 0) = arg_sp48;
            M2C_FIELD(temp_r4_2, f32 *, 4) = arg_sp4C;
            M2C_FIELD(temp_r4_2, f32 *, 8) = arg_sp50;
        }
        if (var_r30 == 0) {
            arg_sp3C = M2C_FIELD(temp_r29, f32 *, 0);
            arg_sp40 = M2C_FIELD(temp_r29, f32 *, 4);
            arg_sp44 = M2C_FIELD(temp_r29, f32 *, 8);
            arg_sp30 = M2C_FIELD(temp_r29, f32 *, 0xC);
            arg_sp34 = M2C_FIELD(temp_r29, f32 *, 0x10);
            arg_sp38 = M2C_FIELD(temp_r29, f32 *, 0x14);
            fn_8015E8A8(&arg_sp48, &arg_sp30, &arg_sp3C);
            fn_8015E904(&arg_sp48, &arg_sp48);
            fn_800F98F0(&arg_sp48, &arg_sp20);
            M2C_FIELD(temp_r29, s16 *, 0x36) = (u16)out.unk0;
            M2C_FIELD(temp_r29, s16 *, 0x38) = (u16)out.unk4;
            M2C_FIELD(temp_r29, s16 *, 0x3A) = (u16)out.unk8;
        }
        if (var_r30 < (s32) (M2C_FIELD(arg0->f_120, s32 *, 8) - 1)) {
            arg_sp3C = M2C_FIELD(temp_r29, f32 *, 0x18);
            arg_sp40 = M2C_FIELD(temp_r29, f32 *, 0x1C);
            arg_sp44 = M2C_FIELD(temp_r29, f32 *, 0x20);
            arg_sp30 = M2C_FIELD(temp_r28, f32 *, 0xC);
            arg_sp34 = M2C_FIELD(temp_r28, f32 *, 0x10);
            arg_sp38 = M2C_FIELD(temp_r28, f32 *, 0x14);
            fn_8015E8A8(&arg_sp48, &arg_sp30, &arg_sp3C);
            fn_8015E904(&arg_sp48, &arg_sp48);
            fn_800F98F0(&arg_sp48, &arg_sp20);
            var_o0 = out.unk0;
            M2C_FIELD(temp_r28, s16 *, 0x36) = (u16)var_o0;
            M2C_FIELD(temp_r29, s16 *, 0x3C) = (u16)var_o0;
            var_o1 = out.unk4;
            M2C_FIELD(temp_r28, s16 *, 0x38) = (u16)var_o1;
            M2C_FIELD(temp_r29, s16 *, 0x3E) = (u16)var_o1;
            var_o2 = out.unk8;
            M2C_FIELD(temp_r28, s16 *, 0x3A) = (u16)var_o2;
            M2C_FIELD(temp_r29, s16 *, 0x40) = (u16)var_o2;
        }
        if (var_r30 == (s32) (M2C_FIELD(arg0->f_120, s32 *, 8) - 1)) {
            arg_sp3C = M2C_FIELD(temp_r29, f32 *, 0x18);
            arg_sp40 = M2C_FIELD(temp_r29, f32 *, 0x1C);
            arg_sp44 = M2C_FIELD(temp_r29, f32 *, 0x20);
            arg_sp30 = M2C_FIELD(temp_r29, f32 *, 0x24);
            arg_sp34 = M2C_FIELD(temp_r29, f32 *, 0x28);
            arg_sp38 = M2C_FIELD(temp_r29, f32 *, 0x2C);
            fn_8015E8A8(&arg_sp48, &arg_sp30, &arg_sp3C);
            fn_8015E904(&arg_sp48, &arg_sp48);
            fn_800F98F0(&arg_sp48, &arg_sp20);
            M2C_FIELD(temp_r29, s16 *, 0x3C) = (u16)out.unk0;
            M2C_FIELD(temp_r29, s16 *, 0x3E) = (u16)out.unk4;
            M2C_FIELD(temp_r29, s16 *, 0x40) = (u16)out.unk8;
        }
        var_r31 += 0x50;
        var_r30 += 1;
    }
loop_test:
    if (var_r30 < (s32)M2C_FIELD(arg0->f_120, s32 *, 8)) {
        goto loop_16;
    }
    fn_800F9378(arg0);
    arg0->f_200 = (s32) M2C_FIELD(arg0->f_120, s16 *, 0x40);
    arg0->f_204 = (s32) M2C_FIELD(arg0->f_120, s16 *, 0x42);
    arg0->f_208 = (s32) M2C_FIELD(arg0->f_120, s16 *, 0x44);
    arg0->f_090 = arg0->f_200;
    arg0->f_094 = arg0->f_204;
    arg0->f_098 = arg0->f_208;
    fn_8015D1C4();
    fn_8015D840(arg0->f_080, arg0->f_084, arg0->f_088);
    tv = *(Vec3 *)&arg0->f_200;
    fn_800FB840((void *)&tv);
    fn_8015D25C(&arg0->f_040);
    if ((s32) arg0->f_254 != 0) {
        fn_800159AC(&arg0->pad_09C[0x44], &arg0->f_040);
        fn_80067D2C(arg0->f_254, arg0, 0, &arg0->pad_09C[0x44], 0x17FF);
    }
    lbl_803862D0 = lbl_80389BA8;
    switch ((s8) arg0->f_1A0) {
    case 1:
    default:
        var_r28_2 = 0;
        goto case1_test;
    case1_body:
        arg0->f_20C = var_r28_2;
        fn_800F9378(arg0);
        lbl_803862D0 += fn_800FA5C8(&arg0->pad_128[8], &arg0->pad_128[0x28], &arg0->pad_154[0xC], &arg0->pad_128[0x18]);
        var_r28_2 += 1;
        goto case1_test;
    case1_test:
        if (var_r28_2 < (s32) M2C_FIELD(arg0->f_120, s32 *, 8)) {
            goto case1_body;
        }
        arg0->f_210 = (s32) ((lbl_80385AF8 * (lbl_803862D0 / ((lbl_80389BB8 * lbl_803862D4) / lbl_80389BBC))) + lbl_80389BB4);
        arg0->f_228 = lbl_803862D0 / (f32) arg0->f_210;
        arg0->f_20C = M2C_FIELD(arg0->f_120, s32 *, 0xC);
        fn_800F9378(arg0);
        arg0->f_22C = fn_800FA5C8(&arg0->pad_128[8], &arg0->pad_128[0x28], &arg0->pad_154[0xC], &arg0->pad_128[0x18]);
        break;
    case 2:
        var_r29 = 0;
        temp_f31 = lbl_80389BB8;
        temp_f30 = lbl_80389BBC;
        var_r28 = var_r29;
        goto case2_test;
    case2_body:
        arg0->f_20C = var_r29;
        temp_r30 = (unsigned char *)(arg0->f_124 + var_r28);
        temp_r31 = temp_r30;
        fn_800F9378(arg0);
        M2C_FIELD(temp_r30, f32 *, 0x48) = fn_800FA400(&arg0->pad_128[8], &arg0->pad_128[0x28], &arg0->pad_154[0xC], &arg0->pad_128[0x18], lbl_80389BB4);
        temp_f6 = ((temp_f30 * M2C_FIELD(temp_r30, f32 *, 0x44)) / temp_f31) / lbl_80385AF8;
        if ((s32) (arg0->f_20C + 1) < (s32) M2C_FIELD(arg0->f_120, s32 *, 8)) {
            temp_r31 = temp_r31 + 0x50;
        } else {
            temp_r31 = (unsigned char *) arg0->f_124;
        }
        temp_f0_3 = ((temp_f30 * M2C_FIELD(temp_r31, f32 *, 0x44)) / temp_f31) / lbl_80385AF8;
        if (temp_f6 != temp_f0_3) {
            temp_f5_3 = M2C_FIELD(temp_r30, f32 *, 0x48);
            var_r4 = 0;
loop_35:
            var_r4 += 1;
            temp_f9 = temp_f0_3 * temp_f0_3;
            temp_f10 = temp_f6 * temp_f6;
            temp_f0_4 = ((f32) var_r4 * (lbl_80389BB0 * ((temp_f9 - temp_f10) / (lbl_80389BC0 * temp_f5_3)) * (f32) var_r4)) + (temp_f6 * (f32) var_r4);
            if (!(temp_f0_4 >= (lbl_80389BC4 * temp_f5_3))) {
                if (var_r4 <= 0x3E8) {
                    goto loop_35;
                }
            }
            M2C_FIELD(temp_r30, f32 *, 0x48) = temp_f0_4;
            M2C_FIELD(temp_r30, s32 *, 0x4C) = var_r4;
        } else {
            M2C_FIELD(temp_r30, s32 *, 0x4C) = (s32) (lbl_80389BB4 + (M2C_FIELD(temp_r30, f32 *, 0x48) / temp_f6));
        }
        var_r28 += 0x50;
        var_r29 += 1;
        goto case2_test;
    case2_test:
        if (var_r29 < (s32) M2C_FIELD(arg0->f_120, s32 *, 8)) {
            goto case2_body;
        }
        arg0->f_234 = lbl_80389BA8;
        arg0->f_20C = M2C_FIELD(arg0->f_120, s32 *, 0xC);
        temp_r5 = (unsigned char *)(arg0->f_124 + (arg0->f_20C * 0x50));
        arg0->f_1E8 = (f32) M2C_FIELD(temp_r5, s16 *, 0x42);
        if (M2C_FIELD(temp_r5, s16 *, 0x42) != 0) {
            arg0->f_1EC = 3;
        } else {
            arg0->f_1EC = 0;
        }
        arg0->f_210 = M2C_FIELD(temp_r5, s32 *, 0x4C);
        arg0->f_21C = ((lbl_80389BB8 * M2C_FIELD(temp_r5, f32 *, 0x44)) / lbl_80389BBC) / lbl_80385AF8;
        if ((s32) (arg0->f_20C + 1) < (s32) M2C_FIELD(arg0->f_120, s32 *, 8)) {
            var_r5 = temp_r5 + 0x50;
        } else {
            var_r5 = (void *) arg0->f_124;
        }
        arg0->f_220 = ((M2C_FIELD(var_r5, f32 *, 0x44) * lbl_80389BB8) / lbl_80389BBC) / lbl_80385AF8;
        break;
    case 0:
        fn_8015E8A8(lbl_802D7B80, &arg0->pad_128[0x18], &arg0->pad_128[8]);
        temp_f1_5 = (f64)fn_8015ECE4(lbl_802D7B80);
        lbl_803862D0 = (f32) temp_f1_5;
        arg0->f_210 = (s32) (lbl_80389BB4 + ((f32) temp_f1_5 / (((lbl_80389BB8 * lbl_803862D4) / lbl_80389BBC) / lbl_80385AF8)));
        break;
    }
    arg0->f_214 = 0;
    temp_r3 = fn_800911D4(0x7D, &arg0->f_080, 0, 0, lbl_80389BB4, lbl_80389BA8);
    arg0->f_2A0 = (u16) temp_r3;
    return temp_r3;
}
