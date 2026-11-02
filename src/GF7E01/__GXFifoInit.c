#include "types.h"
extern u32 fn_8015662C();

s32 fn_80135E0C();                                  /* extern */
extern s32 lbl_803868B8;
extern s32 lbl_803868BC;
extern s32 lbl_803868C0;
extern s32 lbl_803868C8;

void __GXFifoInit(void) {
    __OSSetInterruptHandler(0x11, fn_8015662C);
    __OSUnmaskInterrupts(0x4000U);
    lbl_803868C0 = fn_80135E0C();
    lbl_803868C8 = 0;
    lbl_803868B8 = 0;
    lbl_803868BC = 0;
}
