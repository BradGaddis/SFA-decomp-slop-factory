#include "types.h"

extern "C" {

extern u8 lbl_802D2D40[];
extern void fn_800DC5B8(void);
extern void fn_801EF254(u8 *, void (*)(void), int, int, int);

void fn_800EE1CC(void)
{
    fn_801EF254(lbl_802D2D40, fn_800DC5B8, 0, 0xC, 0x3C);
}

__declspec(section ".ctors") void (*const _ctors[])(void) = {
    fn_800EE1CC
};

}
