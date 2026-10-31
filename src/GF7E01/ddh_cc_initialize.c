#include "types.h"

extern void MWTRACE(u32, ...);
extern void fn_80200010(u32, u32);
extern void CircleBufferInitialize(void *, void *, u32);
__declspec(section ".data") extern u32 lbl_8021C764;
__declspec(section ".data") extern u32 lbl_8021C778;
__declspec(section ".data") extern u8 lbl_80384780;
__declspec(section ".data") extern u8 lbl_80383F80;
s32 ddh_cc_initialize(u32 a, u32 b) {
    MWTRACE(1, &lbl_8021C764);
    fn_80200010(a, b);
    MWTRACE(1, &lbl_8021C778);
    CircleBufferInitialize(&lbl_80384780, &lbl_80383F80, 0x800);
    return 0;
}
