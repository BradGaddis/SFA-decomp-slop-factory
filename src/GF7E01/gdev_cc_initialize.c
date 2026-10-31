#include "types.h"

extern void MWTRACE(u32, ...);
extern void fn_80200424(void *, void *);
extern void CircleBufferInitialize(void *, void *, u32);
extern char lbl_8021C844[];
extern char lbl_8021C858[];
extern u8 lbl_803847A0[];
extern u8 lbl_80384CA0[];

u32 gdev_cc_initialize(void *arg0, void *arg1) {
    MWTRACE(1, lbl_8021C844);
    fn_80200424(arg0, arg1);
    MWTRACE(1, lbl_8021C858);
    CircleBufferInitialize(lbl_80384CA0, lbl_803847A0, 0x500);
    return 0;
}
