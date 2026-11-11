#include "types.h"

extern void fn_80014E84(void *, void *, s32, void *);
extern void fn_800148BC(void *, void *, void *);
extern void fn_8015D214(void *);
extern void fn_801621B0(s32, f32);
extern void fn_11_3E3D4(f32);
extern void fn_11_3E3BC(void);
extern void fn_11_3E04C(void *, s32, void *, s32, s32, s32);

void fn_11_36FCC(u8 *self) {
    s16 sv[3];
    f32 xyz[3];
    u8 buf2[0x40] __attribute__((aligned(16)));
    u8 buf[0x40] __attribute__((aligned(16)));
    s32 i;
    u8 *e;

    e = self + 0x144;
    if (*(s16 *) (self + 0x126) != 0) {
        sv[0] = *(s32 *) (self + 0x90);
        sv[1] = *(s32 *) (self + 0x94);
        sv[2] = *(s32 *) (self + 0x98);
        fn_80014E84(buf, sv, *(u8 *) (self + 0xac), self + 0x80);
        for (i = 0; i < *(s16 *) (self + 0x126); i++, e += 0x18) {
            sv[0] = *(s16 *) (e + 0x10);
            sv[1] = *(s16 *) (e + 0x12);
            sv[2] = *(s16 *) (e + 0x14);
            xyz[0] = *(f32 *) (e + 0x4);
            xyz[1] = *(f32 *) (e + 0x8);
            xyz[2] = *(f32 *) (e + 0xc);
            fn_80014E84(buf2, sv, *(u8 *) (self + 0xac), xyz);
            fn_800148BC(buf2, buf2, buf);
            fn_8015D214(buf2);
            fn_801621B0(*(s32 *) (e + 0x0), *(f32 *) (self + 0x108));
        }
    }
    if (*(u16 *) (self + 0x124) != 0 && *(u32 *) (self + 0x140) != 0) {
        fn_11_3E3D4(*(f32 *) (self + 0x108));
        fn_11_3E3BC();
        fn_11_3E04C(self, *(s16 *) (self + 0x104), (void *) (*(u32 *) (self + 0x140) + 0x64), 0, 0, 0);
    }
}
