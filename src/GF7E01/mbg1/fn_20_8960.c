#include "types.h"

extern u8 lbl_20_bss_49C[];
extern u8 lbl_20_bss_4BC[];
extern void fn_80134044(void *, void *, u32);

void fn_20_8960(void) {
    fn_80134044(lbl_20_bss_49C, lbl_20_bss_4BC, 0x1000);
}

__declspec(section ".text") static const u8 pad[12] = {0};
