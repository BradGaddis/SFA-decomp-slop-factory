#include "types.h"

extern f32 lbl_80388B34;
extern f64 lbl_80388B40;
extern f32 lbl_80388B48;
extern f64 lbl_80388B50;
extern f32 lbl_80388B58;
extern u32 lbl_80386008;
extern void fn_8017B684(void *name, s32 *a, s32 *b, s32 c);
extern void fn_8016F89C(void *buf);

void fn_800A12A8(void *name, s32 arg1, s32 arg2, s32 r, s32 g, s32 b,
                 s32 z1, s32 z2, f32 fa, f32 fb, f32 fc)
{
    u8 buf[0x48] __attribute__((aligned(16)));
    s32 w14;
    s32 w10;

    fn_8017B684(name, &w10, &w14, 0);
    *(f32 *)(buf + 0x00) = (f32)arg1;
    *(f32 *)(buf + 0x04) = (f32)arg2;
    *(f32 *)(buf + 0x08) = lbl_80388B48;
    *(f32 *)(buf + 0x10) = lbl_80388B34;
    *(f32 *)(buf + 0x14) = lbl_80388B34;
    *(f32 *)(buf + 0x18) = (f32)(u32)w10;
    *(f32 *)(buf + 0x1c) = (f32)(u32)w14;
    *(f32 *)(buf + 0x20) = fb;
    *(f32 *)(buf + 0x24) = fc;
    *(s32 *)(buf + 0x28) = z1;
    *(s32 *)(buf + 0x2c) = z2;
    *(f32 *)(buf + 0x30) = (f32)(u8)r / lbl_80388B58;
    *(f32 *)(buf + 0x34) = (f32)(u8)g / lbl_80388B58;
    *(f32 *)(buf + 0x38) = (f32)(u8)b / lbl_80388B58;
    *(f32 *)(buf + 0x3c) = fa;
    *(u32 *)(buf + 0x40) = 0x1000714;
    if (lbl_80386008 != 0) {
        *(u32 *)(buf + 0x40) |= 0x20000;
    }
    *(u32 *)(buf + 0x44) = (u32)name;
    fn_8016F89C(buf);
}
