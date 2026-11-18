#include "types.h"

typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
} S0;

typedef struct {
    u32 w[4];
} A4;

extern A4 lbl_8020B090;
extern S0 *lbl_80385DD0;
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];

extern void *fn_8003D1D4(void *a, void *b, s32 c, s32 d);
extern void fn_8008AA5C(void *a, void *b);
extern void fn_800727F0();
extern void fn_80072658();
extern void fn_80072170();

void *fn_80072D9C(void *arg0, s32 arg1, s32 arg2, void *arg3) {
    A4 arr;
    void *r29;
    s16 __attribute__((aligned(16))) r28;
    u32 r31;
    s32 r5;
    s32 r4;
    u8 r3;

    arr = lbl_8020B090;
    if (lbl_80385DD0 == 0) {
        return 0;
    }
    switch (arg1) {
    case 1: {
        s16 *p = (s16 *)((u8 *)lbl_80385DD0->unk0 + arg2 * 8);
        r28 = p[3];
        break;
    }
    case 2: {
        s16 *p = (s16 *)((u8 *)lbl_80385DD0->unk4 + arg2 * 0x18);
        r28 = p[3];
        break;
    }
    case 3: {
        s16 *p = (s16 *)((u8 *)(*lbl_80385DD0).unk8 + arg2 * 0x30);
        r28 = p[4];
        break;
    }
    default:
        return 0;
    }
    r31 = 0x200;
    if (lbl_802A2B60[0x13E] == 8) {
        r5 = 2;
        r4 = 4;
    } else {
        r5 = 1;
        r4 = 3;
    }
    r3 = lbl_802A2B60[0x153];
    if (r3 <= r5) {
        r31 |= 0x100;
    }
    if (r3 >= r4) {
        r31 |= 0x40;
    }
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    r29 = fn_8003D1D4(lbl_802B2900, arg0, -1, 0xC0);
    if (r29 != 0) {
        *(s16 *)((u8 *)r29 + 0xE) = 0xC0;
        *(u8 *)((u8 *)r29 + 4) = 0xC;
        *(s16 *)((u8 *)r29 + 0x38) = arg1;
        *(s16 *)((u8 *)r29 + 0x3A) = arg2;
        *(u32 *)((u8 *)r29 + 0x1C) = arr.w[arg1];
        *(u32 *)((u8 *)r29 + 0x3C) = (u32)arg3;
        *(u32 *)((u8 *)r29 + 0x20) = (u32)fn_800727F0;
        *(u32 *)((u8 *)r29 + 0x2C) = (u32)fn_80072658;
        *(u32 *)((u8 *)r29 + 0x30) = (u32)fn_80072170;
        *(u16 *)((u8 *)r29 + 6) |= 1;
        if (arg1 == 3 && (r28 & 0x1000) && !(r31 & r28)) {
            fn_8008AA5C(r29, (u8 *)lbl_80385DD0->unk8 + arg2 * 0x30);
            *(u32 *)((u8 *)arg0 + arg2 * 4 + 0x3C) = (u32)r29 + 0x40;
        } else {
            *(u32 *)((u8 *)arg0 + arg2 * 4 + 0x3C) = 0;
        }
    }
    return r29;
}
