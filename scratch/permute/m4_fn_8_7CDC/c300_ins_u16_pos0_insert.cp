#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

extern "C" void *memset(void *dst, int c, u32 n);

extern "C" u32 lbl_8_bss_10[];
extern "C" u32 lbl_8_bss_14;
extern "C" u32 lbl_8_bss_18[];
extern "C" u32 lbl_8_bss_1C[];
extern "C" u32 lbl_8_bss_20[];
extern "C" u32 lbl_8_bss_24[];
extern "C" void *lbl_8_bss_28[];
extern "C" void *lbl_8_bss_2C;
extern "C" u32 lbl_8_bss_30[];
extern "C" u32 lbl_8_bss_34;

extern "C" void fn_8_7CDC(u32 base, u32 size)
{
    u16 s0;
    s32 order;

    lbl_8_bss_10[0] = base;
    lbl_8_bss_14 = size;
    lbl_8_bss_34 = 10;
    order = 31 - __cntlzw(sizeof(Blk));
    if (order >= 10) {
        order = -1;
    }
    lbl_8_bss_30[0] = order - 1;
    lbl_8_bss_24[0] = lbl_8_bss_10[0];
    memset((void *)lbl_8_bss_10[0], 0, 40);
    lbl_8_bss_18[0] = lbl_8_bss_10[0] + 40;
    lbl_8_bss_18[0] = (lbl_8_bss_18[0] + 15) & ~15;
    lbl_8_bss_1C[0] = lbl_8_bss_14 - (lbl_8_bss_18[0] - lbl_8_bss_10[0]);
    lbl_8_bss_20[0] = lbl_8_bss_1C[0];
    lbl_8_bss_28[0] = NULL;
    lbl_8_bss_2C = NULL;
}
