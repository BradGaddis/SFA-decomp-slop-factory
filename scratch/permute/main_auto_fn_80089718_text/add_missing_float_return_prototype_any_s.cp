#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80015AB8(M2C_UNK);
extern "C" M2C_UNK fn_80015AFC(M2C_UNK);
extern "C" M2C_UNK fn_8003CE84(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 fn_80088AE8();
extern "C" u32 fn_80088B00();
extern "C" u32 fn_80089388();

__declspec(section ".data") extern M2C_UNK lbl_8022C7B0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" M2C_UNK lbl_803853D0;
extern "C" f32 lbl_80385B00;
extern "C" const f32 lbl_80388404;
extern "C" const f32 lbl_80388414;
extern "C" const M2C_UNK lbl_80388438;
extern "C" f32 lbl_80388440;
extern "C" f32 lbl_80388444;

extern "C" u32 fn_80089718(u32 arg0, u32 arg1, u32 arg2) {
    f32 temp_f27;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r30;
    s32 var_r25;
    u32 temp_r0;
    u32 temp_r3;
    u32 var_r29;
    void *temp_r24;

    temp_r30 = (arg2 * 4) & 4;
    temp_r0 = *((u8 *)&lbl_803853D0 + temp_r30);
    if (temp_r0 != 0) {
        fn_8003CE84((u32) &lbl_802B2900, temp_r0);
        fn_8003CFD0((u32) &lbl_802B2900, (M2C_UNK)(*((u8 *)&lbl_803853D0 + temp_r30)) );
        *((u8 *)&lbl_803853D0 + temp_r30) = 0;
    }
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x3E4;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = (int *)(&lbl_80388438);
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, float, float, float, float))(fn_80089388);
        temp_f29 = lbl_80388440;
        var_r29 = temp_r3;
        temp_f30 = lbl_80388414;
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        temp_f31 = lbl_80388444;
        temp_r24 = (u8 *)&lbl_8022C7B0 + (arg1 * 0x50);
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32, f32, f32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float, float, float, float, float, float, float))(fn_80088B00);
        var_r25 = 0;
        temp_f27 = lbl_80388404;
        M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *))(fn_80088AE8);
        M2C_FIELD(temp_r3, s16 *, 0x38) = (s16) arg1;
loop_5:
        if (var_r25 < (s16) M2C_FIELD(temp_r24, s16 *, 0x2C)) {
            M2C_FIELD(var_r29, f32 *, 0x3C) = (f32) ((M2C_FIELD(temp_r24, f32 *, 0) * (f32) (fn_80015AB8(2) - 0x8000)) / temp_f29);
            M2C_FIELD(var_r29, f32 *, 0x40) = (f32) ((M2C_FIELD(temp_r24, f32 *, 4) * (f32) (fn_80015AB8(2) - 0x8000)) / temp_f29);
            M2C_FIELD(var_r29, f32 *, 0x44) = (f32) ((M2C_FIELD(temp_r24, f32 *, 8) * (f32) (fn_80015AB8(2) - 0x8000)) / temp_f29);
            M2C_FIELD(var_r29, f32 *, 0x48) = temp_f30;
            M2C_FIELD(var_r29, f32 *, 0x4C) = temp_f30;
            M2C_FIELD(var_r29, f32 *, 0x50) = temp_f30;
            M2C_FIELD(var_r29, f32 *, 0x54) = (f32) (M2C_FIELD(temp_r24, f32 *, 0xC) * (lbl_80385B00 * (f32) (fn_80015AFC(2) - 0x80)) * temp_f31);
            M2C_FIELD(var_r29, f32 *, 0x58) = (f32) (M2C_FIELD(temp_r24, f32 *, 0xC) * (lbl_80385B00 * (f32) (fn_80015AFC(2) - 0x80)) * temp_f31);
            M2C_FIELD(var_r29, f32 *, 0x5C) = (f32) (M2C_FIELD(temp_r24, f32 *, 0xC) * (lbl_80385B00 * (f32) (fn_80015AFC(2) - 0x80)) * temp_f31);
            M2C_FIELD(var_r29, s16 *, 0x60) = (s16) (fn_80015AFC(2) << 8);
            var_r25 += 1;
            M2C_FIELD(var_r29, s16 *, 0x62) = (s16) ((s32) (M2C_FIELD(temp_r24, s16 *, 0x28) * (fn_80015AFC(2) - 0x80)) >> 7);
            M2C_FIELD(var_r29, s16 *, 0x64) = 0;
            M2C_FIELD(var_r29, s16 *, 0x66) = (s16) M2C_FIELD(temp_r24, s16 *, 0x2A);
            M2C_FIELD(temp_r3, f32 *, 0x3D8) = temp_f27;
            M2C_FIELD(temp_r3, f32 *, 0x3DC) = temp_f27;
            M2C_FIELD(temp_r3, f32 *, 0x3E0) = temp_f30;
            M2C_FIELD(var_r29, f32 *, 0x48) = temp_f30;
            M2C_FIELD(var_r29, f32 *, 0x4C) = temp_f30;
            M2C_FIELD(var_r29, f32 *, 0x50) = temp_f30;
            var_r29 += 0x2C;
            goto loop_5;
        }
        M2C_FIELD(temp_r3, s16 *, 0x3A) = (s16) (arg2 & 1);
        *((u8 *)&lbl_803853D0 + temp_r30) = temp_r3;
    }
    return temp_r3;
}
