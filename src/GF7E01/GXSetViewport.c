#include "types.h"

extern u32 *__GXData;

void fn_8015BF18(void);

void GXSetViewport(f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5) {
    u8 *gx = (u8 *)__GXData;

    *(f32 *)(gx + 0x4f4) = f0;
    *(f32 *)(gx + 0x4f8) = f1;
    *(f32 *)(gx + 0x4fc) = f2;
    *(f32 *)(gx + 0x500) = f3;
    *(f32 *)(gx + 0x504) = f4;
    *(f32 *)(gx + 0x508) = f5;
    fn_8015BF18();
    *(u16 *)((u8 *)__GXData + 0x2) = 1;
}
