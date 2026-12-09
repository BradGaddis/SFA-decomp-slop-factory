#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" u32 fn_8017C434(void *, u32);
extern "C" void fn_8017E4A4(u32, u32);
extern "C" void fn_8017EEEC(void *, u32);
extern "C" void fn_8017CA10(u32, void *);

class CUnit {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual u32 v7();
};

class CNode {
public:
    CNode *next;
    CNode *prev;
    u8 data[0x18];
    s16 f20;
    s16 f22;
    s16 f24;
};

#define NODE(x) ((CNode *)(void *)(x))

extern "C" u32 fn_8017E1E0(u32 argA, u32 argB) {
    u32 arg1 = argB;
    u32 arg0 = argA;
    u8 *p;
    CNode *nx;
    u32 t;
    CNode *n;
    CNode *x;
    CNode *h;
    CNode *end;
    CNode *volatile svA;
    CNode *volatile itA;
    CNode *volatile svB;
    CNode *volatile itB;

    if (arg1 >= 0xFFFFFFF0U) {
        t = fn_8017C434(M2C_FIELD(arg0, u8 **, 0x10) + 0x90, argB);
        p = (u8 *) t;
    } else {
        t = fn_8017C434(M2C_FIELD(arg0, u8 **, 0x8) + 0x90, argB);
        p = (u8 *) t;
    }
    if ((u32) p == 0) {
        p = (u8 *) arg0 + 0x14;
    }
    if (((CUnit *) p)->v7() != 0U) {
        return 0U;
    }
    M2C_FIELD(p, s16 *, 0x20) = (s16) (M2C_FIELD(p, s16 *, 0x20) - 1);
    if (M2C_FIELD(p, s16 *, 0x20) < 0) {
        M2C_FIELD(p, s16 *, 0x20) = 0;
    }
    if (M2C_FIELD(p, s16 *, 0x20) != 0) {
        return 1U;
    }
    if (M2C_FIELD(p, u32 *, 0x1C) != 0U) {
        fn_8017CA10(M2C_FIELD(arg0, u32 *, 0x4), (void *) p);
    }
    n = M2C_FIELD(p, CNode **, 0x24);
    if (((CUnit *) n)->v7() == 0U) {
        ((CUnit *) p)->v6();
        if ((n->f24 == 0) && (n->f20 == 0)) {
            fn_8017E4A4(arg0, M2C_FIELD(n, u32 *, 0x18));
        }
    }
    if (arg1 >= 0xFFFFFFF0U) {
        p = M2C_FIELD(arg0, u8 **, 0x10);
        t = fn_8017C434(p + 0x90, arg1);
        if (t != 0) {
            end = NODE(p + 0x44);
            for (itA = M2C_FIELD(p, CNode **, 0x44); itA != end; itA = itA->next) {
                if ((u8 *) itA + 8 == (u8 *) t) {
                    x = itA;
                    svA = x;
                    nx = x->next;
                    if (M2C_FIELD(p, u32 *, 0x88) != 0U) {
                        x->prev->next = nx;
                        x->next->prev = x->prev;
                        h = M2C_FIELD(p, CNode **, 0x4);
                        x->next = h;
                        x->prev = h->prev;
                        h->prev->next = x;
                        h->prev = x;
                        M2C_FIELD(p, u32 *, 0x88) = (u32) (M2C_FIELD(p, u32 *, 0x88) - 1);
                    }
                    fn_8017EEEC((void *) (p + 0x90), arg1);
                    break;
                }
            }
        }
    } else {
        p = M2C_FIELD(arg0, u8 **, 0x8);
        t = fn_8017C434(p + 0x90, arg1);
        if (t != 0) {
            end = NODE(p + 0x44);
            for (itB = M2C_FIELD(p, CNode **, 0x44); itB != end; itB = itB->next) {
                if ((u8 *) itB + 8 == (u8 *) t) {
                    x = itB;
                    svB = x;
                    nx = x->next;
                    if (M2C_FIELD(p, u32 *, 0x88) != 0U) {
                        x->prev->next = nx;
                        x->next->prev = x->prev;
                        h = M2C_FIELD(p, CNode **, 0x4);
                        x->next = h;
                        x->prev = h->prev;
                        h->prev->next = x;
                        h->prev = x;
                        M2C_FIELD(p, u32 *, 0x88) = (u32) (M2C_FIELD(p, u32 *, 0x88) - 1);
                    }
                    fn_8017EEEC((void *) (p + 0x90), arg1);
                    break;
                }
            }
        }
    }
    return 1U;
}
