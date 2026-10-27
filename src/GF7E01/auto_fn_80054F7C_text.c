#include "types.h"
__declspec(section ".data") extern u8 lbl_802A2B60;
extern void fn_800433EC(u8, void *);
extern void fn_80047C64(void *, void *, void *);
u32 fn_80054F7C(u32 arg0) {
    u8 *p = (u8 *) arg0;
    u8 *t;
    fn_800433EC(p[0xE6], p);
    p[0xE7] = 0;
    ((u8 *) *(void **)(p + 0xF0))[0xE7] = 0;
    t = &lbl_802A2B60 + p[0xE6] * 0x48;
    t[0xB] = 0;
    p[0xE8] = 0;
    ((u8 *) *(void **)(p + 0xF0))[0xE8] = 0;
    t = &lbl_802A2B60 + p[0xE6] * 0x48;
    t[0xC] = 0;
    t = &lbl_802A2B60 + p[0xE6] * 0x48;
    t[0xD] = 0;
    fn_80047C64(p, t, &lbl_802A2B60);
    return 0;
}
