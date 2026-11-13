#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u8 lbl_802A2E40[];
extern u8 lbl_8029E460[];
extern u8 lbl_80223B40[];
extern u8 lbl_802A6580[];

extern "C" void memset(void *dst, int c, u32 n);

extern "C" void fn_800219F8(u8 *arg0, u32 arg1) {
    s32 t;
    s32 mask;
    u8 *src;
    u8 *oth;
    u8 *dst;
    register s32 i;
    s32 k;
    register s32 cnt;
    u8 v;

    t = (-(s32)lbl_802A2E40[7] | (s32)lbl_802A2E40[7]) >> 31;
    mask = 2 & t;
    memset(lbl_802A6580, 0, 0x1E);
    oth = lbl_8029E460;
    src = lbl_80223B40;
    dst = lbl_802A6580;
    for (i = 10; i != 0; i--) {
        for (k = 0; k < 3; k++) {
            v = src[2];
            if (v & 1) {
                *dst = 1;
            } else if ((mask & v) && ((s8)oth[0x8C] != 0)) {
                *dst = 1;
            }
            dst++;
            src += 14;
            oth++;
        }
        cnt += 2;
    }
}
