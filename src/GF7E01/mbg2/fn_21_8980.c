#include "types.h"

extern u8 lbl_21_bss_49C[];
extern u8 lbl_21_bss_4BC[];
extern void fn_80134044(void *, void *, u32);

void fn_21_8980(void) {
    fn_80134044(lbl_21_bss_49C, lbl_21_bss_4BC, 0x1000);
}

__declspec(section ".text") static const u8 pad[12] = {0};
