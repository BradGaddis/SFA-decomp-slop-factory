#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;

extern const f32 lbl_8038ACD8;
extern void fn_80184810(s32, GXColor *);

void fn_8016A5EC(u8 *arg0) {
    u8 *p;

    p = M2C_FIELD(arg0, u8 **, 0x8C);
    switch (M2C_FIELD(arg0, s32 *, 0x60)) {
    case 2: {
        GXColor c;
        GXColor t;
        t.r = 0;
        t.g = 0;
        t.b = 0;
        t.a = M2C_FIELD(arg0, u8 *, 0x64);
        c = t;
        fn_80184810(5, &c);
        break;
    }
    case 1: {
        GXColor c;
        GXColor t;
        t.r = (u8) (s32) (lbl_8038ACD8 * M2C_FIELD(p, f32 *, 0x40));
        t.g = (u8) (s32) (lbl_8038ACD8 * M2C_FIELD(p, f32 *, 0x44));
        t.b = (u8) (s32) (lbl_8038ACD8 * M2C_FIELD(p, f32 *, 0x48));
        t.a = M2C_FIELD(arg0, u8 *, 0x64);
        c = t;
        fn_80184810(5, &c);
    }
        /* fallthrough */
    case 0: {
        GXColor c;
        GXColor t;
        t.r = (u8) (s32) (lbl_8038ACD8 * M2C_FIELD(p, f32 *, 0x28));
        t.g = (u8) (s32) (lbl_8038ACD8 * M2C_FIELD(p, f32 *, 0x2C));
        t.b = (u8) (s32) (lbl_8038ACD8 * M2C_FIELD(p, f32 *, 0x30));
        t.a = M2C_FIELD(arg0, u8 *, 0x64);
        c = t;
        fn_80184810(4, &c);
        break;
    }
    }
}
