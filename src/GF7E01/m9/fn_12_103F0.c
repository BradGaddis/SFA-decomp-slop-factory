#include "types.h"

extern const f32 lbl_12_rodata_74C[];
extern f32 fn_80070990(s32, void *, f32);
extern void fn_8015EAE8(void *, void *);
extern void fn_8015CD34(void);
extern void fn_8015D840(f32, f32, f32);
extern void fn_801621B0(s32, f32);
extern void fn_8015CD98(void);

void fn_12_103F0(u8 *arg0) {
    f32 v[4] __attribute__((aligned(16)));
    f32 dist;
    u8 *b;
    u8 *c;
    s32 j;
    s32 i;
    s32 k;

    dist = fn_80070990(*(s32 *) (arg0 + 0xA8), arg0 + 0x40, lbl_12_rodata_74C[0]);
    if (*(f32 *) (arg0 + 0x184) < dist) {
        dist = *(f32 *) (arg0 + 0x184);
    }
    c = arg0;
    for (i = 0; i < 2; i++) {
        b = c;
        for (j = 0; j < 4; j++) {
            v[0] = *(f32 *) (b + 0x214);
            v[1] = *(f32 *) (b + 0x218);
            v[2] = *(f32 *) (b + 0x21C);
            fn_8015EAE8(v, v);
            v[0] += *(f32 *) (arg0 + 0x70);
            v[1] += *(f32 *) (arg0 + 0x74);
            v[2] += *(f32 *) (arg0 + 0x78);
            *(f32 *) (b + 0x244) = v[0];
            *(f32 *) (b + 0x248) = v[1];
            *(f32 *) (b + 0x24C) = v[2];
            b += 0xC;
        }
        c += 0x60;
    }
    c = arg0;
    for (k = 0; k < 2; k++) {
        fn_8015CD34();
        v[0] = *(f32 *) (c + 0x238);
        v[1] = *(f32 *) (c + 0x23C);
        v[2] = *(f32 *) (c + 0x240);
        fn_8015D840(v[0], v[1], v[2]);
        {
            s32 id = 0x684;
            if (k & 1) id = 0x685;
            fn_801621B0(id, dist);
        }
        fn_8015CD98();
        c += 0x60;
    }
}
