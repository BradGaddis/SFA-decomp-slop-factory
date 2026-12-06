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
extern Ent *fn_80127C90(void *key);

u32 fn_80127A98(Desc *arg) {
    Ent *e;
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

    e = fn_80127C90((void *) arg->unk08);
    if (e != 0) {
        if (arg->unk0C > lbl_80385768) {
            n = malloc(0x18);
            n->unk00 = arg->unk00;
            n->unk08 = arg->unk08;
            n->unk04 = arg->unk04;
            n->u.ratio = arg->unk0C;
            n->l.next = 0;
            n->unk10 = 0;
            p = lbl_80386460;
            while (p) {
                Ent *q = p->l.next;
                if (q == 0) {
                    p->l.next = n;
                    return (u32) n;
                }
                if (p->unk10 == 0) {
                    if (p->unk00 == n->unk00) {
                        if (p->unk08 == n->unk08) {
                            if (p->unk04 == n->unk04) {
                                return (u32) n;
                            }
                        }
                    }
                }
                p = q;
            }
            lbl_80386460 = n;
            return (u32) n;
        }
        if (e->l.cb == 0) {
            r = 0;
        } else {
            r = ((u32(*)(Ent *, u32, Desc *)) e->l.cb)(e, e->unk04, arg);
        }
        if ((u8) r == 0 && e->l.cb != 0) {
            r = ((u32(*)(Ent *, void *, Desc *)) e->l.cb)(e, 0, arg);
        }
        f = lbl_8038A918;
        while (((u8 *) e)[0xC] != 0) {
            sp.a = e->unk00;
            sp.b = e->unk00;
            sp.c = f;
            ((u8 *) e)[0xC] = 0;
            sp.tag = 2;
            if (e->l.cb != 0) {
                ((void (*)(Ent *, u32, void *)) e->l.cb)(e, e->unk04, &sp);
            }
            e->unk04 = e->unk08;
            sp.tag = 1;
            if (e->l.cb != 0) {
                e = (Ent *) ((u32(*)(Ent *, void *)) e->l.cb)(e, &sp);
            }
        }
    }
    return (u32) e;
}
