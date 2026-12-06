#include "types.h"

extern u8 lbl_802D3BC0[];
extern u8 lbl_8025B320[];
extern u8 lbl_8025B360[];
extern u8 lbl_80215610[];
extern u32 lbl_8038627C;
extern u8 lbl_80386280;
extern u8 *lbl_80386274;
extern u32 lbl_80386278;
extern u32 lbl_80385640;
extern const f32 lbl_80389940;
extern const f32 lbl_80389948;
extern const f32 lbl_8038994C;
extern const f32 lbl_80389954;
extern const f32 lbl_80389988;
extern const f32 lbl_8038998C;
extern const f32 lbl_80389990;

extern void fn_800D6DF4(void *);
extern void fn_80181810(void *, s32);
extern void fn_80181D70(s32, void *);
extern void fn_801819CC(void *);
extern void fn_80188110(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void fn_80182604(s32, s32, s32, s32, s32);
extern void fn_80182218(s32, s32, s32, s32, s32);
extern void fn_801862C0(s32, s32, s32, s32, s32, s32, s32);
extern void fn_801849A4(s32, s32, s32, s32, s32, s32, s32);
extern void fn_80185370(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void fn_801855BC(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void fn_801861BC(s32, s32, s32, s32, s32);
extern void fn_80184F1C(s32, s32, s32, s32);
extern void fn_8018507C(s32, s32, s32);
extern u32 fn_80181854(void);
extern void DCFlushRange(void *, u32);
extern void *fn_800F5414(void *);
extern s32 fn_801F9500(void);
extern f32 fn_8015F068(s32);
extern f32 fn_8015EFD0(s32);

void fn_800F1234(u8 *self) {
    u8 *p;
    u32 i;
    s32 n;
    s32 ang;
    s32 accum;
    f32 f27;
    f32 f28;
    f32 f29;
    f32 f30;

    fn_800D6DF4(self);
    if (*(s8 *)&lbl_80386280 == 0) {
        lbl_8038627C = 1;
        lbl_80386280 = 1;
    }
    if (lbl_8038627C != 0) {
        lbl_80386274 = lbl_802D3BC0;
        fn_80181810(lbl_802D3BC0, 0x180);
        fn_80181D70(0, lbl_8025B320);
        fn_801819CC(lbl_8025B360);
        fn_80188110(0, 0x3c, 0x3c, 0x3c, 0x3c, 0x3c, 0x3c, 0x3c, 0x3c);
        fn_80182604(1, 1, 1, 0, 0);
        fn_80182218(0, 1, 4, 0, 0x7D);
        fn_801862C0(0, 0, 0, 4, 0, 0, 5);
        fn_801849A4(4, 0, 0, 1, 0, 0, 2);
        fn_80185370(0, 0xF, 9, 0xD, 0xA, 0, 2, 1, 1, 0);
        fn_801855BC(0, 7, 4, 5, 7, 0, 0, 0, 1, 0, 0, 0);
        fn_801861BC(7, 0, 0, 7, 0);
        fn_80184F1C(1, 4, 1, 0);
        fn_8018507C(1, 3, 0);
        lbl_80386278 = fn_80181854();
        DCFlushRange(lbl_802D3BC0, lbl_80386278);
        lbl_8038627C = 0;
    }
    *(u32 *)(self + 0x20) = (u32)fn_800F5414(lbl_80215610);
    *(f32 *)(self + 0x10) = lbl_80389940;
    *(f32 *)(self + 0x18) = (f32)fn_801F9500() / lbl_80389988;
    *(f32 *)(self + 0x1C) = lbl_8038998C;
    *(u32 *)(self + 0x14) = lbl_80385640;
    f27 = lbl_8038994C;
    f28 = lbl_80389990;
    f29 = lbl_80389948;
    f30 = lbl_80389954;
    p = self;
    accum = 0;
    for (i = 0; i < *(s32 *)(self + 0x14); i++) {
        ang = accum / (*(s32 *)(self + 0x14) - 1);
        accum += 0x8000;
        *(f32 *)(p + 0x24) = fn_8015F068(ang);
        *(f32 *)(p + 0x28) = fn_8015EFD0(ang);
        *(f32 *)(p + 0x2C) = f27;
        *(f32 *)(p + 0x30) = (f32)fn_801F9500() / f28;
        *(f32 *)(p + 0x34) = f27 / (f30 + f29 * ((f32)fn_801F9500() / f28));
        p += 0x14;
    }
}
