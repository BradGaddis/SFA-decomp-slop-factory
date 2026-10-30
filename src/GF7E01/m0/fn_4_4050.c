#include "types.h"

__declspec(section ".data") extern u8 lbl_4_bss_274[];

extern u32 fn_800203E4(u32);

void fn_4_4050(void) {
    u8 *p = lbl_4_bss_274;
    u8 *q = p;
    s32 i;

    p[0] = 0;
    p[1] = 1;
    p[2] = 2;
    p[3] = 3;
    for (i = 0; i < 4; i++) {
        u32 j = fn_800203E4(3);
        u8 t = *q;
        *q = p[j];
        p[j] = t;
        q++;
    }
}
