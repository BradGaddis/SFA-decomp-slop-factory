#include "types.h"
extern u8 lbl_802B2900[];
extern u8 lbl_802A2B60[];
extern u8 lbl_11_rodata_640[];
extern u32 fn_8003D1D4(void *, u32, s32, u32);
extern u32 fn_8002010C(void *, u32, u32);
extern void fn_8001F4C0(void *, s32);
extern void fn_80025FD0(void *, s32, void *, s32);
extern void fn_80067D2C(s32, void *, s32, void *, s32);
extern void fn_11_4DA0(void);
extern void fn_11_4E58(void);
extern void fn_11_4F94(void);
extern void fn_11_5440(void);

u32 fn_11_48D8(u32 arg0, void **arg1) {
    u8 *r; void *src; u8 *pd; s16 t168;
    src = *arg1;
    r = (u8 *)fn_8003D1D4(lbl_802B2900, arg0, -1, 0x180);
    if (r != 0) {
        fn_8002010C((void *) (u32)r, 4, *(u16 *) (lbl_11_rodata_640 + 0x24));
        *(u16 *) ((u32)r + 0xC8) = 0xA00;
        if (lbl_11_rodata_640[0x28] & 2) { *(u16 *) ((u32)r + 0xC8) |= 0xC000; }
        pd = lbl_11_rodata_640 + 0x1C;
        fn_8001F4C0((void *) (u32)r, *(u16 *) (pd));
        *(u16 *) ((u32)r + 0xE4) = 0;
        *(u32 *) ((u32)r + 0xA8) = *(u16 *) (lbl_11_rodata_640 + 0x1E);
        if (lbl_802A2B60[0x13E] == 1 && *(s16 *) (lbl_11_rodata_640 + 0x20) == 0x94) { *(u32 *) ((u32)r + 0xA8) = 0x59C; }
        *(u16 *) ((u32)r + 0x16C) = *(u16 *) (lbl_11_rodata_640 + 0x26);
        if (*(s16 *) (lbl_11_rodata_640 + 0x20) >= 0) {
            fn_80025FD0((void *) (u32)r, *(s16 *) (lbl_11_rodata_640 + 0x20), (void *) (u32)r, 0x1FF);
            if (*(s16 *) (lbl_11_rodata_640 + 0x20) == 0x29F) { fn_80067D2C(0x2A0, (void *) (u32)r, 0, (u8 *) ((u32)r + 0x40), 0x200E); }
        }
        *(void **) ((u32)r + 0x20) = (void *) fn_11_4F94;
        *(void **) ((u32)r + 0x24) = (void *) fn_11_5440;
        *(void **) ((u32)r + 0x2C) = (void *) fn_11_4E58;
        *(void **) ((u32)r + 0xC4) = (void *) fn_11_4DA0;
        t168 = *(s16 *) (lbl_11_rodata_640 + 0x22);
        *(f32 *) ((u32)r + 0x80) = *(f32 *) ((u8 *) src + 0);
        *(f32 *) ((u32)r + 0x84) = *(f32 *) ((u8 *) src + 4);
        *(f32 *) ((u32)r + 0x88) = *(f32 *) ((u8 *) src + 8);
        *(s16 *) ((u32)r + 0x168) = t168;
        *(void **) ((u32)r + 0x170) = (void *) pd;
    }
    return (u32)r;
}
