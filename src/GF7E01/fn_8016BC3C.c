#include "types.h"

typedef struct {
    s32 idx;
    u8 pad[0x7c];
    s32* tbl;
} Obj;

extern void fn_8016B5B0(Obj*, s32);
extern void fn_8016B1E8(Obj*, s32);

void fn_8016BC3C(Obj* p, s32 a) {
    switch (p->tbl[p->idx]) {
    case 0xD:
        fn_8016B5B0(p, a);
        break;
    default:
        fn_8016B1E8(p, a);
        break;
    }
}
