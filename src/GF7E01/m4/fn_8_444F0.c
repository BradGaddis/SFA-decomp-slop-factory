#include "types.h"

typedef struct {
    u8 pad00[4];
    u8 *p04;
} Sub;

typedef struct {
    u8 pad00[8];
    u8 *p08;
} Node2;

typedef struct {
    u8 pad00[8];
    u8 b8;
    u8 pad09[3];
    Sub *p0C;
    s32 w10;
    u8 pad14[4];
    Node2 *p18;
    u8 pad1C[8];
    u8 *p24;
} Node;

extern u8 lbl_8_rodata_AB1[];
extern u8 *fn_8_2B64(u8 *, s32);
extern void fn_801FAA44(u8 *, s32);

void fn_8_444F0(Node *p) {
    u8 *s;

    if (p->b8 != 0) {
        fn_801FAA44(p->p24 == NULL ? lbl_8_rodata_AB1 : p->p24, 0);
        return;
    }
    if (p->w10 == -1) {
        s = p->p18->p08 == NULL ? lbl_8_rodata_AB1 : p->p18->p08;
    } else {
        s = fn_8_2B64(p->p0C->p04, 7);
    }
    fn_801FAA44(s, 0);
}
