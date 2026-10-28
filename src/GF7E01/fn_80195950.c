#include "types.h"

typedef struct {
    u8 pad0[0x30];
    s32 (*m30)(void *);
} Vt;

typedef struct {
    Vt *vt;
} Obj;

typedef struct {
    u8 pad0[0x50];
    Obj *f50;
} G;

__declspec(section ".data") extern G lbl_80335F60;

s32 fn_80195950(void) {
    Obj *o = lbl_80335F60.f50;

    if (o != 0) {
        return o->vt->m30(o);
    }
    return 0;
}
