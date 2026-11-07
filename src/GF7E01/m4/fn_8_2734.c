#include "types.h"

typedef struct {
    u32 a;
    u32 b;
} T;

typedef struct {
    u32 unk0;
    u32 unk4;
    void *vt;
    u8 *unkC;
    T *begin;
    T *end;
    s32 count;
    s32 unk1C;
    u8 unk20;
    u32 unk24;
} S;

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 data[0x20];
} P;

extern u32 lbl_8_data_9A0[];
extern u32 lbl_8_data_994[];

void fn_8_2734(S *s, P *p) {
    T *q;
    T *old;
    s32 n;

    s->vt = lbl_8_data_9A0;
    n = p->unk4;
    s->unk0 = 0;
    s->unk4 = 0;
    s->vt = lbl_8_data_994;
    s->unkC = (u8 *)p;
    s->begin = 0;
    s->end = 0;
    s->count = 0;
    s->unk1C = 1;
    s->unk20 = 0;
    s->unk24 = 0;
    for (q = s->begin; q != s->end; q++) {
    }
    s->begin = (T *)((u8 *)p + 0x28);
    s->end = (T *)((u8 *)p + 0x28);
    s->count = n;
    old = s->end;
    s->end = s->begin + s->count;
    if (old > s->end) {
        for (q = s->end; q != old; q++) {
        }
    }
}
