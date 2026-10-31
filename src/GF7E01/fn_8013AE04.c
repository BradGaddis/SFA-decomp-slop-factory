#include "types.h"
typedef f32 Mtx[3][4];
extern f32 lbl_8038A97C;
void fn_8013AE04(register Mtx m, register f32 xS, register f32 yS, register f32 zS) {
    register f32 c0 = lbl_8038A97C;
    asm {
        stfs xS, 0(m)
        psq_st c0, 4(m), 0, 0
        psq_st c0, 12(m), 0, 0
        stfs yS, 20(m)
        psq_st c0, 24(m), 0, 0
        psq_st c0, 32(m), 0, 0
        stfs zS, 40(m)
        stfs c0, 44(m)
    }
}
