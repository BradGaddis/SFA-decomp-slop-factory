#include "types.h"

extern f32 lbl_80385768;
extern const f32 lbl_8038A918;

typedef struct Desc {
    u32 unk00;
    u32 unk04;
    u32 unk08;
    f32 unk0C;
} Desc;

typedef struct Ent Ent;

struct Ent {
    s32 unk00;
    u32 unk04;
    u32 unk08;
    union {
        f32 ratio;
        u8 flag;
    } u;
    u8 unk10;
    u8 pad[3];
    union {
        Ent *next;
        u32 cb;
    } l;
};

extern Ent *lbl_80386460;

extern void *malloc(u32 size);
extern void free(void *p);
extern Ent *fn_80127C90(void *key);

void fn_8012764C(void) {
    Ent *e;
    Ent *prev;
    Ent *node;
    Ent *n;
    Ent *p;
    f32 f;
    u32 r;
    struct Args {
        s32 tag;
        s32 a;
        s32 b;
        f32 c;
    } sp;

    prev = 0;
    node = lbl_80386460;
    while (node) {
        if (node->u.ratio <= lbl_80385768) {
            node->unk10 = 1;
            e = fn_80127C90((void *) node->unk08);
            if (e) {
                if (node->u.ratio > lbl_80385768) {
                    n = malloc(0x18);
                    n->unk00 = node->unk00;
                    n->unk08 = node->unk08;
                    n->unk04 = node->unk04;
                    n->u.ratio = node->u.ratio;
                    n->l.next = 0;
                    n->unk10 = 0;
                    p = lbl_80386460;
                    if (p != 0) {
                        Ent *q;
                        while ((q = p->l.next) != 0) {
                            if (p->unk10 == 0) {
                                if (p->unk00 == n->unk00) {
                                    if (p->unk08 == n->unk08) {
                                        if (p->unk04 == n->unk04) {
                                            goto insert_done;
                                        }
                                    }
                                }
                            }
                            p = q;
                        }
                        p->l.next = n;
                    } else {
                        lbl_80386460 = n;
                    }
                insert_done:;
                } else {
                    if (e->l.cb == 0) {
                        r = 0;
                    } else {
                        r = ((u32(*)(Ent *, u32, Desc *)) e->l.cb)(e, e->unk04, (Desc *) node);
                    }
                    if ((u8) r == 0 && e->l.cb != 0) {
                        r = ((u32(*)(Ent *, void *, Desc *)) e->l.cb)(e, 0, (Desc *) node);
                    }
                    f = lbl_8038A918;
                    while (((u8 *) e)[0xC] != 0) {
                        sp.b = e->unk00;
                        sp.a = e->unk00;
                        sp.c = f;
                        ((u8 *) e)[0xC] = 0;
                        sp.tag = 2;
                        if (e->l.cb != 0) {
                            ((void (*)(Ent *, u32, void *)) e->l.cb)(e, e->unk04, &sp);
                        }
                        e->unk04 = e->unk08;
                        sp.tag = 1;
                        if (e->l.cb != 0) {
                            ((void (*)(Ent *, u32, void *)) e->l.cb)(e, e->unk04, &sp);
                        }
                    }
                }
            }
            if (prev != 0) {
                prev->l.next = node->l.next;
                free(node);
                node = prev->l.next;
            } else {
                lbl_80386460 = node->l.next;
                free(node);
                node = lbl_80386460;
            }
        } else if (node != 0) {
            prev = node;
            node = node->l.next;
        }
    }
}
