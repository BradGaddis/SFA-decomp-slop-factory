#include "types.h"

__declspec(section ".data") extern u8 lbl_8036CE28;

typedef struct {
    u32 w[9];
    u8 _padc[0xc];
} Blk;

void fn_801D5DC8(u8 * __restrict arg0, u32 * __restrict arg1, u32 * __restrict arg2) {
    u8 *self = arg0;
    s32 i;
    u32 *p10 = (u32 *)(&lbl_8036CE28 + 0x10);

    *(Blk *)(&lbl_8036CE28 + 0x58) = *(Blk *)self;
    *(u32 *)(&lbl_8036CE28 + 0x68) = 0;
    *(u32 *)(&lbl_8036CE28 + 0x78) = 0;
    *(u32 *)(&lbl_8036CE28 + 0x50) = (arg1[0] + 0x1F) & ~0x1F;
    *(u32 *)(&lbl_8036CE28 + 0x54) = (arg1[1] + 0x1F) & ~0x1F;
    for (i = 0; i < 16; i++) {
        if (i < *(s32 *)(self + 0x1C)) {
            p10[i] = (arg2[i] + 0x1F) & ~0x1F;
        } else {
            p10[i] = 0;
        }
    }
}
