#include "types.h"

typedef struct {
    u32 *p;
    u32 v;
} Pair;

extern const f32 lbl_12_rodata_7E0;
extern const f32 lbl_12_rodata_7E4;
extern const f32 lbl_12_rodata_818;
extern const f32 lbl_12_rodata_81C;

extern void fn_800D335C(void *, void *, void *, u32, void *, u32, u32, u32, f32);
extern void fn_800D2EF8(void *, void *);
extern void fn_800D32DC(void *, u32, f32, f32);
extern s32 fn_8001EEC0(void *);
extern void fn_801149DC(void *);
extern void fn_80115344(void *);
extern void fn_80020FD4(void *, s32, void *, void *);
extern void fn_800EB088(u8 *, u32, s32, s32);

s32 fn_12_11D4C(u8 * __restrict p0, u8 * __restrict p1, u8 * __restrict p2) {
    u8 *self_ = p0;
    u8 *self = self_;
    u8 *a2 = p2;
    u8 *a1 = p1;
    u8 out[8];
    Pair p;
    Pair x;
    Pair y;
    f32 d[3];
    s32 c;

    if (a1[0x2A] == 5) {
        return 1;
    }
    if ((*(u16 *) (self + 0x100) & 0x6000) != 0) {
        return 0;
    }
    if (*(s16 *) (self + 0xDE) < 0) {
        return 0;
    }
    if (*(u8 *) (self + 0x1F1) == 0) {
        d[0] = *(f32 *) (a1 + 8) - *(f32 *) (self + 0x70);
        d[1] = *(f32 *) (a1 + 0xC) - *(f32 *) (self + 0x74);
        d[2] = *(f32 *) (a1 + 0x10) - *(f32 *) (self + 0x78);
        p.p = 0;
        p.v = 0xFFFFFFFF;
        fn_800D335C(out, &p, self, 0xD5, d, 0, 2, 1, lbl_12_rodata_7E0);
        x = p;
        fn_800D2EF8(&x, self + 0x40);
        y = p;
        fn_800D32DC(&y, 0, lbl_12_rodata_818, lbl_12_rodata_81C);
        return 0;
    }
    if ((*(u16 *) (self + 0x100) & 0x8000) == 0) {
        return 0;
    }
    /* add `extern f32 fn_8001EEC0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    c = fn_8001EEC0(a1);
    if (c > *(s16 *) (self + 0xDE)) {
        *(u16 *) (self + 0xDE) = 0;
    } else {
        *(u16 *) (self + 0xDE) = (u16) (*(s16 *) (self + 0xDE) - c);
    }
    if (c > 0) {
        *(f32 *) (self + 0xE8) = lbl_12_rodata_7E4;
    }
    if (*(s16 *) (self + 0xDE) > 0) {
        fn_800EB088(a2 + 8, a1[0x2A], 5, 0);
    } else {
        *(u16 *) (self + 0x100) |= 0x6000;
        fn_801149DC(a1 + 4);
        *(u8 *) (self + 0xFE) = 2;
        if ((*(u16 *) (self + 0x100) & 0x80) != 0) {
            fn_80115344(self);
        }
        fn_80020FD4(self, 6, a1, a2);
    }
    return 0;
}
