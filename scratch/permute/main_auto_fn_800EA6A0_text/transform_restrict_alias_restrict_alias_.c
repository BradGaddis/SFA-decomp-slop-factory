#include "types.h"

typedef struct S_auto_fn_800EA6A0_text_0 {
    f32 f_000;
    f32 f_004;
    f32 f_00C;
    f32 f_008;
    f32 f_010;
    u8 pad_014[0xC];
    f32 f_020;
    f32 f_024;
    f32 f_028;
    f32 f_02C;
} S_auto_fn_800EA6A0_text_0;
extern void fn_8015D1C4();
extern void fn_8015EB54();
extern void fn_8017FB70();
extern const f32 lbl_803897A0;
extern f32 lbl_803897B8;
extern const f32 lbl_803897C8;
extern const f32 lbl_803897DC;
extern const f32 lbl_803897E4;
extern const f32 lbl_803897E8;
extern const f64 lbl_803897C0;
extern f32 lbl_803855D4;
extern s32 lbl_80385B10;
extern u8 lbl_8021511C[];

void fn_800EA6A0(S_auto_fn_800EA6A0_text_0 * __restrict arg0, s32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12) {
    S_auto_fn_800EA6A0_text_0 *self = arg0;
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    u8 sp_frame[148] __attribute__((aligned(16)));
#define arg_sp0 (*(f32 *)(sp_frame - 0x20))
#define arg_sp4 (*(f32 *)(sp_frame - 0x1C))
#define arg_sp8 (*(f32 *)(sp_frame - 0x18))
#define arg_spC (*(f32 *)(sp_frame - 0x14))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp7C (*(f32 *)(sp_frame + 0x5C))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))
#define arg_sp94 (*(f32 *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_sp9C (*(f32 *)(sp_frame + 0x7C))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spB0 (*(f32 *)(sp_frame + 0x90))
#define arg_spB4 (*(f32 *)(sp_frame + 0x94))
#define arg_spB8 (*(f32 *)(sp_frame + 0x98))
#define arg_spBC (*(f32 *)(sp_frame + 0x9C))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f27;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 var_f1;
    s32 var_r30;

    if ((u32) lbl_80385B10 != 0U) {
        arg_sp10 = M2C_FIELD(lbl_8021511C, f32 *, 0);
        arg_sp14 = M2C_FIELD(lbl_8021511C, f32 *, 4);
        arg_sp18 = M2C_FIELD(lbl_8021511C, f32 *, 8);
        arg_sp10 = self->f_008;
        arg_sp14 = self->f_00C;
        arg_sp18 = self->f_010;
        __m2c_bw1 = (M2C_FIELD(lbl_8021511C, f32 *, 4));
        __m2c_bw2 = (M2C_FIELD(lbl_8021511C, f32 *, 0));
        fn_8015D1C4((*( s32 *)(void *)&__m2c_bw1), (*( s32 *)(void *)&__m2c_bw2), (s32) lbl_8021511C);
        fn_8015EB54(&arg_sp10, &arg_sp10);
        temp_f3 = self->f_020;
        var_r30 = 0;
        temp_f27 = lbl_803897E4;
        arg_sp30 = temp_f3;
        temp_f2 = self->f_024;
        temp_f29 = lbl_803897C8;
        arg_sp34 = temp_f2;
        temp_f30 = lbl_803897B8;
        temp_f1 = self->f_028;
        temp_f31 = lbl_803897DC;
        arg_sp38 = temp_f1;
        temp_f0 = self->f_02C;
        arg_sp3C = temp_f0;
        arg_sp50 = temp_f3;
        arg_sp54 = temp_f2;
        arg_sp58 = temp_f1;
        arg_sp5C = temp_f0;
        arg_sp70 = temp_f3;
        arg_sp74 = temp_f2;
        arg_sp78 = temp_f1;
        arg_sp7C = temp_f0;
        arg_sp90 = temp_f3;
        arg_sp94 = temp_f2;
        arg_sp98 = temp_f1;
        arg_sp9C = temp_f0;
        arg_spB0 = temp_f3;
        arg_spB4 = temp_f2;
        arg_spB8 = temp_f1;
        arg_spBC = temp_f0;
        do {
            var_f1 = ((temp_f27 * self->f_004) / self->f_000) - ((f32) var_r30 / temp_f29);
            if (var_f1 < temp_f30) {
                var_f1 = temp_f30;
            } else if (var_f1 > lbl_803897A0) {
                var_f1 = lbl_803897A0;
            }
            temp_f5 = lbl_803855D4 * temp_f31 * var_f1;
            if ((u32) arg1 != 0U) {
                temp_f0_2 = lbl_803897E8 * temp_f5;
                arg_sp24 = arg_sp14;
                temp_f5_2 = arg_sp10 - temp_f0_2;
                arg_sp28 = lbl_803897A0;
                arg_sp20 = temp_f5_2;
                arg_sp40 = arg_sp10;
                arg_sp44 = arg_sp14 + temp_f0_2;
                arg_sp48 = lbl_803897A0;
                arg_sp60 = arg_sp10 + temp_f0_2;
                arg_sp64 = arg_sp14;
                arg_sp68 = lbl_803897A0;
                arg_sp80 = arg_sp10;
                arg_sp84 = arg_sp14 - temp_f0_2;
                arg_sp88 = lbl_803897A0;
                arg_spA0 = temp_f5_2;
                arg_spA4 = arg_sp14;
                arg_spA8 = lbl_803897A0;
            } else {
                temp_f4 = arg_sp10 - temp_f5;
                temp_f3_2 = arg_sp14 + temp_f5;
                temp_f1_2 = arg_sp10 + temp_f5;
                arg_sp28 = lbl_803897A0;
                temp_f0_3 = arg_sp14 - temp_f5;
                arg_sp20 = temp_f4;
                arg_sp24 = temp_f3_2;
                arg_sp40 = temp_f1_2;
                arg_sp44 = temp_f3_2;
                arg_sp48 = lbl_803897A0;
                arg_sp60 = temp_f1_2;
                arg_sp64 = temp_f0_3;
                arg_sp68 = lbl_803897A0;
                arg_sp80 = temp_f4;
                arg_sp84 = temp_f0_3;
                arg_sp88 = lbl_803897A0;
                arg_spA0 = temp_f4;
                arg_spA4 = temp_f3_2;
                arg_spA8 = lbl_803897A0;
            }
            fn_8017FB70((u32) &arg_sp20, 5U, 0U);
            var_r30 += 1;
        } while (var_r30 < 5);
    }
}
