#include "types.h"

extern void fn_8015D214(void *);
extern void fn_8015D840(f32, f32, f32);
extern void fn_8015D25C(void *);
extern void fn_8003D75C(void *);

void fn_18_5B88(u8 *self) {
    fn_8015D214(self + 0xD0);
    fn_8015D840(*(f32 *)(self + 0x150), *(f32 *)(self + 0x154),
                *(f32 *)(self + 0x158));
    fn_8015D25C(self + 0x110);
    *(f32 *)(self + 0x80) = *(f32 *)(self + 0x140) + *(f32 *)(self + 0x168);
    *(f32 *)(self + 0x84) = *(f32 *)(self + 0x144) + *(f32 *)(self + 0x16C);
    *(f32 *)(self + 0x88) = *(f32 *)(self + 0x148) + *(f32 *)(self + 0x170);
    fn_8003D75C(self);
}
