#include "types.h"

typedef struct {
    s32 a;
    f32 b;
    s32 c;
    s32 d;
    f32 e;
    s32 f;
} Arg;

__declspec(section ".data") extern Arg lbl_802155B0;
__declspec(section ".data") extern u8 lbl_802155E0;
__declspec(section ".data") extern u8 lbl_8025B1D8;
__declspec(section ".data") extern u8 lbl_8025B218;
__declspec(section ".data") extern u8 lbl_802D3AE0;
extern u32 lbl_80385618;
extern const f32 lbl_8038561C;
extern const f32 lbl_80385620;
extern const f32 lbl_80385624;
extern s32 lbl_80385628;
extern const f32 lbl_8038562C;
extern f32 lbl_80386258;
extern void *lbl_8038625C;
extern u32 lbl_80386260;
extern u32 lbl_80386264;
extern u8 lbl_80386268;
extern const f64 lbl_80389908;
extern const f32 lbl_803898F0;
extern const f32 lbl_80389910;
extern const f32 lbl_80389914;
extern const f32 lbl_80389920;
extern const f32 lbl_80389924;
extern const f32 lbl_80389928;
extern const f32 lbl_8038992C;

extern void fn_800D6DF4(void);
extern void fn_80181810(void *, u32);
extern void fn_80181D70(u32, void *);
extern void fn_801819CC(void *);
extern void fn_80188110(u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_80182604(u32, u32, u32, u32, u32);
extern void fn_80182218(u32, u32, u32, u32, u32);
extern void fn_801862C0(u32, u32, u32, u32, u32, u32, u32);
extern void fn_801849A4(u32, u32, u32, u32, u32, u32, u32);
extern void fn_80185370(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_801855BC(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_801861BC(u32, u32, u32, u32, u32);
extern void fn_80184F1C(u32, u32, u32, u32);
extern void fn_8018507C(u32, u32, u32);
extern u32 fn_80181854(void);
extern void fn_800EF1A0(u32, u32, void *, u32, u32, f32);
extern s32 fn_801F9500(void);
extern u32 fn_800F5414(void *);

u32 fn_800EFBF8(u32 arg0) {
    Arg sp18;
    u32 p;
    s32 i;
    s32 temp;
    f32 f28;
    f32 f30;
    f32 f31;

    p = arg0;
    fn_800D6DF4();
    if ((s8) lbl_80386268 == 0) {
        lbl_80386264 = 1;
        lbl_80386268 = 1;
    }
    if (lbl_80386264 != 0) {
        lbl_8038625C = &lbl_802D3AE0;
        fn_80181810(&lbl_802D3AE0, 0xE0);
        fn_80181D70(0, &lbl_8025B1D8);
        fn_801819CC(&lbl_8025B218);
        fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C);
        fn_80182604(1, 1, 1, 0, 0);
        fn_80182218(0, 1, 4, 0, 0x7D);
        fn_801862C0(0, 0, 0, 4, 0, 0, 5);
        fn_801849A4(4, 0, 0, 1, 0, 0, 2);
        fn_80185370(0, 0xF, 9, 0xD, 0xA, 0, 2, 1, 1, 0);
        fn_801855BC(0, 7, 5, 4, 7, 0, 0, 0, 1, 0, 0, 0);
        fn_801861BC(7, 0, 0, 7, 0);
        fn_80184F1C(1, 4, 1, 0);
        fn_8018507C(1, 3, 0);
        temp = fn_80181854();
        lbl_80386260 = temp;
        DCFlushRange(&lbl_802D3AE0, temp);
        lbl_80386264 = 0;
    }
    sp18 = lbl_802155B0;
    sp18.b = lbl_8038561C;
    sp18.e = lbl_80385620;
    *(f32 *) (p + 0x14) = lbl_8038992C;
    *(s8 *) (p + 0x21) = 3;
    *(f32 *) (p + 0x18) = lbl_80389914;
    *(f32 *) (p + 0x10) = lbl_803898F0;
    *(u8 *) (p + 0x20) = 0xFF;
    *(f32 *) (p + 0x24) = lbl_80389910;
    *(f32 *) (p + 0x2C) = lbl_803898F0;
    if (&lbl_802155E0 != NULL) {
        *(u32 *) (p + 0x30) = fn_800F5414(&lbl_802155E0);
    }
    fn_800EF1A0(p, 2, &sp18, lbl_80385618, 0, lbl_80385624);
    i = 0;
    f28 = lbl_80389924 * lbl_80386258;
    *(s32 *) (p + 0x1DC) = lbl_80385628;
    f30 = lbl_80389920;
    *(f32 *) (p + 0x1E0) = lbl_8038562C;
    f31 = lbl_80389928;
    do {
        *(f32 *) (p + 0x180) = (f32) fn_801F9500() / f30;
        temp = fn_801F9500();
        i += 1;
        *(f32 *) (p + 0x184) = f28 + ((f31 * (f32) temp) / f30);
        p += 0xC;
    } while (i < 8);
    return temp;
}
