#include "types.h"

typedef struct {
    u8 f00;
    u8 pad0[3];
    u32 f04;
    u8 pad1[8];
    u32 f10;
    u32 f14;
    u8 pad2[2];
    u16 f18;
    u8 pad3[4];
    u8 f20;
} Sub;

extern u8 lbl_21_bss_18[];

void fn_21_7E80(void) {
    u8 *b = lbl_21_bss_18;
    Sub *q;

    b[0x154] = 1;
    q = (Sub *) (b + 0x154);
    q->f04 = 0;
    q->f14 = (q->f10 + 1) << 3;
    q->f18 = 0;
    q->f20 = 0;
    *(u32 *) (b + 0x378) = 0;
    *(u32 *) (b + 0x380) = 0;
}
