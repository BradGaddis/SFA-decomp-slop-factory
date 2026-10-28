#include "types.h"

typedef struct {
    u32 unk0;
    s32 unk4;
} S;

void fn_801AA83C(S *src, s32 limit, S *a, S *b) {
    *a = *src;
    b->unk4 = a->unk4;
    if (a->unk4 > limit) {
        a->unk4 = limit;
    }
    b->unk4 -= a->unk4;
    if (b->unk4 == 0) {
        b->unk0 = 0;
        return;
    }
    b->unk0 = a->unk0 + a->unk4;
}
