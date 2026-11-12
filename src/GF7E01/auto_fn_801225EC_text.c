#include "types.h"

extern void fn_8015D1C4(void);
extern void fn_8015D840(f32, f32, f32);
extern void fn_8015D2A4(s32);
extern void fn_8015D484(s32);
extern void fn_8015D660(s32);
extern void fn_8015D8DC(f32, f32, f32);
extern void fn_801621B0(u32, f32);
extern const f32 lbl_8038A7F0;

void fn_801225EC(u8 *arg0) {
    s32 i;
    s32 o4;
    u8 *pC;
    u8 *p6;
    f32 f;

    o4 = 0;
    pC = arg0;
    p6 = arg0;
    for (i = 0; i < 4; i++) {
        fn_8015D1C4();
        fn_8015D840(M2C_FIELD(pC, f32 *, 0x38),
                    M2C_FIELD(pC, f32 *, 0x3C),
                    M2C_FIELD(pC, f32 *, 0x40));
        if (M2C_FIELD(p6, s16 *, 0xEC) != 0) {
            fn_8015D2A4(M2C_FIELD(p6, s16 *, 0xEC));
        }
        if (M2C_FIELD(p6, s16 *, 0xEE) != 0) {
            fn_8015D484(M2C_FIELD(p6, s16 *, 0xEE));
        }
        if (M2C_FIELD(p6, s16 *, 0xF0) != 0) {
            fn_8015D660(M2C_FIELD(p6, s16 *, 0xF0));
        }
        f = M2C_FIELD(arg0, f32 *, 0x118);
        fn_8015D8DC(f, f, f);
        fn_801621B0(M2C_FIELD((u8 *) M2C_FIELD(arg0, u32 *, 0x114) + o4, u32 *, 0),
                    M2C_FIELD(arg0, f32 *, 0x110));
        p6 += 6;
        o4 += 4;
        pC += 0xC;
    }
    if (M2C_FIELD(arg0, s32 *, 0x11C) >= 0) {
        fn_8015D1C4();
        fn_8015D840(M2C_FIELD(arg0, f32 *, 0x68), M2C_FIELD(arg0, f32 *, 0x6C),
                    M2C_FIELD(arg0, f32 *, 0x70));
        if (M2C_FIELD(arg0, s16 *, 0x104) != 0) {
            fn_8015D2A4(M2C_FIELD(arg0, s16 *, 0x104));
        }
        if (M2C_FIELD(arg0, s16 *, 0x106) != 0) {
            fn_8015D484(M2C_FIELD(arg0, s16 *, 0x106));
        }
        if (M2C_FIELD(arg0, s16 *, 0x108) != 0) {
            fn_8015D660(M2C_FIELD(arg0, s16 *, 0x108));
        }
        f = lbl_8038A7F0;
        fn_8015D8DC(f, f, f);
        fn_801621B0(M2C_FIELD(arg0, u32 *, 0x11C), M2C_FIELD(arg0, f32 *, 0x110));
    }
}
