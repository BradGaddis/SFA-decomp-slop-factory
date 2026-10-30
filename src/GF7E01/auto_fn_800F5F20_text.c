#include "types.h"

__declspec(section ".data") extern u32 lbl_802D452C;
extern void fn_800F5F5C();
extern void fn_801EF254(void*, void*, u32, u32, u32);

void fn_800F5F20(void);

__declspec(section ".ctors") static void (*const ctor_800F5F20)(void) = fn_800F5F20;

void fn_800F5F20(void) {
    fn_801EF254((u32*)&lbl_802D452C, (void*)fn_800F5F5C, 0U, 0x54U, 0x9U);
}
