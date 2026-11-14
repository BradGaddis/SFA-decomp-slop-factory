#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800139B8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8007CDC4(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8007DCC8(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8022BDC8;
__declspec(section ".data") extern M2C_UNK lbl_8022BFF8;
extern "C" const f32 lbl_80385B00;
extern "C" const f32 lbl_803881EC;
extern "C" const f32 lbl_803881F0;
extern "C" const f32 lbl_80388200;
extern "C" f32 lbl_80388214;
extern "C" f32 lbl_80388218;
extern "C" const f32 lbl_8038821C;
extern "C" const f32 lbl_8038822C;
extern "C" const f32 lbl_80388230;
extern "C" const f32 lbl_80388234;
extern "C" f32 lbl_80388238;
extern "C" f32 lbl_8038823C;
extern "C" f32 lbl_80388240;
extern "C" const f32 lbl_80388244;

extern "C" void fn_8007BBC0(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    s32 spCC;
    s32 spC8;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f0;
    f32 var_f4;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 temp_r0_7;
    s16 temp_r0_8;
    s16 temp_r3_3;
    s16 temp_r3_4;
    s16 temp_r5;
    s16 temp_r5_2;
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = M2C_FIELD(arg0, void **, 0x32C);
    temp_f31 = lbl_80385B00 * lbl_80385B00;
    var_f4 = lbl_803881EC;
    temp_r0 = M2C_FIELD(temp_r3, s16 *, 6);
    temp_f1 = M2C_FIELD(temp_r3, f32 *, 0x18);
    var_f0 = lbl_80388238;
    if (temp_r0 == 0xA) {
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if ((temp_f1 == lbl_803881F0) && (temp_f1 < lbl_8038823C)) {
            var_f4 = lbl_80385B00 * (lbl_80388200 * M2C_FIELD(((u8 *)&lbl_8022BDC8 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 0xC)), f32 *, 8));
        }
        var_f0 = lbl_80388240;
    } else if (temp_r0 == 0xB) {
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if ((temp_f1 == lbl_803881F0) && (temp_f1 < lbl_8038823C)) {
            var_f4 = lbl_80385B00 * (lbl_80388244 * M2C_FIELD(((u8 *)&lbl_8022BDC8 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 0xC)), f32 *, 8));
        }
        var_f0 = lbl_80388240;
    }
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x104);
    if (temp_r3_2 != NULL) {
        temp_f1_2 = M2C_FIELD(temp_r3_2, f32 *, 0x218);
        M2C_FIELD(temp_r3_2, f32 *, 0x218) = (f32) ((lbl_80385B00 * (lbl_80388218 * (var_f0 - temp_f1_2))) + temp_f1_2);
    }
    temp_f7 = M2C_FIELD(arg0, f32 *, 0x274) * var_f4;
    sp8 = temp_f7;
    temp_f6 = M2C_FIELD(arg0, f32 *, 0x278) * var_f4;
    spC = temp_f6;
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x27C) * var_f4;
    *((s32 *) &sp10) = temp_f5;
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) != 0) {
        temp_f9 = M2C_FIELD(arg0, f32 *, 0x178);
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x174);
        temp_f4 = M2C_FIELD(arg0, f32 *, 0x17C);
        temp_f8 = (temp_f4 * temp_f5) + ((temp_f2 * temp_f7) + (temp_f9 * temp_f6));
        if (temp_f8 < lbl_803881EC) {
            if ((temp_f9 > lbl_803881EC) && (temp_f9 < M2C_FIELD(((u8 *)&lbl_8022BFF8 + (M2C_FIELD(arg0, s16 *, 0x172) * 0xC)), f32 *, 8))) {
                spC = -((temp_f9 * temp_f8) - temp_f6);
                sp8 = -((lbl_80388200 * (temp_f2 * temp_f8)) - temp_f7);
                sp10 = -((lbl_80388200 * (temp_f4 * temp_f8)) - temp_f5);
            } else {
                sp8 = -((temp_f2 * temp_f8) - sp8);
                spC = -((M2C_FIELD(arg0, f32 *, 0x178) * temp_f8) - spC);
                sp10 = -((M2C_FIELD(arg0, f32 *, 0x17C) * temp_f8) - sp10);
            }
        }
    }
    fn_8007CDC4((s32) arg0, (s32) &sp8);
    M2C_FIELD(arg0, u8 *, 0x218) = 0U;
    temp_f4_2 = lbl_80385B00 * lbl_80385B00;
    if ((s8) M2C_FIELD(arg0, u8 *, 0x217) != 0) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x218) != 0) {
            if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) != 0) {
                M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((lbl_80385B00 * (lbl_8038822C * M2C_FIELD(((u8 *)&lbl_8022BDC8 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 0xC)), f32 *, 4))) + M2C_FIELD(arg0, f32 *, 0x14C));
                M2C_FIELD(arg0, u8 *, 0x1FC) = 0U;
            }
            M2C_FIELD(arg0, f32 *, 0x14C) = (f32) -((lbl_8038821C * temp_f4_2) - M2C_FIELD(arg0, f32 *, 0x14C));
            if (M2C_FIELD(arg0, f32 *, 0x14C)) M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((temp_f4_2 * (lbl_80388230 * M2C_FIELD(((u8 *)&lbl_8022BDC8 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 0xC)), f32 *, 4))) + M2C_FIELD(arg0, f32 *, 0x14C));
        } else {
            M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((lbl_80388234 * temp_f4_2) + M2C_FIELD(arg0, f32 *, 0x14C));
        }
        if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) == 0) {
            temp_r5 = M2C_FIELD(arg0, s16 *, 0x1F6);
            M2C_FIELD(arg0, s16 *, 0x1F6) = (s16) ((lbl_80385B00 * (lbl_80388214 * (f32) ((M2C_FIELD(arg0, s16 *, 0x11E) << 5) - temp_r5))) + (f32) temp_r5);
            temp_r5_2 = M2C_FIELD(arg0, s16 *, 0x1F8);
            M2C_FIELD(arg0, s16 *, 0x1F8) = (s16) ((lbl_80385B00 * (lbl_80388214 * (f32) ((-(M2C_FIELD(arg0, s16 *, 0x124) << 5) - (M2C_FIELD(arg0, s16 *, 0x120) << 5)) - temp_r5_2))) + (f32) temp_r5_2);
        }
        temp_r3_3 = M2C_FIELD(arg0, s16 *, 0x1F6);
        M2C_FIELD(arg0, s16 *, 0x1F6) = (s16) -((lbl_80388214 * (f32) temp_r3_3 * lbl_80385B00) - (f32) temp_r3_3);
        temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x1F8);
        M2C_FIELD(arg0, s16 *, 0x1F8) = (s16) -((lbl_80388214 * (f32) temp_r0_2 * lbl_80385B00) - (f32) temp_r0_2);
    }
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((lbl_8038821C * temp_f31) + M2C_FIELD(arg0, f32 *, 0x14C));
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (M2C_FIELD(arg0, f32 *, 0x13C) + M2C_FIELD(arg0, f32 *, 0x148));
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) (M2C_FIELD(arg0, f32 *, 0x140) + M2C_FIELD(arg0, f32 *, 0x14C));
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) (M2C_FIELD(arg0, f32 *, 0x144) + M2C_FIELD(arg0, f32 *, 0x150));
    temp_r3_4 = M2C_FIELD(arg0, s16 *, 0x156);
    temp_f4_3 = lbl_80385B00 * lbl_80385B00;
    M2C_FIELD(arg0, s16 *, 0x1E0) = 0;
    M2C_FIELD(arg0, s16 *, 0x1E2) = temp_r3_4;
    temp_f1_3 = lbl_80388214 * temp_f4_3;
    M2C_FIELD(arg0, s16 *, 0x1E4) = 0;
    M2C_FIELD(arg0, s16 *, 0x15C) = (s16) (lbl_80388218 * (temp_f4_3 * (f32) (s16) (temp_r3_4 - M2C_FIELD(arg0, s16 *, 0x156))));
    M2C_FIELD(arg0, s16 *, 0x15A) = (s16) (lbl_80388218 * (temp_f4_3 * (f32) (s16) -M2C_FIELD(arg0, s16 *, 0x154)));
    M2C_FIELD(arg0, s16 *, 0x15E) = (s16) (lbl_80388218 * (temp_f4_3 * (f32) (s16) -M2C_FIELD(arg0, s16 *, 0x158)));
    temp_r0_3 = M2C_FIELD(arg0, s16 *, 0x15A);
    M2C_FIELD(arg0, s16 *, 0x15A) = (s16) -(((f32) temp_r0_3 * temp_f1_3) - (f32) temp_r0_3);
    temp_r0_4 = M2C_FIELD(arg0, s16 *, 0x15C);
    M2C_FIELD(arg0, s16 *, 0x15C) = (s16) -(((f32) temp_r0_4 * temp_f1_3) - (f32) temp_r0_4);
    temp_r0_5 = M2C_FIELD(arg0, s16 *, 0x15E);
    temp_f4_4 = lbl_80388218 * lbl_80385B00;
    spC8 = 0x43300000;
    M2C_FIELD(arg0, s16 *, 0x15E) = (s16) -(((f32) temp_r0_5 * temp_f1_3) - (f32) temp_r0_5);
    M2C_FIELD(arg0, s16 *, 0x154) = (s16) (M2C_FIELD(arg0, s16 *, 0x154) + M2C_FIELD(arg0, s16 *, 0x15A));
    M2C_FIELD(arg0, s16 *, 0x156) = (s16) (M2C_FIELD(arg0, s16 *, 0x156) + M2C_FIELD(arg0, s16 *, 0x15C));
    M2C_FIELD(arg0, s16 *, 0x158) = (s16) (M2C_FIELD(arg0, s16 *, 0x158) + M2C_FIELD(arg0, s16 *, 0x15E));
    temp_r0_6 = M2C_FIELD(arg0, s16 *, 0x1E6);
    M2C_FIELD(arg0, s16 *, 0x1E6) = (s16) -(((f32) temp_r0_6 * temp_f4_4) - (f32) temp_r0_6);
    temp_r0_7 = M2C_FIELD(arg0, s16 *, 0x1E8);
    M2C_FIELD(arg0, s16 *, 0x1E8) = (s16) -(((f32) temp_r0_7 * temp_f4_4) - (f32) temp_r0_7);
    temp_r0_8 = M2C_FIELD(arg0, s16 *, 0x1EA);
    spCC = temp_r0_8 ^ 0x80000000;
    M2C_FIELD(arg0, s16 *, 0x1EA) = (s16) -(((f32) temp_r0_8 * temp_f4_4) - (f32) temp_r0_8);
    fn_8007DCC8(arg0);
    fn_800139B8(arg0 + 0x274, arg0 + 0x154, 4, arg0 + 0x13C);
}
