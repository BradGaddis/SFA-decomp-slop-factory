#include "types.h"

typedef struct S {
    u8 pad_000[0x34];
    s32 f_034;
    f32 f_038;
    f32 f_03C;
    u8 pad_040[0x8];
    f32 f_048;
    u8 pad_04C[0x4];
    f32 f_050;
    u8 * f_054;
} S;
extern void fn_8003CE84(s32, s32);
extern void fn_8003CFD0(s32, s32);
extern f32 fn_8015EFD0(s32);
extern const f32 lbl_80389204;
extern const f32 lbl_80389208;
extern f32 lbl_80385B08;
extern s32 lbl_80385AE0;
extern u8 lbl_802B2900[];

extern "C" void fn_800C92A4(S *a) {
    s32 state;
    f32 t1;
    f32 t2;

    a->f_038 = lbl_80389204 * fn_8015EFD0(((u32)lbl_80385AE0 << 0x10) / 30) + lbl_80389204;
    state = a->f_034;
    switch (state) {
    case 0:
        a->f_034 = 1;
        break;
    case 1:
        t1 = a->f_03C + lbl_80385B08;
        a->f_03C = t1;
        if (t1 > lbl_80389208) {
            a->f_03C = lbl_80389208;
        }
        t2 = (lbl_80385B08 * a->f_050) + a->f_048;
        a->f_048 = t2;
        if (t2 > lbl_80389208) {
            a->f_048 = lbl_80389208;
        }
        a->f_054 += 0xC8;
        break;
    case 2:
        fn_8003CE84((s32) lbl_802B2900, (s32) a);
        fn_8003CFD0((s32) lbl_802B2900, (s32) a);
        break;
    }
}
