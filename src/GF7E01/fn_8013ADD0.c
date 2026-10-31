#include "types.h"

extern const f32 lbl_8038A978;
extern const f32 lbl_8038A97C;

void fn_8013ADD0(register f32 *m, register f32 xT, register f32 yT,
                 register f32 zT) {
    register f32 c0 = lbl_8038A97C;
    register f32 c1 = lbl_8038A978;

    asm {
        stfs xT, 12(m)
        stfs yT, 28(m)
        psq_st c0, 4(m), 0, 0
        psq_st c0, 32(m), 0, 0
        stfs c0, 16(m)
        stfs c1, 20(m)
        stfs c0, 24(m)
        stfs c1, 40(m)
        stfs zT, 44(m)
        stfs c1, 0(m)
    }
}
