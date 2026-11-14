#include "types.h"

__declspec(section ".data") extern u8 lbl_8036CE28;

typedef struct {
    u32 __attribute__((aligned(16))) w[13];
} Blk;

void fn_801D5DC8(u8 *arg0, u32 *arg1, u32 *arg2) {
    s32 __attribute__((aligned(16))) i;
    u32 *p10 = (u32 *)(&lbl_8036CE28 + 0x10);

    *(Blk *)(&lbl_8036CE28 + 0x58) = *(Blk *)arg0;
    *(u32 *)(&lbl_8036CE28 + 0x68) = 0;
    *(u32 *)(&lbl_8036CE28 + 0x78) = 0;
    *(u32 *)(&lbl_8036CE28 + 0x50) = (arg1[0] + 0x1F) & ~0x1F;
    *(u32 *)(&lbl_8036CE28 + 0x54) = (arg1[1] + 0x1F) & ~0x1F;
    for (i = 0; i < 16; i++) {
        if (i < *(s32 *)(arg0 + 0x1C)) {
            p10[i] = (arg2[i] + 0x1F) & ~0x1F;
        } else {
            p10[i] = 0;
        }
    }
}
