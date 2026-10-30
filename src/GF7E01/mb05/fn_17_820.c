#include "types.h"

extern void fn_8003D75C(void *);
extern u8 lbl_802A2B60[];

void fn_17_820(u8 *p) {
    if ((*(u16 *)(lbl_802A2B60 + 0x148) & 1) == 0) {
        *(f32 *)(p + 0x80) = *(f32 *)(p + 0x100) + *(f32 *)(p + 0x124);
        *(f32 *)(p + 0x84) = *(f32 *)(p + 0x104) + *(f32 *)(p + 0x128);
        *(f32 *)(p + 0x88) = *(f32 *)(p + 0x108);
        fn_8003D75C(p);
    }
}
