#include "types.h"

extern "C" {

extern f32 lbl_802BD0B0[];
extern void fn_80014E84(void*, void*, int, void*);

void fn_80088810(u8* a) {
    *(f32*)(a + 0x80) = *(f32*)(a + 0xC4);
    *(f32*)(a + 0x84) = *(f32*)(a + 0xC8);
    *(f32*)(a + 0x88) = *(f32*)(a + 0xCC) + lbl_802BD0B0[0];
    f32 f[3];
    f[0] = *(f32*)(a + 0x80);
    f[1] = *(f32*)(a + 0x84);
    f[2] = *(f32*)(a + 0x88);
    s16 s[3];
    s[0] = *(u32*)(a + 0x90);
    s[1] = *(u32*)(a + 0x94);
    s[2] = *(u32*)(a + 0x98);
    fn_80014E84(a + 0x40, s, 4, f);
}

}
