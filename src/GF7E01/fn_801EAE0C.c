#include "types.h"

extern void memset(void *, s32, u32);
extern void fn_801EDF88(void *, s32);
extern void fn_801E8E64(void *, s32);
extern void fn_801E8E7C(void *);
__declspec(section ".data") extern s32 lbl_803839D8;

s32 fn_801EAE0C(void) {
    s32 sp14[0x10];
    u32 sp8[3];

    lbl_803839D8 = 0;
    memset(&sp14, 0, 0x40);
    *(u8 *) ((u8 *) sp14 + 4) = 0x80;
    sp14[0] = 0x40;
    *(u8 *) ((u8 *) sp14 + 8) = 0;
    fn_801EDF88(&sp14, 0x40);
    fn_801E8E64(&sp8, 1);
    fn_801E8E7C(&sp8);
    return 0;
}
