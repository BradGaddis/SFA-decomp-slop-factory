#include "types.h"

u32 fn_8016F1AC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u32 var_ctr;
    u32 var_r6;

    var_r6 = arg3;
    var_ctr = arg1;
    M2C_ERROR(/* unknown instruction: psq_lu _f8, 0x4(_r5), 0x0, qr7 */);
    M2C_ERROR(/* unknown instruction: psq_lu _f9, 0x4(_r5), 0x0, qr7 */);
    M2C_ERROR(/* unknown instruction: psq_lu _f10, 0x4(_r5), 0x0, qr7 */);
    do {
        M2C_ERROR(/* unknown instruction: ps_madds0 _f11, _f0, _f8, _f6 */);
        M2C_ERROR(/* unknown instruction: psq_lu _f23, 0x1(_r7), 0x1, qr6 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 _f12, _f1, _f8, _f7 */);
        M2C_ERROR(/* unknown instruction: ps_muls1 _f13, _f0, _f9 */);
        M2C_ERROR(/* unknown instruction: ps_muls1 _f14, _f1, _f9 */);
        M2C_ERROR(/* unknown instruction: ps_madds1 _f11, _f2, _f8, _f11 */);
        M2C_ERROR(/* unknown instruction: ps_madds1 _f12, _f3, _f8, _f12 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 _f13, _f2, _f10, _f13 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 _f14, _f3, _f10, _f14 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 _f15, _f4, _f9, _f11 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 _f16, _f5, _f9, _f12 */);
        M2C_ERROR(/* unknown instruction: ps_madds1 _f17, _f4, _f10, _f13 */);
        M2C_ERROR(/* unknown instruction: ps_madds1 _f18, _f5, _f10, _f14 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 _f19, _f15, _f23, _f19 */);
        M2C_ERROR(/* unknown instruction: psq_lu _f8, 0x4(_r5), 0x0, qr7 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 _f20, _f16, _f23, _f20 */);
        M2C_ERROR(/* unknown instruction: psq_lu _f9, 0x4(_r5), 0x0, qr7 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 _f21, _f17, _f23, _f21 */);
        M2C_ERROR(/* unknown instruction: psq_lu _f10, 0x4(_r5), 0x0, qr7 */);
        M2C_ERROR(/* unknown instruction: ps_madds0 _f22, _f18, _f23, _f22 */);
        M2C_DCACHE_CLEAN(var_r6);
        var_r6 += 0xC;
        var_ctr -= 1;
    } while (var_ctr != 0);
    return M2C_ERROR(/* psq_l unimplemented */);
}
