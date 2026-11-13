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

void fn_17_4684(u8 *arg0) {
    s16 tmp;
    s32 i;
    u8 *dat;
    Ent *e;
    s32 j;

    arg0 = (u8 *) fn_8003D1D4(lbl_802B2900, arg0, -1, 0x190);
    if (arg0 != NULL) {
        fn_8002010C(arg0, 4, 0x99, 0x190);
        tmp = *(s16 *) (arg0 + 0xDE);
        fn_8001F4C0(arg0, (u16) * (s16 *) (lbl_17_bss_268 + 0x20));
        *(s16 *) (arg0 + 0xE4) = *(s16 *) (lbl_17_bss_268 + 0x22);
        *(void **) (arg0 + 0xC4) = (void *) fn_17_494C;
        *(void **) (arg0 + 0x20) = (void *) fn_17_4BB8;
        *(void **) (arg0 + 0x24) = (void *) fn_17_4B78;
        *(void **) (arg0 + 0x2C) = (void *) fn_17_4B2C;
        *(void **) (arg0 + 0x28) = (void *) fn_17_4A94;
        dat = lbl_17_data_E8;
        if (*(s32 *) (dat + 0x12C) >= 0) {
            *(s32 *) (arg0 + 0xA8) = *(s32 *) (dat + 0x12C);
        } else {
            *(s32 *) (arg0 + 0xA8) = 0;
            *(void **) (arg0 + 0x2C) = NULL;
            *(u16 *) (6 + arg0) = *(u16 *) (6 + arg0) & 0xFFFE;
        }
        *(f32 *) (arg0 + 0x80) = *(f32 *) (dat + 0x134);
        *(f32 *) (arg0 + 0x84) = *(f32 *) (dat + 0x138);
        *(f32 *) (arg0 + 0x88) = *(f32 *) (dat + 0x13C);
        *(s32 *) (arg0 + 0x98) = 0;
        *(s32 *) (arg0 + 0x94) = 0;
        *(s32 *) (arg0 + 0x90) = 0;
        ((Flags *) (arg0 + 0xB0))->b7 = 1;
        if (*(s32 *) (dat + 0x130) >= 0) {
            *(s16 *) (arg0 + 0xDC) = fn_80067D2C(*(s32 *) (dat + 0x130), arg0, 0, arg0 + 0x40, 0x1801);
            *(u16 *) (arg0 + 0xC8) = *(u16 *) (arg0 + 0xC8) | 0x2000;
            *(void **) (arg0 + 0x28) = (void *) fn_17_B548;
        }
        *(u8 *) (arg0 + 0xCC) = 7;
        *(u8 *) (arg0 + 0xCC) = 0x1E;
        *(void **) (arg0 + 0x100) = *(void **) (arg0 + 0x10);
        *(s32 *) (arg0 + 0x104) = *(s32 *) (*(u8 **) (arg0 + 0x100) + 0xC8);
        *(s32 *) (arg0 + 0x108) = 0;
        *(s32 *) (arg0 + 0x10C) = 0;
        *(f32 *) (arg0 + 0x110) = lbl_17_rodata_C0;
        *(s32 *) (arg0 + 0x114) = 0;
        *(void **) (arg0 + 0x118) = NULL;
        *(s32 *) (arg0 + 0x11C) = *(void **) (arg0 + 0x118) != NULL ? *(s32 *) *(void **) (arg0 + 0x118) : -1;
        *(void **) (arg0 + 0x120) = NULL;
        *(s32 *) (arg0 + 0x124) = *(void **) (arg0 + 0x120) != NULL ? *(s32 *) *(void **) (arg0 + 0x120) : -1;
        for (i = 0; i < 2; i++) {
            e = (Ent *) (arg0 + 0x128 + i * 0x28);
            for (j = 0; j < 5; j++) {
                e[j].p = NULL;
                e[j].v = e[j].p != NULL ? *(s32 *) e[j].p : -1;
            }
        }
        *(s32 *) (*(u8 **) (arg0 + 0x100) + 0x208) = tmp;
        *(s32 *) (*(u8 **) (arg0 + 0x100) + 0x200) = tmp;
    }
}
