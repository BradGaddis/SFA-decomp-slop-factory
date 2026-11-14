#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct Entry {
    void *p;
    s32 a;
    s32 b;
    s32 c;
} Entry;

extern volatile Entry lbl_8_bss_250[15];
extern volatile u8 lbl_8_bss_24D;
extern u8 lbl_8_rodata_C30[];
extern u8 lbl_8_rodata_C34[];
extern u8 lbl_8_rodata_C3C[];
extern u8 lbl_8_rodata_C44[];
extern u8 lbl_8_rodata_C4C[];
extern u8 lbl_8_rodata_C54[];
extern u8 lbl_8_rodata_C60[];
extern u8 lbl_8_rodata_C68[];
extern u8 lbl_8_rodata_C70[];
extern u8 lbl_8_rodata_C7C[];

Entry *fn_8_46F38(void)
{
    u16 s0;
    volatile Entry local[11];

    if ((s8) lbl_8_bss_24D == 0) {
        lbl_8_bss_250[0].p = lbl_8_rodata_C30;
        local[10].a = 0;
        local[10].b = 0;
        local[10].c = 0;
        lbl_8_bss_250[0].a = 0;
        lbl_8_bss_250[0].b = 0;
        lbl_8_bss_250[0].c = 0;
        local[9].a = 0;
        local[9].b = 0;
        local[9].c = 1;
        lbl_8_bss_250[1].p = lbl_8_rodata_C34;
        lbl_8_bss_250[1].a = 0;
        lbl_8_bss_250[1].b = 0;
        lbl_8_bss_250[1].c = 1;
        local[8].a = 0;
        local[8].b = 0;
        local[8].c = 2;
        lbl_8_bss_250[2].p = lbl_8_rodata_C3C;
        lbl_8_bss_250[2].a = 0;
        lbl_8_bss_250[2].b = 0;
        lbl_8_bss_250[2].c = 2;
        local[7].a = 0;
        local[7].b = 0;
        local[7].c = 3;
        lbl_8_bss_250[3].p = lbl_8_rodata_C44;
        lbl_8_bss_250[3].a = 0;
        lbl_8_bss_250[3].b = 0;
        lbl_8_bss_250[3].c = 3;
        local[6].a = 0;
        local[6].b = 0;
        local[6].c = 4;
        lbl_8_bss_250[4].p = lbl_8_rodata_C4C;
        lbl_8_bss_250[4].a = 0;
        lbl_8_bss_250[4].b = 0;
        lbl_8_bss_250[4].c = 4;
        local[5].a = 0;
        local[5].b = 0;
        local[5].c = 5;
        lbl_8_bss_250[5].p = lbl_8_rodata_C54;
        lbl_8_bss_250[5].a = 0;
        lbl_8_bss_250[5].b = 0;
        lbl_8_bss_250[5].c = 5;
        local[4].a = 2;
        local[4].b = 0;
        local[4].c = 6;
        lbl_8_bss_250[6].p = lbl_8_rodata_C60;
        lbl_8_bss_250[6].a = 2;
        lbl_8_bss_250[6].b = 0;
        lbl_8_bss_250[6].c = 6;
        local[3].a = 2;
        local[3].b = 1;
        local[3].c = 7;
        lbl_8_bss_250[7].p = lbl_8_rodata_C68;
        lbl_8_bss_250[7].a = 2;
        lbl_8_bss_250[7].b = 1;
        lbl_8_bss_250[7].c = 7;
        local[2].a = 2;
        local[2].b = 1;
        local[2].c = 8;
        lbl_8_bss_250[8].p = lbl_8_rodata_C70;
        lbl_8_bss_250[8].a = 2;
        lbl_8_bss_250[8].b = 1;
        lbl_8_bss_250[8].c = 8;
        local[1].a = 2;
        local[1].b = 1;
        local[1].c = 9;
        lbl_8_bss_250[9].p = lbl_8_rodata_C7C;
        lbl_8_bss_250[9].a = 2;
        lbl_8_bss_250[9].b = 1;
        lbl_8_bss_250[9].c = 9;
        local[0].a = 1;
        local[0].b = 0;
        local[0].c = 0;
        lbl_8_bss_250[10].p = 0;
        lbl_8_bss_250[10].a = 1;
        lbl_8_bss_250[10].b = 0;
        lbl_8_bss_250[10].c = 0;
        lbl_8_bss_24D = 1;
    }
    return (Entry *) lbl_8_bss_250;
}
