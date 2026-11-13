#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80014E84(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8001F4C0(void *, M2C_UNK);
extern "C" M2C_UNK fn_8002010C(M2C_UNK, M2C_UNK, f32, M2C_UNK);
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80067D2C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 fn_801207D0();
extern "C" u32 fn_801203DC();

__declspec(section ".data") extern M2C_UNK lbl_80215B10;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" const s32 lbl_8038A6C8;
extern "C" const u16 lbl_8038A6CC;
extern "C" const f32 lbl_8038A6DC;
extern "C" f32 lbl_8038A7B8;

extern "C" u32 fn_801201FC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    u16 sp14;
    s32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r3;
    void *temp_r30;

    if ((s8) arg3 > 1) {
        return 0U;
    }
  temp_r3 = temp_ret;
     /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
     temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x160U);
    if (temp_r3 != 0) {
        temp_r30 = (void *)(temp_r3 + 0x40);
        fn_8002010C(temp_r3, 4U, M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */));
        M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) lbl_8038A7B8;
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, float, float))(fn_801203DC);
        M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *))(fn_801207D0);
        M2C_FIELD(temp_r30, u8 *, 0x70) = (u8) ((M2C_FIELD(temp_r30, u8 *, 0x70) & ~0x80) | ((((s8) arg3 != 0) << 7) & 0x80));
        M2C_FIELD(temp_r30, f32 *, 0x40) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r30, f32 *, 0x44) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r30, f32 *, 0x48) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r30, s32 *, 0x50) = (s32) M2C_FIELD(arg2, s16 *, 0);
        M2C_FIELD(temp_r30, s32 *, 0x54) = (s32) M2C_FIELD(arg2, s16 *, 2);
        M2C_FIELD(temp_r30, s32 *, 0x58) = (s32) M2C_FIELD(arg2, s16 *, 4);
        sp8 = (s16) M2C_FIELD(temp_r3, s32 *, 0x90);
        spA = (s16) M2C_FIELD(temp_r3, s32 *, 0x94);
        spC = (s16) M2C_FIELD(temp_r3, s32 *, 0x98);
        fn_80014E84((u32) temp_r30, (u32) &sp8, (u32) M2C_FIELD(temp_r3, u8 *, 0xAC), temp_r3 + 0x80);
        fn_8001F4C0((void *) temp_r3, 0x3E8);
        M2C_FIELD(temp_r3, s16 *, 0xE4) = 1;
        var_r3 = 0x2B5;
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFFFFFD);
        if ((s8) arg3 == 0) {
            var_r3 = 0x2B3;
        }
        M2C_FIELD(temp_r3, u32 *, 0x34) = fn_80067D2C(var_r3, temp_r3, 0U, (u32) temp_r30, 0x11FFU);
        M2C_FIELD(temp_r3, u32 *, 0x118) = arg0;
        M2C_FIELD(temp_r3, s32 *, 0x11C) = (s32) M2C_FIELD(arg0, M2C_UNK *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x108) = (f32) lbl_8038A6DC;
        if ((s8) arg3 == 0) {
            M2C_FIELD(temp_r30, s32 *, 0x68) = 0x1BED;
            M2C_FIELD(temp_r3, s32 *, 0x100) = 0x3555;
            sp18 = M2C_FIELD(&lbl_80215B10, s32 *, 0);
            sp1C = M2C_FIELD(&lbl_80215B10, s32 *, 4);
            sp20 = M2C_FIELD(&lbl_80215B10, s32 *, 8);
            sp10 = lbl_8038A6C8;
            sp14 = lbl_8038A6CC;
            fn_801201FC(temp_r3, (u32) &sp18, (u32) &sp10, 1U);
        } else {
            M2C_FIELD(temp_r30, s32 *, 0x68) = 0x1BEF;
            M2C_FIELD(temp_r3, s32 *, 0x100) = 0x6AAA;
        }
    }
    return temp_r3;
}
