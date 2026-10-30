#include "types.h"

extern u32 lbl_20_bss_384;
extern void fn_20_8C40(void);

void fn_20_8CC0(void) {
    lbl_20_bss_384 = 0;
    fn_20_8C40();
}

__declspec(section ".text") static const u8 pad[20] = {0};
