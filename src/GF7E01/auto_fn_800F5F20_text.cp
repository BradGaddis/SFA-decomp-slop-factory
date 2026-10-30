#include "types.h"

extern "C" {

extern u8 lbl_802D452C[];
extern void fn_800F5F5C(void);
extern void fn_801EF254(u8 *, void (*)(void), int, int, int);

void fn_800F5F20(void)
{
    fn_801EF254(lbl_802D452C, fn_800F5F5C, 0, 0x54, 0x9);
}

__declspec(section ".ctors") void (*const _ctors[])(void) = {
    fn_800F5F20
};

}
