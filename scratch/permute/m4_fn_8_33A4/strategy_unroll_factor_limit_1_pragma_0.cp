#pragma ppc_unroll_factor_limit 1
#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

class CObj;
typedef void (CObj::*PMF)(u8 *);

struct V3 { u32 x, y, z; };

struct Self {
    u8 pad0[0xD0];
    u8 *fD0;
    u8 pad1[0x10];
    u8 *fE4;
};

struct Node {
    u8 pad[0x94];
    s32 f94;
};

struct Nest {
    s32 f0;
    u8 f4;
    u8 pad[3];
    u32 vt;
    s32 fC;
    V3 v;
};

struct AlVt;
struct Al;

struct AlVt {
    virtual void a0();
    virtual void *a1(int size);     /* 0xC */
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();              /* 0x28 */
};

struct Al : public AlVt { };

extern "C" u8 lbl_8_data_9F4[];
extern "C" u8 lbl_8_data_A18[];
extern "C" void *fn_8_5039C(void *, s32, s32);

extern "C" s32 fn_8_33A4(Self *self, s32 a, u8 flag, PMF *pmf, u8 *arg)
{
    s32 ok = 0;
    Node *o = (Node *)self->fE4;
    if (a != o->f94) {
        o = (Node *)fn_8_5039C(o, a, 1);
    }
    if (o != 0) {
        (((CObj *)o)->**pmf)(arg);
        ok = 1;
    }
    if (o == 0 || flag != 0) {
        Al *al = (Al *)self->fD0;
        Nest *q;
        if ((q = (Nest *)al->a1(0x1C)) != 0) {
            V3 t = *(V3 *)pmf;
            q->vt = (u32)lbl_8_data_9F4;
            q->f0 = a;
            q->f4 = flag;
            q->vt = (u32)lbl_8_data_A18;
            q->fC = *(s32 *)arg;
            q->v = *(V3 *)&t;
        }
        al->a8();
    }
    return ok;
}
