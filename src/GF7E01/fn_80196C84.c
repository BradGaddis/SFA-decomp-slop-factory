#include "types.h"

extern u8 lbl_80336E20[];
extern u8 lbl_80296F80[];
extern u32 (*lbl_80386B84)(void *, s32, s32);
extern s32 lbl_80386B88;

extern void fn_8014FAAC(u32, u32, u32);
extern u32 fn_801551DC(u32, u32);

u32 fn_80196C84(u32 arg0, s32 arg1)
{
    u8 *p;
    u32 result;

    p = lbl_80336E20 + arg0 * 0xA040;
    p[0xC] = 0;
    if (arg1 == 0) {
        p[0xA] = 1;
        p[0x8] = 0;
        p[0x9] = 0;
        p[0x7] = 0;
        fn_8014FAAC(arg0, (u32) (p + 0x28), (u32) (p + 0x2C));
        result = fn_801551DC(arg0, (u32) (p + 0x18));
        if (lbl_80386B84 != NULL) {
            result = lbl_80386B84(lbl_80296F80 + arg0 * 8, lbl_80386B88, arg0 * 8);
        }
    } else {
        if (arg1 == -6) {
            p[0x8] = 1;
        }
        if (arg1 == -5) {
            lbl_80336E20[arg0 * 0xA040 + 7] = 1;
        }
        if (lbl_80386B84 != NULL) {
            result = lbl_80386B84(lbl_80296F80 + arg0 * 8, lbl_80386B88, arg0 * 8);
        }
    }
    return result;
}
