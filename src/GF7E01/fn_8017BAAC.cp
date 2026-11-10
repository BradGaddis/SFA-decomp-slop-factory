#include "types.h"

class CNode {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual u32 v07();
};

typedef struct {
    u8 pad_00[0x8];
    u32 f08;
    u8 pad_0C[0x4];
    u32 f10;
} CObj;

extern "C" u32 lbl_80386AA0;
extern "C" CObj *lbl_80386AA4;

extern "C" CNode *fn_8017C434(u32, u32);

extern "C" void fn_8017BAAC(u32 handle, u32 *out1, u32 *out2) {
    u32 h = handle;
    CObj *mgr;
    CNode *node;

    if (h < 0x10000000U) {
        h += lbl_80386AA0;
    }
    mgr = lbl_80386AA4;
    node = (h >= 0xFFFFFFF0U) ? fn_8017C434(mgr->f10 + 0x90, h) : fn_8017C434(mgr->f08 + 0x90, h);
    if (node == 0) {
        node = (CNode *) (void *) ((u8 *) mgr + 0x14);
    }
    if (node->v07() != 0) {
        if (out1 != 0) {
            *out1 = 0;
        }
        if (out2 != 0) {
            *out2 = 0;
        }
    } else {
        if (out1 != 0) {
            *out1 = *(u32 *) (void *) ((u32) node + 0x1C);
        }
        if (out2 != 0) {
            if (((CNode *) (void *) *(u32 *) (void *) ((u32) node + 0x24))->v07() == 0) {
                *out2 = *(u32 *) (void *) (*(u32 *) (void *) ((u32) node + 0x24) + 0x1C);
            }
        }
    }
}
