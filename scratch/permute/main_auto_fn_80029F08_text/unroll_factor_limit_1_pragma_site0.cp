#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" void *memset(void *, s32, s32);
extern "C" u8 *fn_8003D1D4(u8 *, s32, s32, s32);
extern "C" void fn_800D335C(void *, s32 *, u32, s32, s32, s32, s32, s32, f32);
extern "C" void fn_800D2EF8(s32 *, u32);
extern "C" void fn_800D32DC(s32 *, s32, f32, f32);
extern "C" void fn_8003D6F0();
extern "C" void fn_80029A8C();
extern "C" void fn_80029AD0();

__declspec(section ".data") extern u8 lbl_802A2B60[];
__declspec(section ".data") extern u8 lbl_802A3050[];
__declspec(section ".data") extern u8 lbl_802B2900[];
__declspec(section ".sdata") extern const f32 lbl_8038711C;
__declspec(section ".sdata") extern const f32 lbl_80387128;
__declspec(section ".sdata") extern f32 lbl_8038712C;

typedef struct {
    f64 d[22];
    f32 v[4];
} Blk;

extern "C" u32 fn_80029F08(u8 const *arg0, s32 arg1) {
    Blk blk __attribute__((aligned(16)));
    s32 p28[2];
    s32 p20[2];
    s32 out18[2];
    s32 p10[2];
    u32 obj;

    memset((void *)(&blk),0,0x40);
    blk.v[0] = *(f32 *)(arg0 + 0);
    blk.v[1] = *(f32 *)((u8 *)arg0 + 4);
    blk.v[2] = *(f32 *)(arg0 + 8);
    blk.v[3] = lbl_8038712C;
    obj = (u32)fn_8003D1D4((u8 *)(lbl_802B2900),*(s32 *)(lbl_802A2B60 + 0x18C),-1,0x130);
    if (obj) {
        *(u32 *)(obj + 0x20) = (u32)fn_80029AD0;
        *(u32 *)(obj + 0x24) = (u32)fn_80029A8C;
        *(u32 *)(obj + 0x2C) = (u32)fn_8003D6F0;
        *(s16 *)(obj + 0xE) = 0x130;
        *(f32 *)(obj + 0xC0) = lbl_8038711C;
        *(f32 *)(obj + 0xC4) = lbl_8038711C;
        *(f32 *)(obj + 0xC8) = lbl_8038711C;
        *(f32 *)(obj + 0x80) = blk.v[0];
        *(f32 *)(obj + 0x84) = blk.v[1];
        *(f32 *)(obj + 0x88) = blk.v[2];
        *(Blk *)(obj + 0xE0) = blk;
        *(f32 *)(obj + 0x110) = lbl_8038711C;
        *(f32 *)(obj + 0x114) = lbl_8038711C;
        *(f32 *)(obj + 0x118) = lbl_8038711C;
        *(s32 *)(obj + 0xA8) = 0x261;
        *(f32 *)(obj + 0x9C) = lbl_8038712C;
        *(f32 *)(obj + 0xA0) = lbl_8038712C;
        *(f32 *)(obj + 0xA4) = lbl_8038712C;
        *(s16 *)(obj + 0xCC) = arg1;
        *(f32 *)(obj + 0xD0) = lbl_80387128 *
            ((f32) * (s16 *)(lbl_802A3050 + 0x1E2) / (f32) * (s16 *)(lbl_802A3050 + 0x1E0));
        p10[8] = 0;
        p10[1] = -1;
        fn_800D335C(out18, p10, obj, 0x56, 0, 0, 0, 1, lbl_8038712C);
        p20[0] = *p10;
        p20[1] = p10[1];
        fn_800D2EF8(p20, obj + 0x40);
        p28[0] = p10[0];
        p28[1] = p10[1];
        fn_800D32DC(p28, 1, lbl_8038711C, lbl_8038711C);
        *(u16 *)(obj + 6) = *(u16 *)(obj + 6) | 1;
        *(u32 *)(obj + 0x34) = *(u32 *)(obj + 0x34) + 1;
    }
    return obj;
}
