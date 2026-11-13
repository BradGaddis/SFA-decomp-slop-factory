#include "types.h"


u32 fn_8016F1AC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u32 temp_ctr;
    u32 phi_r6;
    u32 phi_ctr;

    M2C_ERROR(/* unknown instruction: psq_lu $f8, 0x4($r5), 0x0, qr7 */);
    M2C_ERROR(/* unknown instruction: psq_lu $f9, 0x4($r5), 0x0, qr7 */);
    M2C_ERROR(/* unknown instruction: psq_lu $f10, 0x4($r5), 0x0, qr7 */);
    phi_r6 = arg3;
    phi_ctr = arg1;
    do {
        M2C_ERROR(/* unknown instruction: ps_madds0 $f11, $f0, $f8, $f6 */);
        M2C_ERROR(/* unknown instruction: psq_lu $f23, 0x1($r7), 0x1, qr6 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 $f12, $f1, $f8, $f7 */);
        M2C_ERROR(/* unknown instruction: ps_muls1 $f13, $f0, $f9 */);
        M2C_ERROR(/* unknown instruction: ps_muls1 $f14, $f1, $f9 */);
        M2C_ERROR(/* unknown instruction: ps_madds1 $f11, $f2, $f8, $f11 */);
        M2C_ERROR(/* unknown instruction: ps_madds1 $f12, $f3, $f8, $f12 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 $f13, $f2, $f10, $f13 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 $f14, $f3, $f10, $f14 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 $f15, $f4, $f9, $f11 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 $f16, $f5, $f9, $f12 */);
        M2C_ERROR(/* unknown instruction: ps_madds1 $f17, $f4, $f10, $f13 */);
        M2C_ERROR(/* unknown instruction: ps_madds1 $f18, $f5, $f10, $f14 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 $f19, $f15, $f23, $f19 */);
        M2C_ERROR(/* unknown instruction: psq_lu $f8, 0x4($r5), 0x0, qr7 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 $f20, $f16, $f23, $f20 */);
        M2C_ERROR(/* unknown instruction: psq_lu $f9, 0x4($r5), 0x0, qr7 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 $f21, $f17, $f23, $f21 */);
        M2C_ERROR(/* unknown instruction: psq_lu $f10, 0x4($r5), 0x0, qr7 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 $f22, $f18, $f23, $f22 */);
        M2C_DCACHE_CLEAN(phi_r6);
        temp_ctr = phi_ctr - 1;
        phi_r6 += 0xC;
        phi_ctr = temp_ctr;
    } while (temp_ctr != 0);
    return M2C_ERROR(/* psq_l unimplemented */);
}