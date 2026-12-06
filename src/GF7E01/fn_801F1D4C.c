#include "types.h"

__declspec(section ".data") extern u32 lbl_8021CA18[];

extern void *fn_801F22B0(void *heap, u32 size, u32 *best);
extern void *fn_801F2388(void *heap, u32 size);

typedef struct Node {
    struct Node *f0;
    struct Node *f4;
    u32 f8;
    struct Node *fC;
    u32 f10;
} Node;

typedef struct {
    u32 *prev;
    u32 *next;
    u32 size;
    u32 *free;
    u32 used;
} Block;

u32 fn_801F1D4C(u32 arg0, u32 arg1) {
    u32 *p;
    u32 i;
    u32 *e;
    Block *b;
    Block *nb;
    u32 sp8;
    u32 n;
    u32 max;
    u32 usable;
    u32 sz;
    u32 step;
    Node *cell;
    Node *cp;
    u32 cnt;
    u32 j;
    u32 *prev;
    u32 *next;

    p = lbl_8021CA18;
    i = 0;
    while (arg1 > *p) {
        p++;
        i++;
    }
    e = (u32 *)(arg0 + i * 8 + 4);
    if (e[1] == 0 || ((Block *)e[1])->free == 0) {
        n = 0xFEC / (lbl_8021CA18[i] + 4);
        if (n > 0x100) {
            n = 0x100;
        }
        max = n;
        while (n >= 0xa) {
            nb = (Block *)fn_801F22B0((void *)arg0, n * (lbl_8021CA18[i] + 4) + 0x14, &sp8);
            if (nb != 0) {
                break;
            }
            if (sp8 > 0x14) {
                n = (sp8 - 0x14) / (lbl_8021CA18[i] + 4);
            } else {
                n = 0;
            }
        }
        if (nb == 0 && n < max) {
            nb = (Block *)fn_801F2388((void *)arg0, max * (lbl_8021CA18[i] + 4) + 0x14);
            if (nb == 0) {
                return 0;
            }
        }
        if ((((u32 *)nb)[-1] & 1) == 0) {
            usable = *(u32 *)(((u32 *)nb)[-1] + 8);
        } else {
            usable = ((((u32 *)nb)[-2]) & ~7) - 8;
        }
        if (e[1] == 0) {
            e[1] = (u32)nb;
            e[0] = (u32)nb;
        }
        prev = (u32 *)e[0];
        next = (u32 *)e[1];
        sz = lbl_8021CA18[i];
        step = sz + 4;
        cnt = (usable - 0x14) / step;
        nb->prev = prev;
        nb->next = next;
        prev[1] = (u32)nb;
        next[0] = (u32)nb;
        nb->size = sz;
        cell = (Node *)((u8 *)nb + 0x14);
        for (j = 0; j < cnt - 1; j++) {
            cell->f0 = (Node *)nb;
            cell->f4 = (Node *)((u8 *)cell + step);
            cell = (Node *)((u8 *)cell + step);
        }
        cell->f0 = (Node *)nb;
        cell->f4 = 0;
        nb->free = (u32 *)((u8 *)nb + 0x14);
        nb->used = 0;
        e[1] = (u32)nb;
    }
    b = (Block *)e[1];
    cp = (Node *)b->free;
    b->free = (u32 *)cp->f4;
    b->used++;
    if (b->free == 0) {
        e[1] = (u32)b->next;
        e[0] = ((u32 *)e[0])[1];
    }
    return (u32)((u8 *)cp + 4);
}
