#define fn_8001B098__FP3Obj fn_8001B098
#include "types.h"

extern "C" void fn_8003CE84(u32 a, u32 b);
extern "C" void fn_8003CFD0(u32 a, u32 b);
extern "C" void fn_80133E58(u32 a);
extern "C" void fn_80160030(u32 a);

typedef struct Ent {
    u32 f0;              // 0x00
    u32 f4;              // 0x04
    u32 f8;              // 0x08
    u32 fC;              // 0x0C
} Ent;

__declspec(section ".data") extern Ent lbl_8029E220[10];
__declspec(section ".data") extern u32 lbl_802B2900[];

typedef struct Cb Cb;
struct Cb {
    u8 pad[0x38];
    void (*fn)(Cb *self);    // 0x38
};

typedef struct Obj {
    u8 pad0[0x38];
    Cb *cb;              // 0x38
    u32 f3C;             // 0x3C
    u32 *f40;            // 0x40
    u32 f44;             // 0x44
    u8 pad48[4];
    s32 f4C;             // 0x4C
} Obj;

void fn_8001B098(Obj *p) {
    u32 i;

    if (p->cb == 0) {
        return;
    }
    if (p->f4C == 2) {
        if (*p->f40 == p->f44) {
            fn_8003CE84((u32) (void *) &lbl_802B2900, (u32) p->f40);
            fn_8003CFD0((u32) &lbl_802B2900, (u32) p->f40);
        }
    }
    p->cb->fn(p->cb);
    fn_80133E58((u32) p->cb);
    fn_80160030(p->f3C);
    if (p->f4C != 1) {
        fn_80160030((u32) p->cb);
        for (i = 0; i < 10; i++) {
            if (lbl_8029E220[i].f4 == (u32) p->cb) {
                lbl_8029E220[i].f4 = 0;
                break;
            }
        }
    }
}
