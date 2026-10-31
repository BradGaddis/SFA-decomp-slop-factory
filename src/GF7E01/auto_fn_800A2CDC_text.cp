#include "types.h"

extern "C" {

void fn_80162378(void*, void*);
extern u32 lbl_80386018;

typedef struct {
    u32 x, y;
} Pair;

typedef struct {
    Pair a, b;
} Quad;

typedef struct {
    u8 pad[0xe0];
    s32 f0e0;
    u8 pad2[0x110 - 0xe4];
    Quad f110;
} Obj;

void fn_800A2CDC(void* arg0) {
    Obj* o = (Obj*)lbl_80386018;
    Quad v;

    if (o == 0 || o->f0e0 < 0) {
        return;
    }
    v = o->f110;
    fn_80162378(arg0, &v);
}

}
