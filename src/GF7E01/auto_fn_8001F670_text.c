#include "types.h"

extern void *memset(void *, s32, u32);
extern const f32 lbl_80386EF8;
extern const f32 lbl_80386EFC;
extern u32 fn_8001DB04(s32);
extern s32 fn_80025960(void *, void *);

typedef struct {
    u32 f0;
    f32 f4;
    f32 f8;
    f32 fc;
    f32 f10;
    u8 pad[0x0C];
    s8 f20;
    u8 pad2[3];
    s32 f24;
    s16 f28;
    s8 f2a;
    u8 pad3[1];
} S1;

typedef struct {
    u32 f0;
    f32 f4;
    f32 f8;
    f32 fc;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1c;
    s8 f20;
    u8 pad[3];
} S2;

u32 fn_8001F670(u32 arg0, u32 arg1) {
    S2 s2;
    S1 s1;
    u32 t;

    t = fn_8001DB04(0);
    if (t != 0) {
        memset(&s1, 0, 0x2C);
        s1.f0 = arg0;
        s1.f24 = 0x70;
        s1.f20 = 1;
        s1.f4 = *(f32 *) (arg0 + 0x70);
        s1.f8 = *(f32 *) (arg0 + 0x74);
        s1.fc = *(f32 *) (arg0 + 0x78);
        s1.f10 = *(const f32 *) &lbl_80386EF8;
        s1.f28 = (s16) arg1;
        s1.f2a = 5;
        memset(&s2, 0, 0x24);
        s2.f0 = t;
        s2.f4 = *(const f32 *) &lbl_80386EF8;
        s2.f8 = *(f32 *) (arg0 + 0x70);
        s2.fc = *(f32 *) (arg0 + 0x74);
        s2.f10 = *(f32 *) (arg0 + 0x78);
        s2.f14 = *(const f32 *) &lbl_80386EFC;
        s2.f18 = *(const f32 *) &lbl_80386EF8;
        s2.f1c = *(const f32 *) &lbl_80386EFC;
        s2.f20 = 0x1E;
        fn_80025960(&s1, &s2);
        return 1;
    }
    return 0;
}
