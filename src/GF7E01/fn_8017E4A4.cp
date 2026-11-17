#include "types.h"

extern "C" void *fn_8017C340(void *, u32);
extern "C" void fn_8017CA10(u32, void *);
extern "C" void fn_8017EC40(void *, u32);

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

struct Node {
    struct Node *next;
    struct Node *prev;
};

extern "C" u32 fn_8017E4A4(u32 arg0, u32 arg1) {
    u8 *p;
    u8 *temp_r3;
    u8 *phi_r30;
    u8 *temp_r3_2;
    Node *volatile sp8;

    temp_r3 = (u8 *)fn_8017C340(*(u8 **)(arg0 + 0xC) + 0x70, arg1);
    phi_r30 = temp_r3;
    if (temp_r3 == NULL) {
        phi_r30 = (u8 *)(arg0 + 0x4C);
    }
    if (((CUnit *)phi_r30)->v7() != 0U) {
        return 0U;
    }
    *(s16 *)(phi_r30 + 0x20) = *(s16 *)(phi_r30 + 0x20) - 1;
    if (*(s16 *)(phi_r30 + 0x20) < 0) {
        *(s16 *)(phi_r30 + 0x20) = 0;
    }
    if (*(s16 *)(phi_r30 + 0x20) != 0) {
        return 1U;
    }
    if (*(u32 *)(phi_r30 + 0x1C) != 0U) {
        fn_8017CA10(*(u32 *)(arg0 + 4), phi_r30);
    }
    if (*(s16 *)(phi_r30 + 0x24) == 0) {
        p = *(u8 **)(arg0 + 0xC);
        temp_r3_2 = (u8 *)fn_8017C340(p + 0x70, arg1);
        if (temp_r3_2 != NULL) {
            sp8 = *(Node *volatile *)(p + 0x34);
            for (; sp8 != (Node *)(p + 0x34); sp8 = sp8->next) {
                if ((u8 *)sp8 + 8 == temp_r3_2) {
                    if (*(u32 *)(p + 0x68) != 0U) {
                        Node *n = sp8;
                        Node *list = *(Node **)(p + 4);
                        n->prev->next = n->next;
                        n->next->prev = n->prev;
                        n->next = list;
                        n->prev = list->prev;
                        list->prev->next = n;
                        list->prev = n;
                        *(u32 *)(p + 0x68) = *(u32 *)(p + 0x68) - 1;
                    }
                    fn_8017EC40(p + 0x70, arg1);
                    break;
                }
            }
        }
    }
    return 1U;
}