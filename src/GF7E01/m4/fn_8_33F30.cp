#include "types.h"

extern "C" void *fn_8_4AB4(u32 size);
extern "C" s32 fn_8_2BB0(void *a, s32 b, void *c);
extern "C" s32 fn_8_2B54(void *a, s32 b);
extern "C" void *fn_8_3B644(void *a, char *b, void *c);
extern "C" void fn_8_420C0(void *a, void *b, void *c);
extern "C" void fn_8_39BB0(void *a, s32 b);
extern "C" void fn_8_7634(void *out, void *v);

extern "C" u8 lbl_8_data_128C[];
extern "C" u8 lbl_8_data_1334[];
extern "C" u8 lbl_8_data_1D68[];
extern "C" u8 lbl_8_rodata_4F8[];

typedef struct D {
    u8 pad[0x94];
    s32 f94;
} D;

typedef struct P8 {
    void *a;
    u8 b;
} P8;

typedef struct Key {
    void *owner;
    s32 idx;
    void *a;
    void *b;
} Key;

typedef struct N N;
struct N {
    void *vt;
    u32 f4;
    u8 f8;
    u8 pad[3];
    Key key;
    u32 f1C;
    u32 f20;
    u32 f24;
};

class Cmd {
public:
    virtual ~Cmd();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual void c6();
    virtual void c7();
    virtual D *c10();
};

typedef struct Arg {
    u8 pad0[0x28];
    void *f28;
    Cmd *f2C;
    u8 pad1[8];
    u32 f38;
} Arg;

extern "C" void fn_8_33F30(void *out, Arg *arg1)
{
    D *d = arg1->f2C->c10();
    N *n;

    if (d->f94 == -1) {
        n = (N *)fn_8_4AB4(0x28);
        if (n != NULL) {
            u8 sp8[4];
            P8 p;
            volatile P8 q;
            Key key;
            u8 sp1C[0xc];
            Key *kp = &key;
            void *m;

            kp->owner = arg1->f28;
            kp->a = 0;
            kp->b = 0;
            kp->idx = fn_8_2BB0(*(void **)((u8 *)kp->owner + 4), 7, lbl_8_rodata_4F8);
            if (kp->idx == -1) {
                fn_8_3B644(sp1C, (char *)lbl_8_rodata_4F8, sp8);
                m = (u8 *)kp->owner + 8;
                fn_8_420C0(&p, m, sp1C);
                { u8 *x = (u8 *)p.a + 0xC;
                q.a = p.a;
                q.b = p.b;
                kp->a = m;
                kp->b = x; }
                fn_8_39BB0(sp1C, -1);
            }
            n->vt = lbl_8_data_1334;
            n->vt = lbl_8_data_128C;
            n->f4 = 0;
            n->vt = lbl_8_data_1D68;
            n->f8 = 0;
            n->key = key;
            n->f1C = 0;
            n->f20 = 0;
            n->f24 = 0;
            n->f20 = 0;
        }
        fn_8_7634(out, n);
    } else {
        n = (N *)fn_8_4AB4(0x28);
        if (n != NULL) {
            s32 idx = fn_8_2B54((void *)arg1->f38, d->f94);
            { void *own = arg1->f28;
            n->vt = lbl_8_data_1334;
            n->vt = lbl_8_data_128C;
            n->f4 = 0;
            n->vt = lbl_8_data_1D68;
            n->f8 = 0;
            n->key.owner = own; }
            n->key.idx = idx;
            n->key.a = 0;
            n->key.b = 0;
            n->f1C = 0;
            n->f20 = 0;
            n->f24 = 0;
            n->f20 = 0;
        }
        fn_8_7634(out, n);
    }
}
