#pragma ppc_unroll_factor_limit 1
#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern u8 lbl_802A2B60;
__declspec(section ".data") extern u8 lbl_802B2900;
extern f32 lbl_80387104;

extern void fn_80029178();
extern u8 *fn_8003D1D4(u8 *, u32, s32, u32);
extern void fn_8002010C(u8 *, u32, u32);
extern u8 *fn_8001DB04(u32);
extern u8 *fn_8001F194(u32);
extern void fn_80027AD4(u8 *, u32, u32, u32, u32, u32);
extern void fn_800D12C0(u8 *, u32, u8 *, s32, s32);

f32 fn_800293D0(u32 arg0, u32 arg1, u32 arg2, u8 *arg3, u32 arg4) {
    u8 *p;
    u8 *t;

    p = fn_8003D1D4(&lbl_802B2900, M2C_FIELD(&lbl_802A2B60, u32 *, 0x190), -1, 0x400);
    if (p != 0) {
        fn_8002010C(p, 4, 2);
        M2C_FIELD(p, s16 *, 0xE4) = 0;
        M2C_FIELD(p, s8 *, 0xAC) = 2;
        M2C_FIELD(p, void **, 0x20) = (void *) fn_80029178;
        if (arg4 == 0x7B) {
            M2C_FIELD(p, u16 *, 0xC8) |= 0x4000;
        } else {
            M2C_FIELD(p, u16 *, 0xC8) |= 0xC000;
        }
        if (arg3 == 0) {
            arg3 = fn_8001DB04(0);
        }
        M2C_FIELD(p, u8 **, 0x100) = arg3;
        if (arg3 != 0) {
            M2C_FIELD(p, u32 *, 0x104) = M2C_FIELD(arg3, u32 *, 0);
        }
        t = fn_8001F194((u16) arg4);
        fn_80027AD4(p + 0x130, arg0, 5, arg1, arg2, arg4);
        M2C_FIELD(p, f32 *, 0x120) = M2C_FIELD(t, f32 *, 8);
        M2C_FIELD(p, f32 *, 0x124) = (f32) M2C_FIELD(t, s16 *, 4) / M2C_FIELD(p, f32 *, 0x14C);
        fn_800D12C0(p, arg4, p + 0x40, 0, 1);
    }
    return lbl_80387104;
}
