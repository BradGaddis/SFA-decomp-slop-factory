#include "types.h"

struct Node {
    Node *left;
    Node *right;
    Node *parent;
    u32 key;
    u32 idx;
};

struct Map {
    u8 pad[4];
    Node head;
};

struct Pair {
    u8 pad[0x14];
    u32 f14;
};

extern "C" Node *fn_8_3A2C0(Map *m, u32 *key);
extern "C" void fn_8_3A820(Node **out, Map *m, u32 *key);
extern "C" void fn_8_3B378(Node **out, Map *m, u32 *key);
extern "C" void fn_8_42200(Map *m, Node **p);
extern "C" void fn_8_42C08(Map *m, Node **p, u32 *arr, u32 z);
extern "C" void *fn_801EF850(u32, u32, void *, void *, u32);
extern u8 lbl_8_data_13A4[];
extern u8 lbl_8_data_FF0[];

struct Vt {
    virtual void a00();
    virtual void a01();
    virtual void a02();
    virtual void a03();
    virtual void a04();
    virtual void a05();
    virtual void a06();
    virtual void a07();
    virtual void a08();
    virtual void a09();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void target(void *p);
};

extern "C" void fn_8_28B18(u8 *self, u8 *arg1) {
    Node * volatile it2;
    u32 key;
    Node *it;
    Node *it3;
    Node * volatile it4;
    u32 *arr;
    u8 *kp2;
    Node *it6;
    Node *it5;
    u8 *kp;
    u8 *obj;

    kp = arg1;
    fn_8_3A820(&it, (Map *)(self + 0x150), (u32 *)&kp);
    it2 = it;
    if (it != (Node *)(self + 0x154)) {
        key = *(u32 *)(kp + 0x14);
        if (key != 0) {
            obj = (u8 *)fn_801EF850(
                ((Pair *)fn_8_3A2C0((Map *)(self + 0x150), &key))->f14, 0,
                lbl_8_data_13A4, lbl_8_data_FF0, 0);
            kp2 = kp;
            fn_8_3B378(&it3, (Map *)(obj + 0x2C), (u32 *)&kp2);
            Node *t = it3;
            it4 = it3;
            if (t != (Node *)(obj + 0x30)) {
                arr = *(u32 **)(obj + 0x28);
                arr[t->idx] = 0;
                it5 = t;
                fn_8_42C08((Map *)(obj + 0x2C), &it5, arr, 0);
            }
            ((Vt *)obj)->target((u8 *)it2 + 0x10);
        }
        it6 = it2;
        fn_8_42200((Map *)(self + 0x150), &it6);
    }
}
