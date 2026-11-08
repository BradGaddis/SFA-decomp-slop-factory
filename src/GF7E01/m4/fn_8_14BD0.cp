#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

extern "C" void fn_801F75F0(const char *fmt, ...);
extern "C" u32 lbl_8_bss_10[];
extern "C" s32 lbl_8_bss_14;
extern "C" u32 lbl_8_bss_18[];
extern "C" u32 lbl_8_bss_1C[];
extern "C" u32 lbl_8_bss_24[];
extern "C" void *lbl_8_bss_28[];
extern "C" void *lbl_8_bss_2C;
extern "C" u32 lbl_8_bss_30[];
extern "C" u32 lbl_8_bss_34;
extern "C" char lbl_8_rodata_304[];
extern "C" char lbl_8_rodata_330[];
extern "C" char lbl_8_rodata_364[];

extern "C" u8 lbl_8_data_128C[];
extern "C" u8 lbl_8_data_1334[];
extern "C" u8 lbl_8_data_1BD8[];
extern "C" u8 lbl_8_data_13A4[];
extern "C" u8 lbl_8_data_FF0[];

extern "C" void *fn_8_4AB4(u32 size);
extern "C" void fn_8_7634(void *out, void *v);
extern "C" void *fn_801EF850(void *a, s32 b, void *c, void *d, s32 e);
extern "C" u8 *fn_8_3A2C0(void *map, void *key);

static inline void lwfree(void *ptr)
{
    Blk *b;
    u32 idx;
    u32 size;
    u32 end;
    u32 limit;
    if (ptr == NULL) {
        return;
    }
    b = (Blk *)((u8 *)ptr - 16);
    if (((u32)b & 0xf) != 0) {
        fn_801F75F0(lbl_8_rodata_304, ptr);
        return;
    }
    if (b->pool != 0) {
        fn_801F75F0(lbl_8_rodata_330, b->pool, 0);
        return;
    }
    end = lbl_8_bss_10[0] + lbl_8_bss_14;
    if ((u32)ptr < lbl_8_bss_10[0] || (u32)ptr >= end) {
        fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10[0], ptr, end);
        return;
    }
    if (b->next != NULL) {
        b->next->prev = b->prev;
    }
    if (b->prev != NULL) {
        b->prev->next = b->next;
    }
    if ((Blk *)lbl_8_bss_2C == b) {
        lbl_8_bss_2C = b->prev;
    }
    limit = lbl_8_bss_34;
    idx = b->idx;
    size = (1u << (b->idx + lbl_8_bss_30[0] + 1)) + 16;
    if (idx >= limit) {
        size = ((idx + 0xf) & ~0xfu) + 16;
    }
    if ((Blk *)lbl_8_bss_18[0] == (Blk *)((u8 *)b + size)) {
        lbl_8_bss_18[0] = (u32)b;
        lbl_8_bss_1C[0] += size;
        return;
    }
    if (idx >= limit) {
        if (lbl_8_bss_28[0] != NULL) {
            ((Blk *)lbl_8_bss_28[0])->next = b;
        }
        b->next = (Blk *)NULL;
        b->prev = (Blk *)lbl_8_bss_28[0];
        lbl_8_bss_28[0] = b;
    } else {
        b->prev = ((Blk **)lbl_8_bss_24[0])[b->idx];
        ((Blk **)lbl_8_bss_24[0])[b->idx] = b;
    }
}

class Sp;

struct Big {
    u8 pad[0x14];
    s32 f14;
};

class Cmd {
public:
    virtual ~Cmd();
    virtual void c01();
    virtual void c02();
    virtual void c03();
    virtual void c04();
    virtual void c05();
    virtual void c06();
    virtual void c07();
    virtual Big *c08();
    virtual void c09();
    virtual void c10();
    virtual void c11();
    virtual Sp c12(void *a);
};

struct Key { s32 a; s32 pad0; s32 b; s32 pad1; };

class Sp {
public:
    Cmd *obj;
    u32 *ctrl;
    Sp() { }
    Sp(const Sp &o) { obj = o.obj; ctrl = o.ctrl; if (ctrl != 0) { *ctrl += 1; } }
    Sp &operator=(const Sp &o)
    {
        if (this != &o) {
            if (ctrl != 0) {
                if ((*ctrl -= 1) == 0) {
                    lwfree(ctrl);
                    Cmd *t = obj;
                    delete t;
                }
                ctrl = 0;
                obj = 0;
            }
            obj = o.obj;
            ctrl = o.ctrl;
            if (ctrl != 0) {
                *ctrl += 1;
            }
        }
        return *this;
    }
};

