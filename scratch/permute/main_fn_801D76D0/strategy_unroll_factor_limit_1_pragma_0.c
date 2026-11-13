#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern u32 lbl_8036C3E8[];

extern s32 fn_801CEB3C(u32, u32);
extern u32 fn_801D7408(u32, u32);

u32 fn_801D76D0(u32 arg0, u32 arg1) {
    s32 idx;
    u32 *base;
    u32 *p;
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
    if (base[0] == 0U) {
        idx = 0;
    } else {
        p = &base[1];
        if (p[0] == 0U) {
            idx = 1;
        } else if (*++p == 0U) {
            idx = 2;
        } else if (*++p == 0U) {
            idx = 3;
        } else if (*++p == 0U) {
            idx = 4;
        } else if (*++p == 0U) {
            idx = 5;
        } else if (*++p == 0U) {
            idx = 6;
        } else if (*++p == 0U) {
            idx = 7;
        } else {
            idx = -1;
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
