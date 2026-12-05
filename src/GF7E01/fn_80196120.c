#include "types.h"

typedef struct Ctx Ctx;
struct Ctx {
    u8  pad00[4];
    s32 f04;
    void *f08;
    s32 f0C;
    u8  pad10[4];
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
};

typedef struct Rec Rec;
struct Rec {
    s32 f00;
    s32 f04;
    u8  pad08[0x20];
};

typedef void (*LogFn)(void *, const char *, Ctx *);

extern u8 lbl_802166F8[];
extern Rec lbl_803360E8[];
extern void *lbl_80386B6C;
extern LogFn lbl_80386B68;

extern void fn_801AB624(void);
extern void fn_801AB594();
extern s32 fn_80194BD4(s32, s32, s32);
extern s32 fn_80194EF4(s32, void *, s32, s32, s32);

s32 fn_80196120(Ctx *s, s32 n, void *buf) {
    const char *msg = (const char *)lbl_802166F8;
    s32 i;
    s32 found;
    s32 a;
    s32 b;

    if (s == 0) {
        if (lbl_80386B68 != 0) {
            lbl_80386B68(lbl_80386B6C, msg + 0x110, 0);
        }
        return 0;
    }
    if (n < 0) {
        if (lbl_80386B68 != 0) {
            lbl_80386B68(lbl_80386B6C, msg + 0x128, s);
        }
        return 0;
    }
    if (buf == 0) {
        if (lbl_80386B68 != 0) {
            lbl_80386B68(lbl_80386B6C, msg + 0x144, s);
        }
        return 0;
    }
    if (n == 0) {
        s->f04 = 1;
        return 0;
    }
    fn_801AB624();
    found = 0;
    for (i = 0; i < 40; i++) {
        if (lbl_803360E8[i].f00 == 1 && lbl_803360E8[i].f04 == 2) {
            found = 1;
            break;
        }
    }
    if (found == 1) {
        fn_801AB594();
        return 0;
    }
    s->f04 = 2;
    s->f1C = 0;
    s->f08 = buf;
    s->f20 = (n < s->f14 - s->f18) ? n : s->f14 - s->f18;
    a = s->f18 * s->f0C;
    b = s->f20 * s->f0C;
    fn_801AB594(s->f18, s->f0C);
    if (fn_80194BD4(s->f24, a, 0) < 0) {
        if (lbl_80386B68 != 0) {
            lbl_80386B68(lbl_80386B6C, msg + 0x164, s);
        }
        return 0;
    }
    a = fn_80194EF4(s->f24, buf, b, 0, 0);
    fn_801AB624();
    if (a < 0) {
        s->f04 = 3;
        if (lbl_80386B68 != 0) {
            lbl_80386B68(lbl_80386B6C, msg + 0x184, s);
        }
        return 0;
    }
    s->f1C = s->f20 * s->f0C;
    s->f18 = s->f18 + s->f20;
    fn_801AB594();
    return s->f20;
}
