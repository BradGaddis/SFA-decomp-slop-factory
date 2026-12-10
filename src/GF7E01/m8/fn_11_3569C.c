#include "types.h"

extern void *lbl_80386450;

typedef struct { s16 val; u8 p0[4]; u8 flag; u8 p1[3]; s8 cnt; u8 p2; } It;
typedef struct { u32 id; u32 pad; It *items; u32 pad2[3]; } Ent;

#define MARK(q) do { if ((q)->val + (q)->cnt != 0) (q)->flag |= 1; } while (0)

void fn_11_3569C(u32 arg0) {
    Ent *e;
    It *t;
    s32 i, j, k;
    if (lbl_80386450 == 0) return;
    e = (Ent *)lbl_80386450;
    if (e == 0) return;
    for (i = 0; i < 8; i++) {
        if (e->id >= 0x10) {
            if (e->id == arg0) return;
            t = e->items;
            if (t != 0) {
                for (j = 0; j < 0x40; j++) {
                    k = j * 4;
                    MARK(t+k); MARK(t+k+1); MARK(t+k+2); MARK(t+k+3);
                }
            }
        }
        e++;
    }
}