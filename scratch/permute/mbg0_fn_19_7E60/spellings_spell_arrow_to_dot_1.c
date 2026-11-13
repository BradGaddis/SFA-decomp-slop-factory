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

typedef struct {
    u8 pad[0x154];
    Sub sub;
    u8 pad2[0x378 - 0x154 - sizeof(Sub)];
    u32 f378;
    u32 f380;
} State;

extern State lbl_19_bss_18;

void fn_19_7E60(void) {
    Sub *q = &lbl_19_bss_18.sub;
    State *p = &lbl_19_bss_18;
    q->f00 = 1;
    (*q).f04 = 0;
    q->f14 = (q->f10 + 1) << 3;
    q->f18 = 0;
    q->f20 = 0;
    p->f378 = 0;
    p->f380 = 0;
}
