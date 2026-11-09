#include "types.h"

extern u8 lbl_802B2900[];

typedef struct {
    u8 pad[0xb0];
    u8 hi : 1;
    u8 rest : 7;
} flags_b0;

extern u8 *fn_8003D1D4(void *, u32, s32, u32);
extern void fn_8002010C(void *, u32, u32);
extern void fn_8002AFDC(void);
extern u32 fn_8002AE10(u32, u32);
extern void fn_8002B048(void *);
extern void fn_8002B0FC(void *);
extern void fn_8002B0A4(void *);
extern void fn_8002B5B0(void *);
extern void fn_8002B8E8(void *);
extern void fn_8002B6B4(void *);
extern void fn_8002B684(void *);
extern void fn_8002B2DC(void *);

u32 fn_8002AC24(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3, u32 arg4, u32 arg5) {
    u8 *p;

    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x160);
    if (p != NULL) {
        fn_8002010C(p, 1, 0);
        *(u32 *) (p + 0x24) = (u32) fn_8002AFDC;
        *(u32 *) (p + 0x2c) = (u32) fn_8002AE10;
        *(f32 *) (p + 0xd0) = *(f32 *) (arg3 + 0x0);
        *(f32 *) (p + 0xd4) = *(f32 *) (arg3 + 0x4);
        *(f32 *) (p + 0xd8) = *(f32 *) (arg3 + 0x8);
        *(u32 *) (p + 0xe0) = *(u32 *) (arg3 + 0xc);
        *(u32 *) (p + 0xe4) = *(u32 *) (arg3 + 0x10);
        *(u32 *) (p + 0xe8) = *(u32 *) (arg3 + 0x14);
        *(u32 *) (p + 0xa8) = arg2;
        *(f32 *) (p + 0x80) = *(f32 *) (p + 0xd0);
        *(f32 *) (p + 0x84) = *(f32 *) (p + 0xd4);
        *(f32 *) (p + 0x88) = *(f32 *) (p + 0xd8);
        *(u32 *) (p + 0x90) = *(u32 *) (p + 0xe0);
        *(u32 *) (p + 0x94) = *(u32 *) (p + 0xe4);
        *(u32 *) (p + 0x98) = *(u32 *) (p + 0xe8);
        *(u8 *) (p + 0xac) = (u8) arg4;
        ((flags_b0 *) p)->hi = 1;
        *(u32 *) (p + 0x12c) = 0;
        *(s32 *) (p + 0x130) = (*(u32 *) (p + 0x12c) != 0)
                                   ? *(s32 *) *(u32 **) (p + 0x12c)
                                   : -1;
        *(u32 *) (p + 0xc0) = (u32) arg1;
        if (arg1 != NULL) {
            *(u32 *) (p + 0xc4) = *arg1;
        }
        *(u16 *) (p + 0x6) = (u16) (*(u16 *) (p + 0x6) | 1);
        *(u32 *) (p + 0xc8) = arg5;
        switch (arg5) {
        case 1:
        case 4:
            *(u32 *) (p + 0x20) = (u32) fn_8002B048;
            break;
        case 2:
        case 5:
            *(u32 *) (p + 0x20) = (u32) fn_8002B0FC;
            break;
        case 7:
        case 9:
            *(u32 *) (p + 0x20) = (u32) fn_8002B0A4;
            break;
        case 3:
        case 6:
        case 8:
        case 10:
            *(u32 *) (p + 0x20) = (u32) fn_8002B5B0;
            break;
        case 11:
            *(u32 *) (p + 0x20) = (u32) fn_8002B8E8;
            break;
        case 12:
            *(u32 *) (p + 0x20) = (u32) fn_8002B6B4;
            *(u32 *) (p + 0x28) = (u32) fn_8002B684;
            *(s32 *) (p + 0x13c) = -1;
            break;
        default:
            *(u32 *) (p + 0x20) = (u32) fn_8002B2DC;
            break;
        }
        return (u32) p;
    }
    return 0;
}
