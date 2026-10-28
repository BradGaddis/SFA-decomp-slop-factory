#include "types.h"

extern s32 fn_801D585C(void);
extern void *memset(void *, int, u32);
extern s32 fn_801B7AB8(s32, u32);
extern u32 fn_801CEB3C(s32, s32);
__declspec(section ".data") extern u8 lbl_8036CE28[];
__declspec(section ".data") extern u8 lbl_8036CEA4[];

u32 fn_801D58D0(void) {
    u8 *base = lbl_8036CE28;
    s32 r;
    s32 v;

    if (fn_801D585C() != 0) {
        for (;;) {
        }
    }
    r = fn_801B7AB8(8, (u32)lbl_8036CEA4);
    if (r != 0) {
        return fn_801CEB3C(0, ((u32)(r + 0xFD0000) == 0xFF05) ? -0xFFF0ED : -0xFFF0FF);
    }
    memset(base + 0x58, 0, 0x24);
    memset(base + 0x50, 0, 8);
    memset(base + 0x10, 0, 0x40);
    *(u32 *)base = 0;
    return 0;
}
