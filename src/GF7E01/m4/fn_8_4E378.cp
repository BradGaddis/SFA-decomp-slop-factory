#include "types.h"

/* One-shot PMF table fix-up plus a pointer-to-member-function dispatch.
 * On the first call the 18-word block at lbl_8_data_2638+0x264 is copied to
 * +0x2AC (the live PMF table), then the index word at *a selects the 12-byte
 * member pointer and __ptmf_scall runs it with (a, lbl_8_data_2638).
 * Retail builds the destination base `lbl_8_data_2638+0x2AC` in its own
 * register for the tail of the copy, which is what reg_subobj materialises.
 */

class Base {
public:
    virtual void v();
};

typedef void (Base::*PMF)(u8 *, u8 *);

typedef struct PmfBlk {
    u32 w0, w1, w2, w3, w4, w5, w6, w7, w8;
    u32 w9, w10, w11, w12, w13, w14, w15, w16, w17;
} PmfBlk;

extern s8 lbl_8_bss_4BB;
extern u8 lbl_8_data_2638[];

extern "C" void fn_8_4E378(Base *self, u8 *a)
{
    u8 *data = lbl_8_data_2638;

    if (lbl_8_bss_4BB == 0) {
        *(PmfBlk *)(data + 0x2AC) = *(PmfBlk *)(data + 0x264);
        lbl_8_bss_4BB = 1;
    }
    PMF *tab = (PMF *)(data + 0x2AC);
    (self->*tab[*(u32 *)a])(a, data);
}
