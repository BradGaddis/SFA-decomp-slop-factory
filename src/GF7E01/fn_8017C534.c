#include "types.h"

typedef struct {
    u32 f0;
    u8  f4;
    u8  f5;
    u16 f6;
} Rec;

typedef struct { u32 *a; u32 *b; } Heads;
extern Heads lbl_803859D0;

s32 fn_8017C534(Rec * p) {
    s32 r = 0;
    u32 **h = (u32 **)&lbl_803859D0;
    if (*h[0] != p->f0) {
        r = 1;
        if (*h[1] != p->f0) {
            r = 2;
        }
    }
    if (r == 2) return -1;
    if ((u8)p->f4 != 0x80) return -1;
    if ((u8)p->f5 != 2) return -1;
    return p->f6;
}