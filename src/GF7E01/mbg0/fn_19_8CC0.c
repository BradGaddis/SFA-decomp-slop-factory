#include "types.h"

extern u32 lbl_19_bss_384;
extern void fn_19_8C40(void);

void fn_19_8CC0(void) {
    lbl_19_bss_384 = 0;
    fn_19_8C40();
}

__declspec(section ".text") static const u8 pad[20] = {0};
