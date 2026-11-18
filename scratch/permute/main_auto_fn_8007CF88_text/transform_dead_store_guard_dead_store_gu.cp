#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800134B4(f32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800135E8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800139B8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8029B2F0;
extern "C" f32 lbl_80385B00;
extern "C" const f32 lbl_80388200;
extern "C" const f32 lbl_80388228;
extern "C" f32 lbl_80388240;
extern "C" f32 lbl_80388250;
extern "C" const f32 lbl_8038825C;
extern "C" const f32 lbl_80388264;
extern "C" const f32 lbl_80388268;
extern "C" const f32 lbl_8038826C;

extern "C" u32 fn_8007CF88(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    s16 var_r4;
    M2C_UNK sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f31;
    f32 temp_f5;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r3;
    s16 temp_r4;
    s16 temp_r5;
    s16 temp_r5_2;
    s16 temp_r7;
    s16 var_r0;
    s16 var_r3;
    M2C_UNK sp40;
    s16 var_r4_2;
    s16 var_r4_3;
    u8 temp_r5_3;
    s16 var_r6;

    temp_f31 = lbl_80385B00;
    if (((s8) M2C_FIELD(arg0, u8 *, 0x3A2) == 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x115) == 0)) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x117) != 0) {
            var_r0 = (s16) (temp_f31 * (lbl_80388250 * (f32) (M2C_FIELD(arg0, s16 *, 0x1E0) - M2C_FIELD(arg0, s16 *, 0x39E))));
        } else {
            var_r0 = (s16) (lbl_80388268 * (f32) -M2C_FIELD(arg0, s16 *, 0x122) * temp_f31);
        }
        sp8 = var_r0;
        spC = 0;
        spA = (s16) (lbl_80388268 * (f32) M2C_FIELD(arg0, s16 *, 0x120) * temp_f31);
        fn_800139B8((s32) &sp40, arg0 + 0x1E0, 4, 0);
        fn_800139B8((s32) &sp10, (s32) &sp8, 4, 0);
        fn_800134B4(M2C_BITWISE(f32, fn_800134B4(M2C_BITWISE(f32, fn_800134B4( (f32)(M2C_ERROR(/* Read from unset register $f1 */)) , M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_800135E8((s32) &sp40, arg0 + 0x1E0, 4, 0);
        temp_r0 = M2C_FIELD(arg0, s16 *, 0x1E0);
        if (0x3000 < temp_r0) {
            M2C_FIELD(arg0, s16 *, 0x1E0) = 0x3000;
        } else if (temp_r0 < -0x3000) {
            M2C_FIELD(arg0, s16 *, 0x1E0) = -0x3000;
        }
        M2C_FIELD(arg0, s16 *, 0x1E4) = 0;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x3A2) != 0) {
        temp_r7 = M2C_FIELD(arg0, s16 *, 0x1E6);
        temp_f5 = temp_f31 * (lbl_8038825C * (f32) M2C_FIELD(((u8 *)&lbl_8029B2F0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0xBC)), s16 *, 0x14));
        var_r3 = (s16) (((f32) M2C_FIELD(arg0, s16 *, 0x122) * temp_f5) + (f32) temp_r7);
        if ((var_r3 < -0x3000) != 0) {
            var_r3 = -0x3000;
        }
        if (var_r3 > 0x3000) {
            var_r3 = 0x3000;
        }
        M2C_FIELD(arg0, s16 *, 0x1E6) = (s16) ((lbl_80388264 * (temp_f31 * (f32) (var_r3 - temp_r7))) + (f32) M2C_FIELD(arg0, s16 *, 0x1E6));
        temp_r4 = M2C_FIELD(arg0, s16 *, 0x156);
        M2C_FIELD(arg0, s16 *, 0x15C) = (s16) (lbl_80388264 * (temp_f31 * (f32) (s16) ((s32) (((f32) M2C_FIELD(arg0, s16 *, 0x120) * temp_f5) + (f32) temp_r4) - temp_r4)));
        temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x1EA);
        M2C_FIELD(arg0, s16 *, 0x1EA) = (s16) ((lbl_8038826C * ((f32) -temp_r0_2 * temp_f31)) + (f32) temp_r0_2);
        M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) M2C_FIELD(arg0, s16 *, 0x1E6);
        if (M2C_FIELD(arg0, s16 *, 0x1E0)) M2C_FIELD(arg0, s16 *, 0x1E2) = (s16) (M2C_FIELD(arg0, s16 *, 0x156) + M2C_FIELD(arg0, s16 *, 0x1E8));
        M2C_FIELD(arg0, s16 *, 0x398) = (s16) M2C_FIELD(arg0, s16 *, 0x154);
        M2C_FIELD(arg0, s16 *, 0x39A) = (s16) M2C_FIELD(arg0, s16 *, 0x156);
        M2C_FIELD(arg0, s16 *, 0x39C) = (s16) M2C_FIELD(arg0, s16 *, 0x158);
    } else {
        temp_r5 = M2C_FIELD(arg0, s16 *, 0x1E6);
        M2C_FIELD(arg0, s16 *, 0x1E6) = (s16) ((temp_f31 * (lbl_80388200 * (f32) ((s16) (M2C_FIELD(arg0, s16 *, 0x1E0) - M2C_FIELD(arg0, s16 *, 0x154)) - temp_r5))) + (f32) temp_r5);
        temp_r0_3 = M2C_FIELD(arg0, s16 *, 0x1E2) - M2C_FIELD(arg0, s16 *, 0x156);
        var_r4 = temp_r0_3;
        if (temp_r0_3 > 0x2000) {
            var_r4 = 0x2000;
        }
        if (var_r4 < -0x2000) {
            var_r4 = -0x2000;
        }
        temp_r5_2 = M2C_FIELD(arg0, s16 *, 0x1E8);
        M2C_FIELD(arg0, s16 *, 0x1E8) = (s16) ((temp_f31 * (lbl_80388200 * (f32) (var_r4 - temp_r5_2))) + (f32) temp_r5_2);
        temp_r0_4 = M2C_FIELD(arg0, s16 *, 0x1EA);
        M2C_FIELD(arg0, s16 *, 0x1EA) = (s16) ((lbl_8038826C * ((f32) -temp_f31 * temp_r0_4)) + (f32) temp_r0_4);
    }
    temp_r5_3 = M2C_FIELD(arg0, u8 *, 0x3A2);
    var_r4_2 = M2C_FIELD(arg0, s16 *, 0x1E2) - M2C_FIELD(arg0, s16 *, 0x156);
    if (((s8) temp_r5_3 != 0) || ((s8) M2C_FIELD(arg0, u8 *, 0x115) != 0)) {
        var_r4_2 = 0;
        var_r6 = 0;
    } else if ((M2C_FIELD(arg0, s16 *, 0x11E) != 0) || ((s8) M2C_FIELD(arg0, u8 *, 0x117) != 0)) {
        var_r6 = 0;
    } else {
        var_r6 = 0x800;
    }
    if (var_r4_2 > var_r6) {
        var_r4_3 = var_r4_2 - var_r6;
    } else if (var_r4_2 < (s16) -var_r6) {
        var_r4_3 = var_r4_2 + var_r6;
    } else {
        var_r4_3 = 0;
    }
    if ((s8) temp_r5_3 == 0) {
        M2C_FIELD(arg0, s16 *, 0x15C) = (s16) (lbl_80388240 * ((f32) var_r4_3 * temp_f31));
        M2C_FIELD(arg0, s16 *, 0x1E8) = (s16) (M2C_FIELD(arg0, s16 *, 0x1E8) - M2C_FIELD(arg0, s16 *, 0x15C));
    }
    M2C_FIELD(arg0, s16 *, 0x15A) = (s16) (lbl_80388228 * ((f32) -M2C_FIELD(arg0, s16 *, 0x154) * temp_f31));
    M2C_FIELD(arg0, s16 *, 0x15E) = (s16) (lbl_80388228 * ((f32) -M2C_FIELD(arg0, s16 *, 0x158) * temp_f31));
    M2C_FIELD(arg0, s16 *, 0x154) = (s16) (M2C_FIELD(arg0, s16 *, 0x154) + M2C_FIELD(arg0, s16 *, 0x15A));
    M2C_FIELD(arg0, s16 *, 0x156) = (s16) (M2C_FIELD(arg0, s16 *, 0x156) + M2C_FIELD(arg0, s16 *, 0x15C));
    temp_r3 = M2C_FIELD(arg0, s16 *, 0x158);
    M2C_FIELD(arg0, s16 *, 0x158) = (s16) (temp_r3 + M2C_FIELD(arg0, s16 *, 0x15E));
    return (u32) temp_r3;
}
