#include "types.h"

typedef struct Ent Ent;
typedef struct Hdr Hdr;

struct Ent {
    u8   pad0[0x24];
    Ent *owner;    /* 0x24 */
    u8   pad1[0x58]; /* 0x28..0x7F */
};                 /* 0x80 */

struct Hdr {
    u8   pad0[0x0A];
    u16  count;    /* 0x0A */
    Hdr *child;    /* 0x0C */
    u8   pad1[0x10]; /* 0x10..0x1F */
    Ent  ent[1];   /* 0x20 */
};

extern Hdr *fn_80169320(void);
extern void fn_8016779C(void *param_2, Ent *e);

void fn_801668C8(void *param_1, void *param_2) {
    Hdr *h;
    u16 n;
    s32 i;
    s32 c;
    Ent *e;

    h = fn_80169320();
    if (h != 0) {
        if (h->child != 0) {
            h = h->child;
        }
        e = h->ent;
        if (e->owner != 0) {
            n = h->count;
            c = n;
            for (i = 0; i < c; i++, e = (Ent *) ((u8 *) e + 0x80)) {
                ((u8 *) e->owner)[8] = 1;
                fn_8016779C(param_2, e);
            }
        }
    }
}
