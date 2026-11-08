#include "types.h"

typedef struct Sub { u8 pad[4]; u8 *p04; } Sub;
typedef struct Node2 { u8 pad[8]; u8 *p08; } Node2;
typedef struct Node {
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
extern s32 fn_801FBBCC(u8 *, s32, s32);

s32 fn_8_44578(Node *p) {
    u8 *s;
    if ((u32) p->b8 != 0) {
        s = p->p24;
        if ((u32) s == 0) {
            s = lbl_8_rodata_AB1;
        }
        return fn_801FBBCC(s, 0, 0);
    }
    {
        s32 w = p->w10;
        if (w == -1) {
            s = p->p18->p08;
            if ((u32) s == 0) {
                s = lbl_8_rodata_AB1;
            }
        } else {
            s = fn_8_2B64(p->p0C->p04, 7);
        }
    }
    return fn_801FBBCC(s, 0, 0);
}
