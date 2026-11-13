#include "types.h"

typedef void (*VtFn)(void *, void *);

extern u8 *fn_8003D1D4();
extern void fn_8002010C();
extern void fn_80020BC4();
extern void fn_11_1F88();
extern f32 lbl_11_rodata_398;
extern const f32 lbl_11_rodata_39C[];
extern f32 lbl_11_rodata_3A0;
extern f32 lbl_11_rodata_3A4;
extern f32 lbl_11_rodata_3A8;
extern u8 lbl_802B2900[];

void fn_11_18A4(u8 *arg0)
{
    f32 vec[4] __attribute__((aligned(16)));
    u8 *t;
    u8 *obj;

    if ((s32) (*(u16 *) (arg0 + 8)) >= *(s32 *) (arg0 + 0x3C)) {
        return;
    }
    if (*(s32 *) (arg0 + 0x38) <= 0) {
        return;
    }
    t = *(u8 * *)(arg0 + 0x44);
    (*(VtFn *) (t + 8)) (vec, t);
    t = *(u8 * *)(arg0 + 0x44);
    if ((obj = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x1A0)) == NULL) {
        goto end;
    }
    fn_8002010C(obj, 4, 0x1B);
    *(u8 *) (obj + 0xAC) = 2;
    *(void **) (obj + 0x20) = (void *) fn_11_1F88;
    *(u16 *) (obj + 0xC8) |= 0x8000;
    *(u16 *) (obj + 0xC8) |= 0x4000;
    *(s16 *) (obj + 0xDE) = 0x96;
    *(s32 *) (obj + 0xA8) = 0x5ED;
    *(f32 *) (obj + 0xEC) = lbl_11_rodata_398;
    *(f32 *) (obj + 0xF0) = lbl_11_rodata_39C[0];
    *(f32 *) (obj + 0x80) = vec[0];
    *(f32 *) (obj + 0x84) = vec[1];
    *(f32 *) (obj + 0x88) = vec[2];
    *(f32 *) (obj + 0x110) = vec[0];
    *(f32 *) (obj + 0x114) = vec[1];
    *(f32 *) (obj + 0x118) = vec[2];
    if (1) {
        if (sizeof (u32) == 4) {
        *(s32 *) (obj + 0x100) = 0;
    } else {
        *(s32 *) (obj + 0x104) = 0;
    }
    }
    if (0) {
        *(s32 *) (obj + 0x104) = 0;
    }
    fn_80020BC4(obj + 0x140);
    *(f32 *) (obj + 0x150) = lbl_11_rodata_3A0;
    *(f32 *) (obj + 0x154) = lbl_11_rodata_3A8;
    *(f32 *) (obj + 0x158) = lbl_11_rodata_3A4;
    *(s32 *) (obj + 0x178) = 0x1000;
    *(s32 *) (obj + 0x17C) = -0x1000;
    *(s32 *) (obj + 0x190) = *(s32 *) (t + 0xC);
    *(s32 *) (obj + 0x194) = *(s32 *) (t + 0x10);
end:
    *(s32 *) (arg0 + 0x38) -= 1;
}
