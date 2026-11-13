#include "types.h"

extern void fn_17_494C();
extern void fn_17_4A94();
extern void fn_17_4B2C();
extern void fn_17_4B78();
extern void fn_17_4BB8();
extern void fn_17_B548();
extern u8 *lbl_17_bss_268;
extern u8 lbl_17_data_E8[];
extern const f32 lbl_17_rodata_C0;
extern u8 lbl_802B2900[];

extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(void *, s32, s32, s32);
extern void fn_8001F4C0(void *, s32);
extern s16 fn_80067D2C(s32, void *, s32, void *, s32);

typedef struct {
    void **p;
    s32 v;
} Ent;

typedef struct {
    u8 b7 : 1;
    u8 b6 : 1;
    u8 b5 : 1;
    u8 b4 : 1;
    u8 b3 : 1;
    u8 b2 : 1;
    u8 b1 : 1;
    u8 b0 : 1;
} Flags;

void fn_17_4684(void *arg0) {
    s16 tmp;
    s32 i;
    u8 *dat;
    Ent *e;
    u8 *t;
    s32 j;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    t = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x190);
    if (t != NULL) {
        fn_8002010C(t, 4, 0x99, 0x190);
        tmp = *(s16 *) (t + 0xDE);
        fn_8001F4C0(t, (u16) * (s16 *) (lbl_17_bss_268 + 0x20));
        *(s16 *) (t + 0xE4) = *(s16 *) (lbl_17_bss_268 + 0x22);
        *(void **) (t + 0xC4) = (void *) fn_17_494C;
        *(void **) (t + 0x20) = (void *) fn_17_4BB8;
        *(void **) (t + 0x24) = (void *) fn_17_4B78;
        *(void **) (t + 0x2C) = (void *) fn_17_4B2C;
        *(void **) (t + 0x28) = (void *) fn_17_4A94;
        dat = lbl_17_data_E8;
        if (*(s32 *) (dat + 0x12C) >= 0) {
            *(s32 *) (t + 0xA8) = *(s32 *) (dat + 0x12C);
        } else {
            *(s32 *) (t + 0xA8) = 0;
            *(void **) (t + 0x2C) = NULL;
            *(u16 *) (6 + t) = *(u16 *) (6 + t) & 0xFFFE;
        }
        *(f32 *) (t + 0x80) = *(f32 *) (dat + 0x134);
        *(f32 *) (t + 0x84) = *(f32 *) (dat + 0x138);
        *(f32 *) (t + 0x88) = *(f32 *) (dat + 0x13C);
        *(s32 *) (t + 0x98) = 0;
        *(s32 *) (t + 0x94) = 0;
        *(s32 *) (t + 0x90) = 0;
        ((Flags *) (t + 0xB0))->b7 = 1;
        if (*(s32 *) (dat + 0x130) >= 0) {
            *(s16 *) (t + 0xDC) = fn_80067D2C(*(s32 *) (dat + 0x130), t, 0, t + 0x40, 0x1801);
            *(u16 *) (t + 0xC8) = *(u16 *) (t + 0xC8) | 0x2000;
            *(void **) (t + 0x28) = (void *) fn_17_B548;
        }
        *(u8 *) (t + 0xCC) = 7;
        *(u8 *) (t + 0xCC) = 0x1E;
        *(void **) (t + 0x100) = *(void **) (t + 0x10);
        *(s32 *) (t + 0x104) = *(s32 *) (*(u8 **) (t + 0x100) + 0xC8);
        *(s32 *) (t + 0x108) = 0;
        *(s32 *) (t + 0x10C) = 0;
        *(f32 *) (t + 0x110) = lbl_17_rodata_C0;
        *(s32 *) (t + 0x114) = 0;
        *(void **) (t + 0x118) = NULL;
        *(s32 *) (t + 0x11C) = *(void **) (t + 0x118) != NULL ? *(s32 *) *(void **) (t + 0x118) : -1;
        *(void **) (t + 0x120) = NULL;
        *(s32 *) (t + 0x124) = *(void **) (t + 0x120) != NULL ? *(s32 *) *(void **) (t + 0x120) : -1;
        for (i = 0; i < 2; i++) {
            e = (Ent *) (t + 0x128 + i * 0x28);
            for (j = 0; j < 5; j++) {
                e[j].p = NULL;
                e[j].v = e[j].p != NULL ? *(s32 *) e[j].p : -1;
            }
        }
        *(s32 *) (*(u8 **) (t + 0x100) + 0x208) = tmp;
        *(s32 *) (*(u8 **) (t + 0x100) + 0x200) = tmp;
    }
}
