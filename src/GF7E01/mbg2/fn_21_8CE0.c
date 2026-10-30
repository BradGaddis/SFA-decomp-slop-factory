#include "types.h"

extern u32 lbl_21_bss_384;
extern void fn_21_8C60(void);

void fn_21_8CE0(void) {
    lbl_21_bss_384 = 0;
    fn_21_8C60();
}

__declspec(section ".text") static const u8 pad[20] = {0};
