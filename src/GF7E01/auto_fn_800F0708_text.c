#include "types.h"

void fn_800D6DF4();
void fn_80181810(void *, int);
void fn_80181D70(int, void *);
void fn_801819CC(void *);
void fn_80188110(int, int, int, int, int, int, int, int, int);
void fn_80182604(int, int, int, int, int);
void fn_80182218(int, int, int, int, int);
void fn_801862C0(int, int, int, int, int, int, int);
void fn_801849A4(int, int, int, int, int, int, int);
void fn_80185370(int, int, int, int, int, int, int, int, int, int);
void fn_801855BC(int, int, int, int, int, int, int, int, int, int, int, int);
void fn_801861BC(int, int, int, int, int);
void fn_80184F1C(int, int, int, int);
void fn_8018507C(int, int, int);
s32 fn_80181854();
void DCFlushRange(void *, u32);
u32 fn_800F5414(void *);
s32 fn_801F9500();
f32 fn_8015F068(int);
f32 fn_8015EFD0(int);
void fn_800D335C(void *, void *, f32, int, int, int, int, int, int);
void fn_800D2E78(void *, void *);
void fn_800D245C(void *, f32);
u32 fn_800D2044(void *, int);

__declspec(section ".data") extern M2C_UNK lbl_80215610;
__declspec(section ".data") extern M2C_UNK lbl_80215624;
__declspec(section ".data") extern M2C_UNK lbl_8025B320;
__declspec(section ".data") extern M2C_UNK lbl_8025B360;
__declspec(section ".data") extern M2C_UNK lbl_802D3BC0;
extern volatile s32 lbl_80385640;
extern M2C_UNK *lbl_80386274;
extern s32 lbl_80386278;
extern volatile u32 lbl_8038627C;
extern s8 lbl_80386280;
extern const f32 lbl_80389940;
extern const f32 lbl_80389948;
extern const f32 lbl_8038994C;
extern const f32 lbl_80389954;
extern const f32 lbl_80389978;
extern const f32 lbl_80389988;
extern const f32 lbl_8038998C;
extern const f32 lbl_80389990;
extern const f32 lbl_80389994;

typedef struct { s32 x, y; } Pair;

u32 fn_800F0708(u8 *arg0, s32 arg1) {
    Pair sp48;
    Pair sp40;
    Pair sp38;
    Pair sp30;
    Pair sp28;
    Pair sp20;
    Pair sp18;
    f32 f27, f28, f29, f30;
    s32 t;
    s32 i, k, r28, n;
    u8 *p;

    fn_800D6DF4();
    if (!lbl_80386280) {
        lbl_8038627C = 1;
        lbl_80386280 = 1;
    }
    if (lbl_8038627C != 0) {
        lbl_80386274 = &lbl_802D3BC0;
        fn_80181810(&lbl_802D3BC0, 0x180);
        fn_80181D70(0, &lbl_8025B320);
        fn_801819CC(&lbl_8025B360);
        fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C);
        fn_80182604(1, 1, 1, 0, 0);
        fn_80182218(0, 1, 4, 0, 0x7D);
        fn_801862C0(0, 0, 0, 4, 0, 0, 5);
        fn_801849A4(4, 0, 0, 1, 0, 0, 2);
        fn_80185370(0, 0xF, 9, 0xD, 0xA, 0, 2, 1, 1, 0);
        fn_801855BC(0, 7, 4, 5, 7, 0, 0, 0, 1, 0, 0, 0);
        fn_801861BC(7, 0, 0, 7, 0);
        fn_80184F1C(1, 4, 1, 0);
        fn_8018507C(1, 3, 0);
        t = fn_80181854();
        lbl_80386278 = t;
        DCFlushRange(&lbl_802D3BC0, t);
        lbl_8038627C = 0;
    }
    M2C_FIELD(arg0, u32 *, 0x20) = fn_800F5414(&lbl_80215610);
    M2C_FIELD(arg0, f32 *, 0x10) = lbl_80389940;
    t = fn_801F9500();
    f27 = lbl_8038994C;
    f28 = lbl_80389990;
    f29 = lbl_80389948;
    f30 = lbl_80389954;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) t / lbl_80389988;
    M2C_FIELD(arg0, f32 *, 0x1C) = lbl_8038998C;
    M2C_FIELD(arg0, s32 *, 0x14) = lbl_80385640;
    i = 0;
    k = 0;
    p = arg0;
    while (i < (n = M2C_FIELD(arg0, s32 *, 0x14))) {
        r28 = k / (n - 1);
        M2C_FIELD(p, f32 *, 0x24) = fn_8015F068(r28);
        M2C_FIELD(p, f32 *, 0x28) = fn_8015EFD0(r28);
        M2C_FIELD(p, f32 *, 0x2C) = f27;
        M2C_FIELD(p, f32 *, 0x30) = (f32) fn_801F9500() / f28;
        t = fn_801F9500();
        k += 0x8000;
        i++;
        M2C_FIELD(p, f32 *, 0x34) = f27 / (f30 + ((f29 * (f32) t) / f28));
        p += 0x14;
    }
    M2C_FIELD(arg0, u32 *, 0x20) = fn_800F5414(&lbl_80215624);
    fn_800D335C(&sp48.x, arg0 + 0x1B4, lbl_80389978, arg1, 0x191, 0, 0, 0, 1);
    fn_800D335C(&sp40.x, arg0 + 0x1BC, lbl_80389978, arg1, 0x192, 0, 0, 0, 1);
    sp38.x = M2C_FIELD(arg0, s32 *, 0x1B4);
    sp38.y = M2C_FIELD(arg0, s32 *, 0x1B8);
    fn_800D2E78(&sp38, arg0 + 0x1C4);
    sp30.x = M2C_FIELD(arg0, s32 *, 0x1BC);
    sp30.y = M2C_FIELD(arg0, s32 *, 0x1C0);
    fn_800D2E78(&sp30, arg0 + 0x1C4);
    sp28.x = M2C_FIELD(arg0, s32 *, 0x1BC);
    sp28.y = M2C_FIELD(arg0, s32 *, 0x1C0);
    fn_800D245C(&sp28, lbl_80389994);
    sp20.x = M2C_FIELD(arg0, s32 *, 0x1B4);
    sp20.y = M2C_FIELD(arg0, s32 *, 0x1B8);
    fn_800D2044(&sp20, 1);
    sp18.x = M2C_FIELD(arg0, s32 *, 0x1BC);
    sp18.y = M2C_FIELD(arg0, s32 *, 0x1C0);
    return fn_800D2044(&sp18, 1);
}
