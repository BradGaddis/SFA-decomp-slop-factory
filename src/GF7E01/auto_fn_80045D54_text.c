#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u32 *p;
    s32 n;
} Str;

typedef struct {
    Vec3 a;
    Vec3 b;
} PosPair;

extern PosPair lbl_8020A500;
extern u8 lbl_803851E8[];
extern const f32 lbl_803876A8;
extern const f32 lbl_803876AC;
extern const f32 lbl_803876D0;
extern const f32 lbl_803876DC;
extern const f32 lbl_803876E0;

extern void fn_800D335C(void *out, Str *in, u8 *self, s32 a, Vec3 *pos, s32 b,
                        s32 c, s32 d, f32 f);
extern void fn_800D2EF8(Str *s, u8 *dst);
extern void fn_800D32DC(Str *s, s32 a, f32 f1, f32 f2);
extern void fn_800D245C(Str *s, f32 f);
extern void fn_80091A44(s32 a, s32 b, s32 c, s32 d, s32 e, f32 f1, f32 f2);
extern void fn_80020DB4(u8 *dst, u8 *self, f32 f);

void fn_80045D54(u8 *self) {
    PosPair pos;
    Str s;
    u8 tmpA[8];
    Str a1;
    Str a2;
    Str a3;
    u8 tmpB[8];
    Str b1;
    Str b2;
    Str b3;
    u8 tmpC[8];
    Str c1;
    Str c2;
    u8 idx;
    u8 ch;
    s32 ch1;
    s32 ch2;
    u8 n;

    s.p = 0;
    s.n = s.p != 0 ? *(s32 *) s.p : -1;
    pos = lbl_8020A500;
    if (*(u8 *) (self + 0x10d) & 1) {
        *(u8 *) (self + 0x10d) |= 8;
        n = *(u8 *) (self + 0x155);
        idx = *(u8 *) (self + 0xac);
        ch = lbl_803851E8[idx];
        if (n == 0) {
            ch1 = 0x2e;
            ch2 = 0x2f;
        } else {
            ch1 = 0x5f;
            ch2 = 0x60;
        }
        fn_800D335C(tmpA, &s, self, ch1, &pos.a, 0, ch, 1, lbl_803876AC);
        a1 = s;
        fn_800D2EF8(&a1, self + 0x40);
        a2 = s;
        fn_800D32DC(&a2, 0, lbl_803876DC, lbl_803876E0);
        a3 = s;
        fn_800D245C(&a3, lbl_803876D0);

        fn_800D335C(tmpB, &s, self, ch1, &pos.b, 0, ch, 1, lbl_803876AC);
        b1 = s;
        fn_800D2EF8(&b1, self + 0x40);
        b2 = s;
        fn_800D32DC(&b2, 0, lbl_803876DC, lbl_803876E0);
        b3 = s;
        fn_800D245C(&b3, lbl_803876D0);

        fn_800D335C(tmpC, &s, self, ch2, 0, 0, ch, 1, lbl_803876AC);
        c1 = s;
        fn_800D2EF8(&c1, self + 0x40);
        c2 = s;
        fn_800D32DC(&c2, 0, lbl_803876DC, lbl_803876E0);

        n = *(u8 *) (self + 0xe6);
        if (n < 4) {
            fn_80091A44(n, 0x10d, 0, 0, 0, lbl_803876AC, lbl_803876A8);
        }
        fn_80020DB4(self + 0x104, self, lbl_803876D0);
    }
}
