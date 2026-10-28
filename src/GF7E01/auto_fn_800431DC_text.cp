#include "types.h"

extern "C" __declspec(section ".data") M2C_UNK lbl_802271E0;

extern "C" void fn_800404F8(void *, void *);
extern "C" void fn_8004321C();

extern "C" void fn_800431DC(u32 arg0) {
    fn_800404F8((void *) arg0, &lbl_802271E0);
    M2C_FIELD(arg0, u32 *, 0x20) = (u32) fn_8004321C;
}
