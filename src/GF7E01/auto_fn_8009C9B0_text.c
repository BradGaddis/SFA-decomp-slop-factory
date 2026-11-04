#include "types.h"
extern u32 fn_8009B434();
extern u32 fn_8009B53C();
extern u32 fn_8009B570();
extern u32 fn_8009B648();
extern u32 fn_8009B674();

__declspec(section ".data") extern M2C_UNK lbl_8020B894;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_803888B8;

u32 fn_8009C9B0(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 temp_r3;
    u32 temp_ret;

    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg1, -1U, 0x400U);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x140;
        fn_8002010C(temp_r3, 4U, 0xCDU);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8020B894;
        fn_8001F4C0((void *) temp_r3, 0xBB8);
        M2C_FIELD(temp_r3, s16 *, 0x120) = (s16) M2C_FIELD(temp_r3, s16 *, 0xDE);
        M2C_FIELD(temp_r3, s16 *, 0xE4) = 1;
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x800);
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x4000);
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x8000);
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32, f32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, float, float, float, float, float, float))(fn_8009B674);
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *))(fn_8009B648);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float, float))(fn_8009B570);
        M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *))(fn_8009B53C);
        M2C_FIELD(temp_r3, u32 (**)(u32, u32, u32), 0xC4) = fn_8009B434;
        M2C_FIELD(temp_r3, s16 *, 0x118) = (s16) arg0;
        M2C_FIELD(temp_r3, s16 *, 0x11C) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x11A) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x114) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x122) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) lbl_803888B8;
        M2C_FIELD(temp_r3, f32 *, 0x128) = (f32) lbl_803888B8;
        M2C_FIELD(temp_r3, f32 *, 0x12C) = (f32) lbl_803888B8;
        M2C_FIELD(temp_r3, f32 *, 0x130) = (f32) lbl_803888B8;
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) M2C_FIELD(arg2, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x108) = (f32) M2C_FIELD(arg2, f32 *, 8);
        M2C_FIELD(temp_r3, s16 *, 0x10C) = (s16) M2C_FIELD(arg3, s16 *, 0);
        M2C_FIELD(temp_r3, s16 *, 0x10E) = (s16) M2C_FIELD(arg3, s16 *, 2);
        M2C_FIELD(temp_r3, s16 *, 0x110) = (s16) M2C_FIELD(arg3, s16 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg2, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg2, f32 *, 8);
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(arg3, s16 *, 0);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(arg3, s16 *, 2);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(arg3, s16 *, 4);
        fn_80014E84(temp_r3 + 0x40, temp_r3 + 0x10C, 4U, temp_r3 + 0x100);
        M2C_FIELD(temp_r3, s16 *, 0x11E) = fn_80067D2C(0x14FU, temp_r3, 0U, temp_r3 + 0x40, 0x19FFU);
    }
    return temp_r3;
}
