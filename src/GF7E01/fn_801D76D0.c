#include "types.h"

__declspec(section ".data") extern u32 lbl_8036C3E8[];

extern s32 fn_801CEB3C(u32, u32);
extern u32 fn_801D7408(u32, u32);

u32 fn_801D76D0(u32 arg0, u32 arg1) {
    s32 idx;
    s32 i;
    u32 *base;
    u32 ret;

    base = lbl_8036C3E8 + 0x204 / 4;
    if ((*(u32 *) ((u8 *) arg0 + 4)) == 0U) {
        ret = fn_801CEB3C(0, -0xFFFDFC);
    } else if ((*(u32 *) ((u8 *) arg0 + 0x40)) < 0x35B8U) {
        ret = fn_801CEB3C(0, -0xFFFDFB);
    } else {
        ret = 0;
    }
    if ((s32) ret != 0) {
        return 0U;
    }
    idx = -1;
    for (i = 0; i < 8; i++) {
        if (base[i] == 0U) {
            idx = i;
            break;
        }
    }
    if (idx == -1) {
        fn_801CEB3C(0, -0xFFFDFA);
        return 0U;
    }
    ret = fn_801D7408(arg0, arg1);
    base[idx] = ret;
    return ret;
}
