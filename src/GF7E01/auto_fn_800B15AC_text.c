#include "types.h"

extern s32 lbl_80249D7C[];
extern u32 lbl_80386120;
extern s8 lbl_80386148;
extern void fn_800B16CC(void);
extern u32 fn_800C54D8(void);
extern s32 fn_80194654(s32, u32, u32, u32, u32);
extern s32 fn_801952E4(s32);
extern void fn_80194930(s32);
extern void fn_80160030(u32);
extern u32 fn_8015FFD4(u32);
extern void fn_800C53EC(u32, void *);
extern void fn_8001A884(u32, s32, u32, void *);

u32 fn_800B15AC(s32 arg0) {
    s32 ret;
    s32 size;
    s32 sz;
    u32 ptr;
    u32 aligned;

    if (arg0 < 0 || arg0 >= 0xA) {
        return -1U;
    }
    if (lbl_80386148 != 0) {
        aligned = (fn_800C54D8() + 0x1F) & ~0x1F;
    } else {
        ret = fn_80194654(lbl_80249D7C[arg0], 1, 0, 3, 0);
        if (ret < 0) {
            sz = 0;
        } else {
            sz = fn_801952E4(ret);
            fn_80194930(ret);
        }
        size = sz;
        aligned = (sz + 0x1F) & ~0x1F;
    }
    if (lbl_80386120 != 0) {
        fn_80160030(lbl_80386120);
    }
    ptr = fn_8015FFD4(aligned);
    lbl_80386120 = ptr;
    if (ptr == 0) {
        return -1U;
    }
    if (lbl_80386148 != 0) {
        fn_800C53EC(ptr, fn_800B16CC);
    } else {
        fn_8001A884(ptr, lbl_80249D7C[arg0], size, fn_800B16CC);
    }
    return 0;
}
