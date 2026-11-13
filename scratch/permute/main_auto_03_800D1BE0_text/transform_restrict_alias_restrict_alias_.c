#include "types.h"

typedef struct {
    u32 *node; /* 0x0 */
    u32 tag;   /* 0x4 */
} Ctx;

typedef struct {
    u8 pad0[0x4A];
    s16 f4A;
    s8 f4C;
    u8 pad4D[0x10B];
    u8 f158;
    s8 f159;
    s8 f15A;
    s8 f15B;
} Node;

void fn_800D1BE0(Ctx * __restrict c, u32 v, s32 v2) {
    Ctx *self = c;
    u8 ok;
    u8 b8;
    Node *p;

    b8 = v;
    p = (Node *)self->node;
    ok = 0;
    if ((p != NULL) && (*(u32 *)p == self->tag)) {
        ok = 1;
    }
    if (!ok) {
        return;
    }

    ok = 0;
    if ((p != NULL) && (*(u32 *)p == self->tag)) {
        ok = 1;
    }
    p = ok ? p : NULL;
    p->f158 = b8;

    p = (Node *)self->node;
    ok = 0;
    if ((p != NULL) && (*(u32 *)p == self->tag)) {
        ok = 1;
    }
    p = ok ? p : NULL;
    p->f159 = v;

    p = (Node *)self->node;
    ok = 0;
    if ((p != NULL) && (*(u32 *)p == self->tag)) {
        ok = 1;
    }
    p = ok ? p : NULL;
    p->f15A = v;

    p = (Node *)self->node;
    ok = 0;
    if ((p != NULL) && (*(u32 *)p == self->tag)) {
        ok = 1;
    }
    p = ok ? p : NULL;
    p->f15B = v2;
}

void fn_800D1CF0(Ctx *self, s8 v) {
    u8 ok;
    u8 b8;
    Node *p;

    b8 = v;
    p = (Node *)self->node;
    ok = 0;
    if ((p != NULL) && (*(u32 *)p == self->tag)) {
        ok = 1;
    }
    if (!ok) {
        return;
    }

    ok = 0;
    if ((p != NULL) && (*(u32 *)p == self->tag)) {
        ok = 1;
    }
    p = ok ? p : NULL;
    p->f4C = v;
}

void fn_800D1D54(Ctx *self, s16 v) {
    u8 ok;
    u8 b8;
    Node *p;

    b8 = v;
    p = (Node *)self->node;
    ok = 0;
    if ((p != NULL) && (*(u32 *)p == self->tag)) {
        ok = 1;
    }
    if (!ok) {
        return;
    }

    ok = 0;
    if ((p != NULL) && (*(u32 *)p == self->tag)) {
        ok = 1;
    }
    p = ok ? p : NULL;
    p->f4A = v;
}
