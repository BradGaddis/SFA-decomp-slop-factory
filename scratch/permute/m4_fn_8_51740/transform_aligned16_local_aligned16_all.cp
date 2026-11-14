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

/* One-shot PMF table fix-up plus a pointer-to-member-function dispatch.
 * On the first call the 18-word block at lbl_8_data_2978+0xC0 is copied to +0xFC
 * (the live PMF table) except the three words at +0x30, which come from
 * lbl_8021C890. The index word selected from self->0x20 picks the 12-byte member
 * pointer; fn_801EF7D0 validates it before __ptmf_scall runs it with (p, 0).
 */

class Base {
public:
    virtual void v();
};

typedef void (Base::*PMF)(u8 *, u32);

typedef struct Blk12 {
    u32 w0, w1, w2, w3, w4, w5, w6, w7, w8, w9, w10, w11;
} Blk12;

typedef struct Blk3 {
    u32 w0, w1, w2;
} Blk3;

extern "C" s8 lbl_8_bss_4C1;
extern "C" u8 lbl_8_data_2978[];
extern "C" u8 lbl_8021C890[];

extern "C" u32 fn_801EF7D0(void *);

extern "C" void fn_8_51740(Base *self)
{
    u8 *data = lbl_8_data_2978;
    u32 *b = (u32 *)lbl_8021C890;
    u8 *p = *(u8 **)((u8 *)self + 0xB8);
    s16 __attribute__((aligned(16))) n;
    u32 __attribute__((aligned(16))) idx;
    PMF __attribute__((aligned(16))) f;

    if (lbl_8_bss_4C1 == 0) {
        *(Blk12 *)(data + 0xFC) = *(Blk12 *)(data + 0xC0);
        *(Blk3 *)(data + 0x138) = *(Blk3 *)(data + 0xF0);
        *(u32 *)(data + 0x12C) = b[0];
        *(u32 *)(data + 0x130) = b[1];
        *(u32 *)(data + 0x134) = b[2];
        lbl_8_bss_4C1 = 1;
    }
    n = *(s32 *)(p + 8);
    idx = *(u32 *)(*(u8 **)(*(u8 **)((u8 *)self + 0x20) + 0x20) + n * 8);
    f = *(PMF *)(data + 0xFC + idx * 0xC);
    if (fn_801EF7D0((void *)((void *)((void *)((void *)((void *)((void *)((void *)(&f)))))))) != 0) {
        (self->*f)(p, 0);
    }
    *(u8 **)((u8 *)self + 0xB8) = p + 0x48;
}