static inline void sp_release(Sp *p)
{
    Cmd *o;
    if (p->ctrl != 0) {
        if ((*p->ctrl -= 1) == 0) {
            lwfree(p->ctrl);
            o = p->obj;
            delete o;
        }
        p->ctrl = 0;
        p->obj = 0;
    }
}

static inline void sp_copy(Sp *d, const Sp *s)
{
    d->obj = s->obj;
    d->ctrl = s->ctrl;
    if (d->ctrl != 0) {
        *d->ctrl += 1;
    }
}

struct Node {
    Node *next;
    Node *prev;
    Sp sp;
};

struct ListHead {
    Node *next;
    Node *prev;
};

class Self {
public:
    u8 pad0[0x18];
    Key keys[6];
    u8 pad1[0xF4 - 0x78];
    Sp spF4;
    Cmd *fFC;
    u8 gap100[4];
    Sp sp104;
    Sp sp10C;
    u8 pad2[0x148 - 0x114];
    ListHead list;
    u8 map[8];
};

struct Res { s32 f0; s32 f4; s32 f8; s32 fC; };

template <int I>
static inline bool keymatch(s32 A, Self *self, Res *r)
{
    if (A != -1 && self->keys[I].a != -1) {
        return A == self->keys[I].a;
    }
    if (A != -1 && self->keys[I].a == -1) {
        return false;
    }
    if (A == -1 && self->keys[I].a != -1) {
        return false;
    }
    return r->fC == self->keys[I].b;
}

extern "C" void fn_8_14BD0(Sp *out, Self *self, Res *res)
{
    s32 A = res->f4;

    if (A != -1) {
        if (keymatch<0>(A, self, res)) {
            sp_copy(out, &self->list.next->sp);
            return;
        }
        else if (keymatch<1>(A, self, res)) {
            sp_copy(out, &self->sp10C);
            return;
        }
        else if (keymatch<2>(A, self, res) || keymatch<3>(A, self, res)) {
            sp_copy(out, &self->sp104);
            return;
        }
        else if (keymatch<4>(A, self, res)) {
            Cmd *t = (Cmd *)fn_801EF850(self->sp10C.obj, 0, lbl_8_data_13A4, lbl_8_data_FF0, 0);
            u32 key = t->c08()->f14;
            if (key != 0) {
                sp_copy(out, (Sp *)(fn_8_3A2C0(self->map, &key) + 0x14));
                return;
            }
            sp_copy(out, &self->sp104);
            return;
        }
        else if (keymatch<5>(A, self, res)) {
            sp_copy(out, &self->spF4);
            return;
        }
    }

    {
        Sp A2;
        fn_8_7634(&A2, 0);

        {
            const Sp &t = self->fFC->c12(res);
            A2 = t;
            sp_release((Sp *)&t);
        }
        if (A2.obj != 0) {
            sp_copy(out, &A2);
            sp_release(&A2);
            return;
        }
        {
            const Sp &t = self->sp10C.obj->c12(res);
            A2 = t;
            sp_release((Sp *)&t);
        }
        if (A2.obj != 0) {
            sp_copy(out, &A2);
            sp_release(&A2);
            return;
        }
        Node *n;
        for (n = self->list.prev; n != (Node *)&self->list; n = n->prev) {
            const Sp &t = n->sp.obj->c12(res);
            A2 = t;
            sp_release((Sp *)&t);
            if (A2.obj != 0) {
                sp_copy(out, &A2);
                sp_release(&A2);
                return;
            }
        }
        {
            const Sp &t = self->spF4.obj->c12(res);
            A2 = t;
            sp_release((Sp *)&t);
        }
        if (A2.obj != 0) {
            sp_copy(out, &A2);
            sp_release(&A2);
            return;
        }

        Cmd *nn = (Cmd *)fn_8_4AB4(8);
        if (nn != 0) {
            *(void **)nn = (void *)lbl_8_data_1334;
            *(void **)nn = (void *)lbl_8_data_128C;
            *(s32 *)((u8 *)nn + 4) = 0;
            *(void **)nn = (void *)lbl_8_data_1BD8;
        }
        fn_8_7634(out, nn);
        sp_release(&A2);
    }
}
