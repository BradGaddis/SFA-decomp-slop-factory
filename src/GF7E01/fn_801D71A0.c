#include "types.h"

extern u8 lbl_8036C3E8[];
extern s32 fn_801CEA44();
extern u32 fn_801CEB3C();
extern u32 fn_801DB198();
extern u32 fn_801DB1EC();
extern void fn_801CE988();
extern void fn_801CD4F8();
extern void fn_801D6C4C();

u32 fn_801D71A0(u32 arg0)
{
    s32 r;
    u32 ret;
    u32 n;
    u32 *p;

    if (fn_801CEA44(arg0) != 0) {
        return fn_801CEB3C(0, -0xFFFECF);
    }
    if (*(s32 *)(arg0 + 0x48) != 1) {
        switch (*(s32 *)(arg0 + 0x48)) {
        case 4:
            r = fn_801DB198(arg0, 7, 7, 0, 0);
            if (r != 0) {
                break;
            }
        default:
            r = 0;
            *(s32 *)(arg0 + 0x48) = 1;
            *(s32 *)(arg0 + 0x4C) = 1;
            break;
        }
        if (r == 0) {
            *(s32 *)(arg0 + 0x4C) = 0;
            *(s32 *)(arg0 + 0x48) = 0;
            *(s32 *)((u8 *)lbl_8036C3E8 + 0x1FC) = 1;
            fn_801D6C4C(arg0);
            *(s32 *)((u8 *)lbl_8036C3E8 + 0x1FC) = 0;
        }
    }
    fn_801CE988(arg0 + 0x78);
    fn_801CD4F8(arg0);
    *(s32 *)(arg0 + 0x48) = 0;
    *(s32 *)(arg0 + 0x4C) = 0;
    ret = fn_801DB1EC(arg0, 4);
    p = (u32 *)((u8 *)lbl_8036C3E8 + 0x204);
    if (*p == arg0) {
        *p = 0;
    }
    for (n = 1; n < 8; n++) {
        if (*++p == arg0) {
            *p = 0;
        }
    }
    return ret;
}
