#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8036C3E8;

    extern M2C_UNK fn_801CB000;
    extern M2C_UNK fn_801CBFF0;
    extern M2C_UNK fn_801CC0AC;
    extern M2C_UNK fn_801CC0D4;
    extern M2C_UNK fn_801CC0FC;
    extern M2C_UNK fn_801CC124;
u32 fn_801CB30C(u32 arg0) {
    f32 temp_f1;
    s32 temp_r3;
    u32 temp_r3_3;
    void *temp_r30;
    void *temp_r3_2;
    void *temp_r5;
    void *phi_r29;
    void *phi_r29_2;

    __typeof__(fn_801A2F64((s32) phi_r29_2, (s32) temp_r3_3)) __m2c_bw1;
    if (fn_801D946C((void *) arg0, 6) == 0) {
        return 0U;
    }
    temp_r30 = (void *) (arg0 + 0x33C0);
    M2C_FIELD(arg0, void **, 0x1FFC) = temp_r30;
    temp_r3 = fn_801CB0FC((s32) arg0, temp_r30);
    if (temp_r3 != 0) {
        return (u32) temp_r3;
    }
    if (fn_801D7024() != 1) {
        temp_r3_2 = (void *) (fn_801A35D4(M2C_FIELD(temp_r30, u32 *, 0x14), M2C_FIELD(temp_r30, u32 *, 0x20), M2C_FIELD(temp_r30, u32 *, 0x1C)));
        phi_r29 = temp_r3_2;
        phi_r29_2 = temp_r3_2;
    } else {
        phi_r29 = M2C_FIELD(&lbl_8036C3E8, void **, 0x200);
        phi_r29_2 = M2C_FIELD(&lbl_8036C3E8, void **, 0x200);
    }
    if (phi_r29 == NULL) {
        phi_r29_2 = NULL;
    } else {
        fn_801A2644(phi_r29, 0);
        fn_801A5460(phi_r29);
    }
    if (phi_r29_2 == NULL) {
        return fn_801CEB3C(0, -0xFFF3FC);
    }
    temp_r3_3 = fn_801AA304(M2C_FIELD(temp_r30, u32 *, 0x10), M2C_FIELD(temp_r30, u32 *, 8), M2C_FIELD(temp_r30, u32 *, 0xC));
    if (temp_r3_3 == 0) {
        return fn_801CEB3C(0, -0xFFF3FB);
    }
    M2C_FIELD(arg0, void **, 0x33C0) = phi_r29_2;
    M2C_FIELD(temp_r30, u32 *, 4) = temp_r3_3;
    M2C_FIELD(arg0, s32 *, 0x210C) = (s32) (arg0 + 0x3474);
    M2C_FIELD(arg0, s32 *, 0x3474) = (s32) M2C_FIELD(phi_r29_2, s32 *, 0xC);
    M2C_FIELD(arg0, void (**)(void *, s32, s32), 0x3478) = (void (*)(void *, int, int)) (fn_801CC124);
    M2C_FIELD(arg0, void (**)(void *, s32), 0x347C) = (void (*)(void *, int)) (fn_801CC0FC);
    M2C_FIELD(arg0, void (**)(void *, s32), 0x3480) = (void (*)(void *, int)) (fn_801CC0D4);
    M2C_FIELD(arg0, void (**)(void *), 0x3484) = (void (*)(void *)) (fn_801CC0AC);
    M2C_FIELD(arg0, u32 (**)(u32, u32), 0x3488) = (unsigned int (*)(unsigned int, unsigned int)) (fn_801CBFF0);
    __m2c_bw1 = (fn_801A2F64((s32) phi_r29_2, (s32) temp_r3_3));
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    temp_r5 = M2C_FIELD(arg0, void **, 0x1FFC);
    M2C_FIELD(temp_r5, s32 *, 0x2C) = 1;
    fn_801A2408(M2C_FIELD(temp_r5, u32 *, 0), 1U, temp_f1);
    fn_801DC8C0(arg0 + 0x1018, 1);
    fn_801DA274((s32) arg0, (s32) fn_801CB000, 2);
    fn_801D950C((s32) arg0, 0xF, 2);
    return 0U;
}
