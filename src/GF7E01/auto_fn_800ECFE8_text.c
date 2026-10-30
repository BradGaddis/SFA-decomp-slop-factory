#include "types.h"

__declspec(section ".data") extern u32 lbl_802D2AE0;
extern void fn_800DC5B8();
extern void fn_801EF254(void*, void*, u32, u32, u32);

void fn_800ECFE8(void);

__declspec(section ".ctors") static void (*const ctor_800ECFE8)(void) = fn_800ECFE8;

void fn_800ECFE8(void) {
    fn_801EF254((u32*)&lbl_802D2AE0, (void*)fn_800DC5B8, 0U, 0xCU, 0xDU);
}
