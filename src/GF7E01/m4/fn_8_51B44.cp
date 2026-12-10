#include "types.h"

class Base {
public:
    virtual void v();
};

typedef void (Base::*PMF)(u8 *, u8 *);

typedef struct Blk12 {
    u32 w0, w1, w2, w3, w4, w5, w6, w7, w8, w9, w10, w11;
} Blk12;

typedef struct Blk3 {
    u32 w0, w1, w2;
} Blk3;

extern "C" s8 lbl_8_bss_4C1;
extern "C" u8 lbl_8_data_2978[];
extern "C" u8 lbl_8021C890[];

extern "C" s32 fn_801EF7D0(PMF *p);

extern "C" void fn_8_51B44(Base *self) {
    u8 *data = lbl_8_data_2978;
    u32 *b = (u32 *)lbl_8021C890;
    u8 *node = *(u8 **)((u8 *)self + 0xB8);
    u8 *p = *(u8 **)((u8 *)self + 0x20);
    u8 *a = *(u8 **)(p) + *(s32 *)(node + 4);
    s16 n;
    u32 idx;
    PMF f;

    if (lbl_8_bss_4C1 == 0) {
        *(Blk12 *)(data + 0xFC) = *(Blk12 *)(data + 0xC0);
        *(Blk3 *)(data + 0x138) = *(Blk3 *)(data + 0xF0);
        *(u32 *)(data + 0x12C) = b[0];
        *(u32 *)(data + 0x130) = b[1];
        *(u32 *)(data + 0x134) = b[2];
        lbl_8_bss_4C1 = 1;
    }
    n = *(s32 *)(node + 8);
    idx = *(u32 *)(*(u8 **)(p + 0x20) + n * 8);
    f = *(PMF *)(data + 0xFC + idx * 0xC);
    if (fn_801EF7D0(&f) != 0) {
        (self->*f)(a, node);
    }
    *(u8 **)((u8 *)self + 0xB8) = node + 0x24;
}
