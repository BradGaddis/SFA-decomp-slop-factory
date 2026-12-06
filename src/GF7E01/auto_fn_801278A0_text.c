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

u32 fn_801278A0(void *arg) {
    Ent *e;
    Ent *n;
    Ent *p;
    f32 f;
    u32 r;
    Desc sp;
    Desc ie;

    e = fn_80127C90(arg);
    ((u8 *) e)[0xC] = 0;
    e->unk04 = 0;
    e->unk08 = 0;
    sp.unk00 = 1;
    sp.unk04 = e->unk00;
    sp.unk08 = e->unk00;
    sp.unk0C = lbl_8038A918;
    e = fn_80127C90((void *) e->unk00);
    if (e != 0) {
        if (sp.unk0C > lbl_80385768) {
            n = malloc(0x18);
            n->unk00 = sp.unk00;
            n->unk08 = sp.unk08;
            n->unk04 = sp.unk04;
            n->u.ratio = sp.unk0C;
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
                r = ((u32(*)(Ent *, u32, Desc *)) e->l.cb)(e, e->unk04, &sp);
            }
            if ((u8) r == 0 && e->l.cb != 0) {
                r = ((u32(*)(Ent *, void *, Desc *)) e->l.cb)(e, 0, &sp);
            }
            f = lbl_8038A918;
            while (((u8 *) e)[0xC] != 0) {
                ie.unk08 = e->unk00;
                ie.unk04 = e->unk00;
                ie.unk0C = f;
                ((u8 *) e)[0xC] = 0;
                ie.unk00 = 2;
                if (e->l.cb != 0) {
                    ((void (*)(Ent *, u32, void *)) e->l.cb)(e, e->unk04, &ie);
                }
                e->unk04 = e->unk08;
                ie.unk00 = 1;
                if (e->l.cb != 0) {
                    ((void (*)(Ent *, u32, void *)) e->l.cb)(e, e->unk04, &ie);
                }
            }
        }
    }
    return (u32) e;
}
