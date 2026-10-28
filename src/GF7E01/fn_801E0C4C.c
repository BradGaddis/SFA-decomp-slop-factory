#include "types.h"

typedef struct {
    u8 pad0[0x14];
    void (*m14)(void *);
} Vt;

typedef struct {
    Vt *vt;
} Obj;

typedef struct {
    u8 pad0[0x190];
    Obj *f190;
} Owner;

void fn_801E0C4C(Owner *p) {
    Obj *o = p->f190;

    if (o != 0) {
        o->vt->m14(o);
    }
}
