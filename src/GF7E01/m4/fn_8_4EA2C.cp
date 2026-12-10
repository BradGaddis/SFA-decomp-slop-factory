#include "types.h"

class Mgr {
public:
    virtual void v0();
    virtual void v1();
    virtual u8 *v2(u32 a);
    virtual void v3(u32 a, u8 *b);
    virtual void v4(u8 *a);
    virtual u8 *v5(u8 *a, u8 *b, u8 *c, u32 d, u32 e);
    virtual void v6(u8 *a);
};

struct Node {
    u8 pad00[0x18];
    Node *f18;
    u32 f1C;
    u8 pad20[0x4];
    u32 f24;
    u8 pad28[0x6C];
    s32 f94;
};

extern "C" u8 *fn_801EF850(void *a, s32 b, void *c, void *d, s32 e);
extern "C" u8 lbl_8_data_2760[];
extern "C" u8 lbl_8_data_2774[];

extern "C" void fn_8_4EA2C(u8 *self, u8 *unused, u8 *entry, u8 *obj)
{
    Node *n;
    u32 key;
    u8 *ret;

    ret = (*(Mgr **)(self + 0x10))->v2(*(u32 *)(entry + 4));
    key = *(u32 *)(*(u8 **)(self + 0x20)) +
          *(u32 *)((u8 *)(*(u32 *)(*(u8 **)(self + 0x20) + 0x20)) + 4 +
                   *(u32 *)(entry + 8) * 8);

    n = (Node *)fn_801EF850(ret, 8, lbl_8_data_2774, lbl_8_data_2760, 0);
    if (n != 0 && n->f24 == key && *(s32 *)(entry + 0xC) == n->f94) {
        goto have;
    }
    if (n != 0) {
        (*(Mgr **)(self + 0x10))->v6((u8 *)n);
    }
    n = (Node *)(*(Mgr **)(self + 0x10))->v5(self, *(u8 **)(self + 0x20),
                                            (u8 *)key, *(u32 *)(entry + 0xC), 0);
have:
    *(u8 **)n = entry;
    *(u8 **)((u8 *)n + 4) = obj;
    (*(Mgr **)(self + 0x10))->v3(*(u32 *)(entry + 4), (u8 *)n);
    n->f18 = 0;
    n->f1C = *(u32 *)(self + 0xAC);
    if (*(u32 *)(self + 0xAC) != 0) {
        (*(Node **)(self + 0xAC))->f18 = n;
    }
    *(Node **)(self + 0xAC) = n;
    if (*(u32 *)(self + 0xA8) == 0) {
        *(u32 *)(self + 0xA8) = *(u32 *)(self + 0xAC);
    }
}
