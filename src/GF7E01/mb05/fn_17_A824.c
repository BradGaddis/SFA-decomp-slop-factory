#include "types.h"

extern s32 fn_8001EEC0(u8 *);
extern void fn_800EB088(u8 *, u8, s32, s32);
extern void fn_80020FD4(u8 *, s32, u8 *, u8 *);

s32 fn_17_A824(u8 *a0, u8 *b0, u8 *c0) {
    s32 n;
    u8 *a = a0;
    u8 *c = c0;
    u8 *b = b0;
    s16 d;

    n = fn_8001EEC0(b);
    fn_800EB088(c + 8, *(u8 *) (b + 0x2A), 5, 0);
    *(u16 *) (a + 0xE2) = *(u16 *) (a + 0xE2) + n;
    *(s16 *) (a + 0xDE) = *(s16 *) (a + 0xDE) - n;
    *(u32 *) (*(u32 *) (a + 0x100) + 0x214) += n;
    if (*(s16 *) (a + 0xDE) > 0) {
        *(u8 *) (a + 0x118) = 1;
    } else {
        fn_80020FD4(a, 6, b, c);
        d = *(s16 *) (a + 0xDE);
        if (d < 0) {
            if (*(s32 *) (a + 0x34) < 2) {
                *(u32 *) (*(u32 *) (a + 0x100) + 0x214) += d;
            }
            *(s16 *) (a + 0xDE) = 0;
            return 1;
        }
    }
    return 0;
}
