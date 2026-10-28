#include "types.h"

typedef struct {
    u8 pad[0x38];
    u32 f38;
    u8 rest[0xC];
} Ent;

extern u32 lbl_80386AD8;
extern Ent lbl_802FC9A0[];
extern Ent lbl_802FCAC0[];

Ent *fn_801815DC(u32 arg0) {

u32 n;
u32 i;
Ent *p;

    n = lbl_80386AD8;
    p = lbl_802FC9A0;
    i = 0;
    while (i < n) {
        if (p->f38 == arg0) {
            break;
        }
        i++;
        p++;
    }
    if (i == n) {
        p = lbl_802FCAC0;
    }
    return p;
}
