#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80013160(void *, void *, M2C_UNK);
extern "C" M2C_UNK fn_800134B4(f32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800139B8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80015AFC(M2C_UNK);
extern "C" M2C_UNK fn_80089D18(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);

__declspec(section ".data") extern f32 lbl_8022C198;
__declspec(section ".data") extern f32 lbl_8022C1A8;
extern "C" u32 lbl_80385AEC;
extern "C" f32 lbl_80385B00;
extern "C" const f32 lbl_803881EC;
extern "C" const f32 lbl_80388208;
extern "C" const f32 lbl_80388214;
extern "C" f32 lbl_80388238;
extern "C" f32 lbl_803882B4;
extern "C" const f32 lbl_803882B8;
extern "C" const f32 lbl_803882BC;
extern "C" const f32 lbl_803882C0;
extern "C" const f32 lbl_803882C4;

extern "C" u32 fn_8007F82C(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    M2C_UNK sp1C;
    f32 temp_f28;
    u32 var_r28;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f25;
    f32 *var_r26;
    u32 var_r30;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 *var_r24;
    f32 temp_f26;
    f32 temp_f27;
    f32 sp18;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 var_f1;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s32 var_r22;
    s32 var_r25;
    u32 temp_r3;
    u32 var_r27;
    f32 sp14;
    u32 var_r29;
    f32 temp_f0;

    u8 *sp20;
    u8 *sp24;
    var_f1 = farg0;
    var_r25 = 0;
    temp_f22 = lbl_80385B00 * lbl_80385B00;
    temp_f24 = lbl_803881EC;
    temp_f25 = lbl_803882B4;
    var_r26 = &lbl_8022C198;
    temp_f26 = lbl_80388214;
    var_r24 = &lbl_8022C1A8;
    temp_f27 = lbl_80388208;
    temp_f28 = lbl_803882B8;
    var_r30 = arg0;
    temp_f29 = lbl_80388238;
    var_r29 = arg0;
    var_r28 = arg0;
    temp_f31 = lbl_803882BC;
    var_r27 = arg0;
    var_r22 = 0;
    do {
        sp28 = temp_f24;
        sp2C = temp_f25;
        sp30 = temp_f24;
        fn_80089D18((u32) &sp10, arg1 + 0x13C, var_f1, ((s32)0), ((s32)0), ((s32)0));
        temp_f4 = sp10 - M2C_FIELD(var_r30, f32 *, 0x1E8);
        sp10 = temp_f4;
        temp_f5 = sp14 - M2C_FIELD(var_r30, f32 *, 0x1EC);
        sp14 = temp_f5;
        temp_f5_2 = sp18 - M2C_FIELD(var_r30, f32 *, 0x1F0);
        sp28 += temp_f26 * temp_f4;
        sp2C += temp_f26 * temp_f5;
        *((s32 *) &sp18) = temp_f5_2;
        sp30 += temp_f26 * temp_f5_2;
        temp_f23 = temp_f28 * (temp_f29 - __fres(temp_f29 + (temp_f27 * ((temp_f5_2 * temp_f5_2) + ((temp_f4 * temp_f4) + (temp_f5 * temp_f5))))));
        sp28 += temp_f23 * (f32) (fn_80015AFC(0) - 0x80);
        sp2C += temp_f23 * (f32) (fn_80015AFC(0) - 0x80);
        sp30 += temp_f23 * (f32) (fn_80015AFC(0) - 0x80);
        fn_80013160((void *)(&sp1C),(void *)(&sp28),var_r29 + 0xF8);
        temp_f2 = temp_f31 * __fres(M2C_FIELD(var_r28, f32 *, 0x70)) * temp_f22;
        M2C_FIELD(var_r27, s16 *, 0xE2) = (s16) ((-(u32) sp24 * temp_f2) + (f32) M2C_FIELD(var_r27, s16 *, 0xE2));
        M2C_FIELD(var_r27, s16 *, 0xE4) = (s16) (((u32) sp20 * temp_f2) + (f32) M2C_FIELD(var_r27, s16 *, 0xE4));
        temp_f2_2 = temp_f22 * *var_r26;
        M2C_FIELD(var_r27, s16 *, 0xE2) = (s16) (((f32) -M2C_FIELD(var_r27, s16 *, 0xB2) * temp_f2_2) + (f32) M2C_FIELD(var_r27, s16 *, 0xE2));
        M2C_FIELD(var_r27, s16 *, 0xE4) = (s16) (((f32) -M2C_FIELD(var_r27, s16 *, 0xB4) * temp_f2_2) + (f32) M2C_FIELD(var_r27, s16 *, 0xE4));
        if (var_r22 == 0) {
            M2C_FIELD(var_r27, s16 *, 0xE2) = (s16) ((lbl_80385B00 * (lbl_803882C0 * fn_8015F068(((u32) lbl_80385AEC >> 1U) - var_r25))) + (f32) M2C_FIELD(var_r27, s16 *, 0xE2));
            M2C_FIELD(var_r27, s16 *, 0xE4) = (s16) ((lbl_803882C4 * lbl_80385B00) + (f32) M2C_FIELD(var_r27, s16 *, 0xE4));
        }
        temp_r3_2 = M2C_FIELD(var_r27, s16 *, 0xE2);
        temp_f2_3 = temp_f22 * *var_r24;
        M2C_FIELD(var_r27, s16 *, 0xE2) = (s16) -(((f32) temp_r3_2 * temp_f2_3) - (f32) temp_r3_2);
        temp_r3_3 = M2C_FIELD(var_r27, s16 *, 0xE4);
        M2C_FIELD(var_r27, s16 *, 0xE4) = (s16) -(((f32) temp_r3_3 * temp_f2_3) - (f32) temp_r3_3);
        M2C_FIELD(var_r27, s16 *, 0xE0) = 0;
        M2C_FIELD(var_r27, s16 *, 0xB2) = (s16) (M2C_FIELD(var_r27, s16 *, 0xB2) + M2C_FIELD(var_r27, s16 *, 0xE2));
        M2C_FIELD(var_r27, s16 *, 0xB4) = (s16) (M2C_FIELD(var_r27, s16 *, 0xB4) + M2C_FIELD(var_r27, s16 *, 0xE4));
        if ((s16) M2C_FIELD(var_r27, s16 *, 0xB2) > 0x2000) {
            M2C_FIELD(var_r27, s16 *, 0xB2) = 0x2000;
        }
        if ((s16) M2C_FIELD(var_r27, s16 *, 0xB2) < -0x2000) {
            M2C_FIELD(var_r27, s16 *, 0xB2) = -0x2000;
        }
        if ((s16) M2C_FIELD(var_r27, s16 *, 0xB4) > 0x2000) {
            M2C_FIELD(var_r27, s16 *, 0xB4) = 0x2000;
        }
        if ((s16) M2C_FIELD(var_r27, s16 *, 0xB4) < -0x2000) {
            M2C_FIELD(var_r27, s16 *, 0xB4) = -0x2000;
        }
        sp8 = M2C_FIELD(var_r27, s16 *, 0xC8) + M2C_FIELD(var_r27, s16 *, 0xB0);
        spA = M2C_FIELD(var_r27, s16 *, 0xCA) + M2C_FIELD(var_r27, s16 *, 0xB2);
        spC = M2C_FIELD(var_r27, s16 *, 0xCC) + M2C_FIELD(var_r27, s16 *, 0xB4);
        fn_800139B8(M2C_FIELD(arg1, s32 *, 0x32C) + (((var_r22 + 0x19) * 0x30) + 0xDC8), (s32) &sp8, 0, var_r30 + 0x80);
        temp_f0 = M2C_FIELD(var_r29, f32 *, 0x11C);
        *((s32 *) &sp28) = temp_f0;
        temp_f0_2 = M2C_FIELD(var_r29, f32 *, 0x120);
        sp2C = temp_f0_2;
        temp_f0_3 = M2C_FIELD(var_r29, f32 *, 0x124);
        sp30 = temp_f0_3;
        /* add `extern f32 fn_800134B4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3 = fn_800134B4(M2C_BITWISE(f32, fn_800134B4( (f32)(((s32)0)) , ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        var_r22 += 1;
        var_r28 += 4;
        var_r27 += 6;
        var_r26 += 4;
        var_r25 += 0x2000;
        var_r24 += 4;
        M2C_FIELD(var_r30, f32 *, 0x1E8) = (f32) (M2C_FIELD(var_r29, f32 *, 0x11C) - temp_f0);
        M2C_FIELD(var_r30, f32 *, 0x1EC) = (f32) (M2C_FIELD(var_r29, f32 *, 0x120) - temp_f0_2);
        var_f1 = M2C_FIELD(var_r29, f32 *, 0x124);
        var_r29 += 0x30;
        M2C_FIELD(var_r30, f32 *, 0x1F0) = (f32) (var_f1 - temp_f0_3);
        var_r30 += 0xC;
    } while (var_r22 < 4);
    return temp_r3;
}
