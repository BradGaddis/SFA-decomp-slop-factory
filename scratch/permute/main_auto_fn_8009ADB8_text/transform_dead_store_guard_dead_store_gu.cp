#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80040BC0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80040EE0(void *);

extern "C" f32 lbl_80385B00;
extern "C" const f32 lbl_803888F8;
extern "C" const f32 lbl_803888FC;

extern "C" void fn_8009ADB8(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r5;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0x17C);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f0 == lbl_80385B00) {
        M2C_FIELD(arg0, f32 *, 0x18C) = (f32) M2C_FIELD(arg0, f32 *, 0x180);
        M2C_FIELD(arg0, f32 *, 0x190) = (f32) M2C_FIELD(arg0, f32 *, 0x184);
        if (M2C_FIELD(arg0, f32 *, 0x190)) M2C_FIELD(arg0, f32 *, 0x194) = (f32) M2C_FIELD(arg0, f32 *, 0x188);
        M2C_FIELD(arg0, s16 *, 0x1B6) = (s16) M2C_FIELD(arg0, s16 *, 0x1B0);
        M2C_FIELD(arg0, s16 *, 0x1B8) = (s16) M2C_FIELD(arg0, s16 *, 0x1B2);
        M2C_FIELD(arg0, s16 *, 0x1BA) = (s16) M2C_FIELD(arg0, s16 *, 0x1B4);
    } else {
        temp_f6 = M2C_FIELD(arg0, f32 *, 0x18C);
        temp_f7 = lbl_80385B00 * __fres(temp_f0);
        M2C_FIELD(arg0, f32 *, 0x18C) = (f32) (((M2C_FIELD(arg0, f32 *, 0x180) - temp_f6) * temp_f7) + temp_f6);
        M2C_FIELD(arg0, f32 *, 0x190) = (f32) (((M2C_FIELD(arg0, f32 *, 0x184) - M2C_FIELD(arg0, f32 *, 0x190)) * temp_f7) + M2C_FIELD(arg0, f32 *, 0x190));
        M2C_FIELD(arg0, f32 *, 0x194) = (f32) (((M2C_FIELD(arg0, f32 *, 0x188) - M2C_FIELD(arg0, f32 *, 0x194)) * temp_f7) + M2C_FIELD(arg0, f32 *, 0x194));
        temp_r5 = M2C_FIELD(arg0, s16 *, 0x1B6);
        M2C_FIELD(arg0, s16 *, 0x1B6) = (s16) (((f32) (s16) (M2C_FIELD(arg0, s16 *, 0x1B0) - temp_r5) * temp_f7) + (f32) temp_r5);
        M2C_FIELD(arg0, s16 *, 0x1B8) = (s16) (((f32) (s16) (M2C_FIELD(arg0, s16 *, 0x1B2) - M2C_FIELD(arg0, s16 *, 0x1B8)) * temp_f7) + (f32) M2C_FIELD(arg0, s16 *, 0x1B8));
        M2C_FIELD(arg0, s16 *, 0x1BA) = (s16) (((f32) (s16) (M2C_FIELD(arg0, s16 *, 0x1B4) - M2C_FIELD(arg0, s16 *, 0x1BA)) * temp_f7) + (f32) M2C_FIELD(arg0, s16 *, 0x1BA));
    }
    temp_f7_2 = lbl_803888F8 * lbl_80385B00 * lbl_80385B00;
    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) (((M2C_FIELD(arg0, f32 *, 0x18C) - M2C_FIELD(arg0, f32 *, 0x198)) * temp_f7_2) + M2C_FIELD(arg0, f32 *, 0x1A4));
    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) (((M2C_FIELD(arg0, f32 *, 0x190) - M2C_FIELD(arg0, f32 *, 0x19C)) * temp_f7_2) + M2C_FIELD(arg0, f32 *, 0x1A8));
    M2C_FIELD(arg0, f32 *, 0x1AC) = (f32) (((M2C_FIELD(arg0, f32 *, 0x194) - M2C_FIELD(arg0, f32 *, 0x1A0)) * temp_f7_2) + M2C_FIELD(arg0, f32 *, 0x1AC));
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x1A4);
    temp_f3 = lbl_803888FC * lbl_80385B00;
    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) ((temp_f2 * temp_f3) + temp_f2);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x1A8);
    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) ((temp_f1 * temp_f3) + temp_f1);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x1AC);
    M2C_FIELD(arg0, f32 *, 0x1AC) = (f32) ((temp_f1_2 * temp_f3) + temp_f1_2);
    temp_f5 = lbl_803888F8 * lbl_80385B00 * lbl_80385B00;
    M2C_FIELD(arg0, s16 *, 0x1C2) = (s16) (((f32) (s16) (M2C_FIELD(arg0, s16 *, 0x1B6) - M2C_FIELD(arg0, s16 *, 0x1BC)) * temp_f5) + (f32) M2C_FIELD(arg0, s16 *, 0x1C2));
    M2C_FIELD(arg0, s16 *, 0x1C4) = (s16) (((f32) (s16) (M2C_FIELD(arg0, s16 *, 0x1B8) - M2C_FIELD(arg0, s16 *, 0x1BE)) * temp_f5) + (f32) M2C_FIELD(arg0, s16 *, 0x1C4));
    M2C_FIELD(arg0, s16 *, 0x1C6) = (s16) (((f32) (s16) (M2C_FIELD(arg0, s16 *, 0x1BA) - M2C_FIELD(arg0, s16 *, 0x1C0)) * temp_f5) + (f32) M2C_FIELD(arg0, s16 *, 0x1C6));
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x1C2);
    temp_f3_2 = lbl_803888FC * lbl_80385B00;
    M2C_FIELD(arg0, s16 *, 0x1C2) = (s16) (((f32) temp_r0 * temp_f3_2) + (f32) temp_r0);
    temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x1C4);
    M2C_FIELD(arg0, s16 *, 0x1C4) = (s16) (((f32) temp_r0_2 * temp_f3_2) + (f32) temp_r0_2);
    temp_r0_3 = M2C_FIELD(arg0, s16 *, 0x1C6);
    M2C_FIELD(arg0, s16 *, 0x1C6) = (s16) (((f32) temp_r0_3 * temp_f3_2) + (f32) temp_r0_3);
    M2C_FIELD(arg0, f32 *, 0x198) = (f32) (M2C_FIELD(arg0, f32 *, 0x198) + M2C_FIELD(arg0, f32 *, 0x1A4));
    M2C_FIELD(arg0, f32 *, 0x19C) = (f32) (M2C_FIELD(arg0, f32 *, 0x19C) + M2C_FIELD(arg0, f32 *, 0x1A8));
    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) (M2C_FIELD(arg0, f32 *, 0x1A0) + M2C_FIELD(arg0, f32 *, 0x1AC));
    M2C_FIELD(arg0, s16 *, 0x1BC) = (s16) (M2C_FIELD(arg0, s16 *, 0x1BC) + M2C_FIELD(arg0, s16 *, 0x1C2));
    M2C_FIELD(arg0, s16 *, 0x1BE) = (s16) (M2C_FIELD(arg0, s16 *, 0x1BE) + M2C_FIELD(arg0, s16 *, 0x1C4));
    M2C_FIELD(arg0, s16 *, 0x1C0) = (s16) (M2C_FIELD(arg0, s16 *, 0x1C0) + M2C_FIELD(arg0, s16 *, 0x1C6));
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) M2C_FIELD(arg0, f32 *, 0x198);
    M2C_FIELD(arg0, f32 *, 0x44) = (f32) M2C_FIELD(arg0, f32 *, 0x19C);
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) M2C_FIELD(arg0, f32 *, 0x1A0);
    M2C_FIELD(arg0, s32 *, 0x50) = (s32) M2C_FIELD(arg0, s16 *, 0x1BC);
    M2C_FIELD(arg0, s32 *, 0x54) = (s32) M2C_FIELD(arg0, s16 *, 0x1BE);
    M2C_FIELD(arg0, s32 *, 0x58) = (s32) M2C_FIELD(arg0, s16 *, 0x1C0);
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) (M2C_FIELD(arg0, f32 *, 0x17C) - lbl_80385B00);
    if (fn_80040EE0((void *)((void *) arg0)) != 0U) {
        fn_80040BC0(arg0 + 0x110, 0);
        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
        M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(arg0, f32 *, 0x12C);
    }
}
