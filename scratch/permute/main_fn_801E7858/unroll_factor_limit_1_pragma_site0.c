#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    u8 pad[0x38];
    f32 __attribute__((aligned(16))) unk38;
    f32 unk3C;
    u8 pad2[0x44 - 0x40];
    f32 unk44;
    f32 unk48;
    u8 pad3[0x68 - 0x4C];
    f64 unk68;
    u8 pad4[0x84 - 0x70];
    f32 unk84;
} S;

extern S lbl_8021BF78;
extern s32 lbl_80298308;
extern u8 lbl_80380860[];

void fn_801E7858(void) {
    s32 i;
    u32 n;
    f32 *p4;
    f32 *p404;
    f32 *p804;
    f32 *pC04;
    f32 *p1020;

    *(s32 *)(lbl_80380860 + 0x1420) = lbl_80298308;
    p1020 = (f32 *)(lbl_80380860 + 0x1020);
    pC04 = (f32 *)(lbl_80380860 + 0xC04);
    p804 = (f32 *)(lbl_80380860 + 0x804);
    p4 = (f32 *)(lbl_80380860 + 0x4);
    p404 = (f32 *)(lbl_80380860 + 0x404);
    i = 0;
    n = 0x100;
    while (n--) {
        *pC04 = lbl_8021BF78.unk3C * (f32)(i - 0x80);
        pC04++;
        *p804 = lbl_8021BF78.unk38 * (f32)(i - 0x80);
        p804++;
        *p1020 = lbl_8021BF78.unk84 * (f32)(i - 0x10);
        p1020++;
        *p4 = lbl_8021BF78.unk48 * (f32)(i - 0x80);
        p4++;
        *p404 = lbl_8021BF78.unk44 * (f32)(i - 0x80);
        p404++;
        i++;
    }
}
