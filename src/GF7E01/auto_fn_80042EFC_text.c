#include "types.h"

u32 fn_80042F3C();

__declspec(section ".data") extern M2C_UNK lbl_80227000;

void fn_800404F8(void *, void *);

void fn_80042EFC(u32 arg0) {
    fn_800404F8((void *) arg0, &lbl_80227000);
    M2C_FIELD(arg0, u32 *, 0x20) = (u32) fn_80042F3C;
}
