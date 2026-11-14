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

/* One-shot PMF table fix-up plus a pointer-to-member-function dispatch.
 * On the first call the 18-word block at lbl_8_data_2978+0x00 is copied to
 * +0x48 (the live PMF table), four 12-byte slots at +0x90..+0xBC are filled
 * from lbl_8021C890, then the index word at *(*self).f_0B8 selects the 12-byte
 * member pointer and __ptmf_scall runs it.
 */

class Base {
public:
    virtual void v();
};

typedef void (Base::*PMF)();

typedef struct PmfBlk {
    u32 w0, w1, w2, w3, w4, w5, w6, w7, w8;
    u32 w9, w10, w11, w12, w13, w14, w15, w16, w17;
} PmfBlk;

typedef struct Blk3 {
    u32 w0, w1, w2;
} Blk3;

typedef struct Self {
    u8 pad_000[0x20];
    u8 **f_020;
    u8 pad_024[0x4];
    u8 *f_028;
    u8 pad_02C[0x6F];
    u8 f_09B;
    u8 pad_09C[0x4];
    s32 f_0A0;
    u8 pad_0A4[0x14];
    u8 *f_0B8;
    u8 pad_0BC[0x38];
    s32 f_0F4;
    s32 f_0F8;
    u8 pad_0FC[0x14];
    u8 *f_110;
} Self;

extern "C" s8 lbl_8_bss_4C0;
extern "C" u8 lbl_8_data_2978[];
extern "C" u8 lbl_8021C890[];
extern "C" s32 fn_801EF7D0(void *);

extern "C" void fn_8_51F58(Self *self, s32 a1, s32 a2) {
    u8 *data = lbl_8_data_2978;
    u8 *dst;
    s32 n;
    s32 i;
    Blk3 *slot;
    PMF *pmf;
    u8 *obj;

    if (self->f_09B != 0) {
        self->f_0F4 = a1;
        self->f_0F8 = a2;
        n = *(s32 *) (self->f_028 + self->f_0A0 * 8 + 4);
        dst = data + 0x48;
        self->f_0B8 = (u8 *) ((u32) *self->f_020 + *(u32 *) (self->f_028 + self->f_0A0 * 8));
        for (i = 0; i < n; i++) {
            if (lbl_8_bss_4C0 == 0) {
                *(PmfBlk *) dst = *(PmfBlk *) (data + 0x00);
                slot = (Blk3 *) (dst + 0x48);
                slot[0] = *(Blk3 *) lbl_8021C890;
                slot[1] = *(Blk3 *) lbl_8021C890;
                slot[2] = *(Blk3 *) lbl_8021C890;
                slot[3] = *(Blk3 *) lbl_8021C890;
                lbl_8_bss_4C0 = 1;
            }
            pmf = &((PMF *) dst)[*(u32 *) self->f_0B8];
            if (fn_801EF7D0((void *)((void *)((void *)((void *)((void *)((void *)((void *)(pmf)))))))) != 0) {
                (((Base *) self)->**pmf)();
            }
        }
        obj = self->f_110;
        if (obj != 0) {
            (*(void (**) ()) (*(u8 **) obj + 0x10))();
        }
    }
}
