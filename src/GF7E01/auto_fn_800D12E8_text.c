#include "types.h"

typedef struct {
    u8* p;
    u32 unk4;
} G;

extern G lbl_80386184;
extern void fn_800E7584(void* p, s32 v);

void fn_800D12E8(void) {
    u8* q;
    u8 ok = 0;

    if (lbl_80386184.p != NULL && *(u32*)lbl_80386184.p == lbl_80386184.unk4) {
        ok = 1;
    }
    q = ok != 0 ? lbl_80386184.p : NULL;
    if (q != NULL) {
        fn_800E7584(q, -1);
    }
}
