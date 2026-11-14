#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80014E84(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80067D2C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015FFD4(M2C_UNK);

extern "C" void memcpy(void *, const void *, u32);
extern "C" void fn_8002010C(u32, u32, u32);
__declspec(section ".data") extern M2C_UNK lbl_8021D1E0;
__declspec(section ".data") extern M2C_UNK lbl_80223460;
__declspec(section ".data") extern M2C_UNK lbl_8025F974;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" const f32 lbl_8038A6D8;
extern "C" const f32 lbl_8038A6E0;

typedef struct {
    u8 b7 : 1;
    u8 b6 : 1;
    u8 b5 : 1;
    u8 b4 : 1;
    u8 b3 : 1;
    u8 b2 : 1;
    u8 b1 : 1;
    u8 b0 : 1;
} Bit8;

    extern "C" void fn_80121664();
    extern "C" void fn_8011F714();
    extern "C" void fn_801218F0();
    extern "C" void fn_8011F488();
    extern "C" void fn_8015E8DC(void *, void *, f32);
extern "C" u32 fn_8011F1D0(u32 arg0, u32 arg1, u32 arg2) {
    s16 spC;
    s8 count;
    s16 spA;
    s16 sp8;
    M2C_UNK *var_r24_2;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r0_2;
    s32 var_r25_2;
    s32 var_r26;
    u32 temp_r0;
    u32 temp_ret;
    u32 var_r23;
    u32 var_r24;
    u32 var_r25;
    u32 var_r3;
    u8 temp_r23;
    void *temp_r3;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0xE0);
    var_r3 = temp_ret;
    if (var_r3 == 0) {
        goto block_13;
    }
    fn_8002010C(var_r3, 1U, 0U);
    M2C_FIELD(var_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_8011F488);
    M2C_FIELD(var_r3, u32 (**)(u32, f32), 0x2C) = (unsigned int (*)(unsigned int, float)) (fn_801218F0);
    M2C_FIELD(var_r3, u32 (**)(s32), 0x24) = (unsigned int (*)(int)) (fn_8011F714);
    M2C_FIELD(var_r3, void (**)(void *), 0x28) = (void (*)(void *)) (fn_80121664);
    M2C_FIELD(var_r3, u16 *, 6) = (u16) (M2C_FIELD(var_r3, u16 *, 6) | 1);
    M2C_FIELD(var_r3, u8 *, 0xC4) = 3U;
    temp_r23 = M2C_FIELD(var_r3, u8 *, 0xC4);
    /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r24 = fn_8015FFD4((s8) temp_r23 * 0xC0);
    count = (s8) temp_r23;
    if (var_r24 != 0) {
        goto block_3;
    }
    var_r24 = 0;
    goto block_6;
block_3:
    temp_f29 = M2C_FIELD(&lbl_80223460, f32 *, 0);
    temp_f28 = lbl_8038A6D8;
    temp_f30 = M2C_FIELD(&lbl_80223460, f32 *, 4);
    var_r25 = var_r24;
    temp_f31 = M2C_FIELD(&lbl_80223460, f32 *, 8);
    var_r26 = 0;
    goto loop_5;
block_4:
    memcpy((void *)((void *) var_r25),(const void *) var_r3,0x38);
    M2C_FIELD(var_r25, s32 *, 0x34) = -1;
    M2C_FIELD(var_r25, f32 *, 0x80) = temp_f28;
    M2C_FIELD(var_r25, f32 *, 0x84) = temp_f28;
    M2C_FIELD(var_r25, f32 *, 0x88) = temp_f28;
    M2C_FIELD(var_r25, s32 *, 0x90) = 0;
    M2C_FIELD(var_r25, s32 *, 0x94) = 0;
    M2C_FIELD(var_r25, s32 *, 0x98) = 0;
    memcpy((void *)((void *) (var_r25 + 0x40)),(const void *) &lbl_8021D1E0,0x40);
    M2C_FIELD(var_r25, f32 *, 0x9C) = temp_f29;
    var_r26 += 1;
    M2C_FIELD(var_r25, f32 *, 0xA0) = temp_f30;
    M2C_FIELD(var_r25, f32 *, 0xA4) = temp_f31;
    M2C_FIELD(var_r25, s32 *, 0xA8) = 0;
    M2C_FIELD(var_r25, s8 *, 0xAC) = 0;
    M2C_FIELD(var_r25, s16 *, 0xB0) = 0;
    var_r25 += 0xC0;
loop_5:
    if (var_r26 < count) {
        goto block_4;
    }
block_6:
    M2C_FIELD(var_r3, u32 *, 0xC0) = var_r24;
    temp_r0 = M2C_FIELD(var_r3, u32 *, 0xC0);
    if (temp_r0 != 0) {
        goto block_8;
    }
    return fn_8003CFD0((u32) &lbl_802B2900, var_r3);
block_8:
    M2C_FIELD(var_r3, u32 *, 0xD0) = arg0;
    var_r23 = temp_r0;
    var_r24_2 = &lbl_8025F974;
    var_r25_2 = 0;
    M2C_FIELD(var_r3, u8 ***, 0xD4) = (unsigned char **) ((s32) M2C_FIELD(arg0, M2C_UNK *, 0));
loop_9:
    if (M2C_FIELD(var_r24_2, s16 *, 0x14) == 0) {
        goto block_11;
    }
    temp_r3 = (void *) (var_r23 + 0x80);
    M2C_FIELD(var_r23, f32 *, 0x80) = (f32) M2C_FIELD(var_r24_2, f32 *, 8);
    M2C_FIELD(var_r23, f32 *, 0x84) = (f32) M2C_FIELD(var_r24_2, f32 *, 0xC);
    M2C_FIELD(var_r23, f32 *, 0x88) = (f32) M2C_FIELD(var_r24_2, f32 *, 0x10);
    fn_8015E8DC((void *)(temp_r3),(void *)(temp_r3),lbl_8038A6E0);
    ((Bit8 *) ((u8 *) var_r23 + 0xB0))->b7 = 1;
    goto block_12;
block_11:
    M2C_FIELD(var_r23, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(var_r23, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(var_r23, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(var_r23, s32 *, 0x90) = (s32) M2C_FIELD(arg2, s32 *, 0);
    M2C_FIELD(var_r23, s32 *, 0x94) = (s32) M2C_FIELD(arg2, s32 *, 4);
    M2C_FIELD(var_r23, s32 *, 0x98) = (s32) M2C_FIELD(arg2, s32 *, 8);
block_12:
    sp8 = (s16) M2C_FIELD(var_r23, s32 *, 0x90);
    spA = (s16) M2C_FIELD(var_r23, s32 *, 0x94);
    spC = (s16) M2C_FIELD(var_r23, s32 *, 0x98);
    fn_80014E84(var_r23 + 0x40, (u32) &sp8, (u32) M2C_FIELD(var_r23, u8 *, 0xAC), var_r23 + 0x80);
    (void) spC;
    var_r3 = fn_80067D2C(M2C_FIELD(var_r24_2, u32 *, 4), var_r23, 0U, var_r23 + 0x40, 0x21FFU);
    M2C_FIELD(var_r23, u32 *, 0x34) = var_r3;
    var_r25_2 += 1;
    temp_r0_2 = M2C_FIELD(var_r24_2, s32 *, 0);
    var_r24_2 = (M2C_UNK *)((u8 *) var_r24_2 + 0x18);
    M2C_FIELD(var_r23, s32 *, 0xA8) = temp_r0_2;
    var_r23 += 0xC0;
    if ((var_r25_2 < 3) != 0) {
        goto loop_9;
    }
block_13:
    return var_r3;
}
