#include "types.h"

typedef struct Sub Sub;
typedef struct Vtbl {
    u8 pad[0x20];
    void (*fn)(Sub* self, int a, void* b);
} Vtbl;
struct Sub {
    Vtbl* vtbl;
};

typedef struct Ent {
    u8 pad0[3];
    s8 count;           /* 0x03 */
    u8 pad4[0x34];      /* 0x04..0x37 */
    Sub* f38[2];        /* 0x38 */
    u8 pad40[0x10];     /* 0x40..0x4F */
    u8 f50[2][8];       /* 0x50 */
    u8 pad60[0x10];     /* 0x60..0x6F */
    s32 f70[2];         /* 0x70 */
    s32 f78;            /* 0x78 */
    s32 f7c;            /* 0x7C */
    u8 pad80[0x68];     /* 0x80..0xE7 */
} Ent;

extern Ent lbl_80364774[];

typedef struct Arg {
    u8 pad[4];
    s32 f4;
} Arg;

void fn_801ABDD8(Arg* a) {
    s32 v;
    s32 u;
    Ent* e;
    s32 j;

    v = a->f4;
    u = v & 0x7FFFFFFF;
    e = &lbl_80364774[u / 2];
    j = u % 2;
    if (e->f70[j] == 1) {
        Sub* o = e->f38[j];
        o->vtbl->fn(o, 1, &e->f50[j]);
        e->f70[j] = 0;
        if (j == e->count - 1) {
            e->f7c += e->f78;
        }
    }
}
