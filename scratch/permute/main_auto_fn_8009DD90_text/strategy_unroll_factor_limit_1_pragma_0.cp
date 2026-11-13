#pragma ppc_unroll_factor_limit 1
#include "types.h"



extern "C" M2C_UNK fabs(M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800139B8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80015AFC(M2C_UNK);
extern "C" M2C_UNK fn_8015EFD0(M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);
extern "C" M2C_UNK fn_8015F1BC(f32, f32, M2C_UNK);

extern "C" s32 lbl_80385AFC;
extern "C" f32 lbl_80385B00;
extern "C" const f32 lbl_803889D0;
extern "C" f32 lbl_803889D8;
extern "C" f32 lbl_803889DC;
extern "C" f32 lbl_803889E0;
extern "C" const f64 lbl_803889E8;
extern "C" f32 lbl_803889F0;
extern "C" f32 lbl_803889F4;
extern "C" f32 lbl_803889F8;
extern "C" const f32 lbl_803889FC;
extern "C" f32 lbl_80388A00;
extern "C" f32 lbl_80388A04;
extern "C" const f32 lbl_80388A08;
extern "C" const f32 lbl_80388A0C;

extern "C" void fn_8009DD90(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 temp_f10;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f0;
    s16 temp_r0;
    s16 temp_r4;
    s16 temp_r7;
    s32 temp_cr0_gt;

    temp_f31 = lbl_80385B00 * lbl_80385B00;
    M2C_FIELD(arg0, f32 *, 0x12C) = (f32) ((M2C_FIELD(arg0, f32 *, 0x120) * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x13C))) + M2C_FIELD(arg0, f32 *, 0x114));
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) ((M2C_FIELD(arg0, f32 *, 0x128) * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x13C) >> 1)) + M2C_FIELD(arg0, f32 *, 0x11C));
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x13A);
    if (temp_r0 != 1) {
        if (temp_r0 < 1) {
            if (temp_r0 < 0) {

            } else {
                temp_r4 = M2C_FIELD(arg0, s16 *, 0x138) - M2C_FIELD(arg0, s16 *, 0xDA);
                temp_cr0_gt = fabs((f64) temp_r4) > (f32) lbl_803889E8;
                M2C_FIELD(arg0, s16 *, 0xE0) = (s16) ((lbl_803889E0 * (f32) temp_r4 * temp_f31) + (f32) M2C_FIELD(arg0, s16 *, 0xE0));
                if (temp_cr0_gt != 0) {
                    var_f0 = lbl_803889D0;
                } else {
                    var_f0 = lbl_803889DC;
                }
                temp_f1 = M2C_FIELD(arg0, f32 *, 0x148);
                M2C_FIELD(arg0, f32 *, 0x148) = (f32) ((lbl_80385B00 * (lbl_803889D8 * (var_f0 - temp_f1))) + temp_f1);
                if ((s32) M2C_FIELD(arg0, s32 *, 0x14C) <= 0) {
                    M2C_FIELD(arg0, s16 *, 0x13A) = 1;
                    M2C_FIELD(arg0, s32 *, 0x14C) = (s32) (((fn_80015AFC(0) >> 3) << 8) + 0x1E00);
                }
            }
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0xCC) = (f32) ((lbl_803889E0 * M2C_FIELD(arg0, f32 *, 0xFC) * temp_f31) + M2C_FIELD(arg0, f32 *, 0xCC));
        M2C_FIELD(arg0, f32 *, 0xD4) = (f32) ((lbl_803889E0 * M2C_FIELD(arg0, f32 *, 0x104) * temp_f31) + M2C_FIELD(arg0, f32 *, 0xD4));
        temp_f3 = M2C_FIELD(arg0, f32 *, 0x12C);
        M2C_FIELD(arg0, s16 *, 0xE0) = (s16) ((temp_f31 * (lbl_803889E0 * (f32) (s16) (fn_8015F1BC(temp_f3 - M2C_FIELD(arg0, f32 *, 0xC0), M2C_FIELD(arg0, f32 *, 0x134) - M2C_FIELD(arg0, f32 *, 0xC8), temp_f3) - M2C_FIELD(arg0, s16 *, 0xDA)))) + (f32) M2C_FIELD(arg0, s16 *, 0xE0));
        temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x148);
        M2C_FIELD(arg0, f32 *, 0x148) = (f32) ((lbl_80385B00 * (lbl_803889D8 * (lbl_803889D0 - temp_f1_2))) + temp_f1_2);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x14C) <= 0) {
            M2C_FIELD(arg0, s16 *, 0x13A) = 0;
            M2C_FIELD(arg0, s32 *, 0x14C) = (s32) ((fn_80015AFC(0) << 9) + 0x3C00);
        }
    }
    temp_f30 = fn_8015EFD0((s32) M2C_FIELD(arg0, s16 *, 0x138));
    temp_f31_2 = fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x138));
    temp_f29 = lbl_80385B00 * (lbl_803889E0 * fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x150)));
    temp_f6 = M2C_FIELD(arg0, f32 *, 0xCC);
    temp_f5 = lbl_80385B00 * (lbl_803889F0 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x150) * 2));
    temp_f10 = M2C_FIELD(arg0, f32 *, 0xE4);
    temp_f8 = ((temp_f30 * temp_f5) - (temp_f31_2 * temp_f29)) + M2C_FIELD(arg0, f32 *, 0xD4);
    temp_f7 = (temp_f31_2 * temp_f5) + (temp_f30 * temp_f29) + temp_f6;
    temp_f9 = lbl_80385B00 * (lbl_803889F4 * ((temp_f7 * temp_f10) + (temp_f8 * M2C_FIELD(arg0, f32 *, 0xEC))));
    M2C_FIELD(arg0, f32 *, 0xCC) = (f32) -((temp_f10 * temp_f9) - temp_f6);
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) -((M2C_FIELD(arg0, f32 *, 0xEC) * temp_f9) - M2C_FIELD(arg0, f32 *, 0xD4));
    temp_f9_2 = M2C_FIELD(arg0, f32 *, 0xFC);
    temp_f3_2 = lbl_80385B00 * (lbl_803889D8 * ((temp_f7 * temp_f9_2) + (temp_f8 * M2C_FIELD(arg0, f32 *, 0x104))));
    M2C_FIELD(arg0, f32 *, 0xCC) = (f32) -((temp_f9_2 * temp_f3_2) - M2C_FIELD(arg0, f32 *, 0xCC));
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) -((M2C_FIELD(arg0, f32 *, 0x104) * temp_f3_2) - M2C_FIELD(arg0, f32 *, 0xD4));
    temp_r7 = M2C_FIELD(arg0, s16 *, 0xE0);
    M2C_FIELD(arg0, s16 *, 0xE0) = (s16) -((lbl_803889F8 * (f32) temp_r7 * lbl_80385B00) - (f32) temp_r7);
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) lbl_803889DC;
    M2C_FIELD(arg0, s16 *, 0xDE) = 0;
    M2C_FIELD(arg0, s16 *, 0xE2) = 0;
    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) (M2C_FIELD(arg0, f32 *, 0xC0) + M2C_FIELD(arg0, f32 *, 0xCC));
    M2C_FIELD(arg0, f32 *, 0xC4) = (f32) (M2C_FIELD(arg0, f32 *, 0xC4) + M2C_FIELD(arg0, f32 *, 0xD0));
    M2C_FIELD(arg0, f32 *, 0xC8) = (f32) (M2C_FIELD(arg0, f32 *, 0xC8) + M2C_FIELD(arg0, f32 *, 0xD4));
    M2C_FIELD(arg0, s16 *, 0xD8) = (s16) (M2C_FIELD(arg0, s16 *, 0xD8) + M2C_FIELD(arg0, s16 *, 0xDE));
    M2C_FIELD(arg0, s16 *, 0xDA) = (s16) (M2C_FIELD(arg0, s16 *, 0xDA) + M2C_FIELD(arg0, s16 *, 0xE0));
    M2C_FIELD(arg0, s16 *, 0xDC) = (s16) (M2C_FIELD(arg0, s16 *, 0xDC) + M2C_FIELD(arg0, s16 *, 0xE2));
    fn_800139B8(arg0 + 0xE4, arg0 + 0xD8, 4, arg0 + 0xC0);
    temp_f29_2 = (lbl_80388A00 * M2C_FIELD(arg0, f32 *, 0x148)) + lbl_803889FC;
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) (temp_f29_2 * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x140)));
    M2C_FIELD(arg0, s16 *, 0x140) = (s16) ((f32) M2C_FIELD(arg0, s16 *, 0x140) + ((lbl_80388A08 * temp_f29_2) + lbl_80388A04));
    M2C_FIELD(arg0, s32 *, 0x14C) = (s32) (M2C_FIELD(arg0, s32 *, 0x14C) - lbl_80385AFC);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x14C) <= 0) {
        M2C_FIELD(arg0, s32 *, 0x14C) = 0;
    }
    M2C_FIELD(arg0, s32 *, 0x150) = (s32) (M2C_FIELD(arg0, s32 *, 0x150) + lbl_80385AFC);
    M2C_FIELD(arg0, s32 *, 0x13C) = (s32) ((lbl_80388A0C * lbl_80385B00) + (f32) M2C_FIELD(arg0, s32 *, 0x13C));
}
