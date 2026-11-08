#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_80387438;
extern const f32 lbl_80387448;
extern f32 lbl_80387468;
extern f32 lbl_80387474;
extern f32 lbl_80387478;

extern u32 fn_8003D1D4(u32, u32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern u32 fn_80091A44(s32, s32, s32, s32, s32, f32);
extern void fn_800D335C(void *, void *, void *, s32, s32, s32, s32, s32, f32);
extern void fn_800D2D78(void *, void *);
extern void fn_800D32DC(void *, s32, f32, f32);
extern void fn_800F122C(void *, f32);
extern void fn_8003A468(void);
extern void fn_8003A5C4(void);
extern void fn_8003A594(void);

typedef struct {
    u8 b7 : 1;
    u8 rest : 7;
} Bits8;

typedef struct {
    u32 a;
    u32 b;
} Pair;

u32 fn_8003A95C(u32 arg0)
{
    Pair sp18;
    Pair sp10;
    Pair sp8;
    u32 ret;
    u8 *p;
    u32 *q;
    u8 var_r4;
    u32 a;
    u32 b;

    ret = fn_8003D1D4((u32)lbl_802B2900, arg0, -1, 0x110);
    if (ret != 0) {
    p = (u8 *)ret;
    fn_8002010C(p, 2, 0x14);
    *(u16 *)(p + 0xC8) = 0x7F0;
    var_r4 = *(u8 *)(arg0 + 0xE6);
    if (var_r4 < 4) {
        *(u16 *)(p + 0xC8) = *(u16 *)(p + 0xC8) | (1 << var_r4);
    }
    *(s8 *)(p + 0xCC) = 0x1D;
    *(u32 *)(p + 0xC4) = (u32)&fn_8003A468;
    *(u32 *)(p + 0x20) = (u32)&fn_8003A5C4;
    *(u32 *)(p + 0x2C) = 0;
    *(u32 *)(p + 0x28) = (u32)&fn_8003A594;
    *(u32 *)(p + 0xF8) = arg0;
    if (arg0 != 0) {
        *(s32 *)(p + 0xFC) = *(s32 *)arg0;
    }
    *(f32 *)(p + 0xEC) = lbl_80387468;
    *(f32 *)(p + 0xF0) = lbl_80387438;
    ((Bits8 *)(p + 0xB0))->b7 = 1;
    *(s8 *)(p + 0xAC) = 2;
    *(u16 *)(p + 0x06) = *(u16 *)(p + 0x06) | 2;
    *(s16 *)(p + 0x104) = *(u8 *)(arg0 + 0xE6);
    var_r4 = *(u8 *)(arg0 + 0xE6);
    if (var_r4 < 4) {
        *(u32 *)(p + 0x100) = fn_80091A44(var_r4, 0xB2, 0, 0, 0, lbl_80387448);
    } else {
        *(u32 *)(p + 0x100) = 0xFFFFFFFF;
    }
    *(s16 *)(p + 0x106) = 0;
    fn_800D335C(&sp18, p + 0xE4, p, 0x2A1, 0, 0, 0, 1, lbl_80387474);

    q = *(u32 **)(p + 0xE4);
    var_r4 = 0;
    if (q != NULL && *q == *(u32 *)(p + 0xE8)) {
        var_r4 = 1;
    }
    if (var_r4 != 0) {
        sp10.a = *(volatile u32 *)(p + 0xE4);
        sp10.b = *(u32 *)(p + 0xE8);
        fn_800D2D78(&sp10, p + 0x70);
        a = *(u32 *)(p + 0xE4);
        b = *(u32 *)(p + 0xE8);
        sp8.a = a;
        sp8.b = b;
        fn_800D32DC(&sp8, 1, lbl_80387438, lbl_80387438);
        q = *(u32 **)(p + 0xE4);
        var_r4 = 0;
        if (q != NULL && *q == *(u32 *)(p + 0xE8)) {
            var_r4 = 1;
        }
        q = (var_r4 != 0) ? q : NULL;
        fn_800F122C(*(void **)((u8 *)q + 0x1D8), lbl_80387478);
    }
        return ret;
    }
    return 0;
}
