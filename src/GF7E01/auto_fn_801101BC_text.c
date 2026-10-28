#include "types.h"

extern u32 fn_8003D1D4(u8 *, u32, s32, s32);
extern u8 lbl_802B2900[];
extern void fn_8011023C(void);
extern void fn_80110238(void);
extern void fn_8011022C(void);
extern u32 lbl_803863F8;

void fn_801101BC(u32 arg)
{
    u8 *p = (u8 *)fn_8003D1D4(lbl_802B2900, arg, -1, 0x400);

    if (p != NULL) {
        *(u32 *)(p + 0x20) = (u32)fn_8011023C;
        *(u32 *)(p + 0x2c) = (u32)fn_80110238;
        *(u32 *)(p + 0x28) = (u32)fn_8011022C;
        *(u16 *)(p + 6) |= 1;
        lbl_803863F8 = (u32)p;
    }
}
