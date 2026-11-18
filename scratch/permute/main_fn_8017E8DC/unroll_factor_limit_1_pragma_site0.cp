#pragma ppc_unroll_factor_limit 1
#include "types.h"












#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct Node Node;

struct Node {
    Node *next;
    Node *prev;
};

class CUnit {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual u32 f7();
};

extern "C" u32 fn_8017C340(void *, u32);
extern "C" void fn_8017EC40(void *, u32);

extern "C" u32 fn_8017E8DC(u8 *arg0, u32 arg1) {
    u8 *p;
    Node *n;
    u8 *t;
    Node *head;
    u8 *o;
    Node *l;

    t = (u8 *)fn_8017C340((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((u8 *)*(u32 *)(arg0 + 0xC) + 0x70))))))))))),arg1);
    p = t;
    if (t == NULL) {
        p = arg0 + 0x4C;
    }
    if (((CUnit *)p)->f7() != 0) {
        return 0;
    }
    *(s16 *)(p + 0x20) -= 1;
    if (*(s16 *)(p + 0x20) < 0) {
        *(s16 *)(p + 0x20) = 0;
    }
    if (*(s16 *)(p + 0x20) != 0) {
        return 1;
    }
    if (*(s16 *)(p + 0x24) == 0) {
        o = (u8 *)*(u32 *)(arg0 + 0xC);
        t = (u8 *)fn_8017C340(o + 0x70, arg1);
        if (t != 0) {
            head = (Node *)(o + 0x34);
            for (n = head->next; n != head; n = n->next) {
                if ((u32)n + 8 == (u32)t) {
                    if (*(u32 *)(o + 0x68) != 0) {
                        l = (Node *)*(u32 *)(o + 4);
                        n->prev->next = n->next;
                        n->next->prev = n->prev;
                        if (n->next->prev) n->next = l;
                        n->prev = l->prev;
                        l->prev->next = n;
                        l->prev = n;
                        *(u32 *)(o + 0x68) -= 1;
                    }
                    fn_8017EC40(o + 0x70, arg1);
                    break;
                }
            }
        }
    }
    return 1;
}
