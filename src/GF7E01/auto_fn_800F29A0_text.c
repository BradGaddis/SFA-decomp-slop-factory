#include "types.h"

__declspec(section ".data") extern u32 lbl_802D3D40;
extern void fn_800CA318();
extern void fn_801EF254(void *, void *, u32, u32, u32);

void fn_800F29A0(void);

__declspec(section ".ctors") static void (*const ctor_800F29A0)(void) = fn_800F29A0;

void fn_800F29A0(void) {
    fn_801EF254((u32 *) &lbl_802D3D40, (void *) fn_800CA318, 0U, 8U, 5U);
}
