#include "types.h"

typedef f32 Mtx[3][4];

extern f32 lbl_8038A97C;
extern f32 lbl_8038A978;

void PSMTXIdentity(register Mtx m) {
    register f32 c_zero = lbl_8038A97C;
    register f32 c_one = lbl_8038A978;
    register f32 c_01;
    register f32 c_10;

    asm {
        psq_st c_zero, 8(m), 0, 0
        ps_merge01 c_01, c_zero, c_one
        psq_st c_zero, 24(m), 0, 0
        ps_merge10 c_10, c_one, c_zero
        psq_st c_zero, 32(m), 0, 0
        psq_st c_01, 16(m), 0, 0
        psq_st c_10, 0(m), 0, 0
        psq_st c_10, 40(m), 0, 0
    }
}
