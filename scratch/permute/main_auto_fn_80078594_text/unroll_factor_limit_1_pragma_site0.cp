#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80016388(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80016560(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80025C58(M2C_UNK);
extern "C" M2C_UNK fn_8003CE84(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80092FB8(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800A2404(M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8022BE10;
__declspec(section ".data") extern M2C_UNK lbl_8022BE28;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

extern "C" u32 fn_80078594(u32 arg0) {
    M2C_UNK *var_r29;
    u8 temp_r3;
    M2C_UNK *var_r3;

    var_r3 = &lbl_802A2B60;
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 4)) {
        if ((s32) M2C_FIELD(arg0, u8 *, 0x1FE) == 0x17) {
            M2C_FIELD(arg0, s8 *, 0x364) = -1;
            M2C_FIELD(arg0, s8 *, 0x365) = -1;
            fn_8003CE84((u32) &lbl_802B2900, arg0);
            return fn_8003CFD0((u32)(u8 *)(void *)&lbl_802B2900, arg0);
        }
        fn_80016560(3U, 0U, -1U);
        temp_r3 = M2C_FIELD(arg0, u8 *, 0x1FE);
        if (((s8) temp_r3 != 0) && ((s8) temp_r3 != 0x15) && ((s8) temp_r3 != 0x17)) {
            var_r29 = &lbl_8022BE28;
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) {
                var_r29 = &lbl_8022BE10;
            }
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) {
                M2C_FIELD(arg0, s8 *, 0x364) = fn_80092FB8((u32) M2C_FIELD(var_r29, u32 *, (s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4), M2C_FIELD(arg0, u32 *, 0x32C));
            } else {
                M2C_FIELD(arg0, s8 *, 0x364) = -1;
            }
            M2C_FIELD(arg0, s8 *, 0x365) = fn_80092FB8((u32) M2C_FIELD(var_r29, s16 *, (s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4 + 2), M2C_FIELD(arg0, u32 *, 0x354));
            if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) || ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) == 0)) {
                fn_800A2404(arg0, 0U, (u32) M2C_FIELD(arg0, u8 *, 0xE6));
            }
        } else {
            M2C_FIELD(arg0, s8 *, 0x364) = -1;
            M2C_FIELD(arg0, s8 *, 0x365) = -1;
        }
        if (M2C_FIELD(arg0, u16 *, 6) & 2) {
            fn_80025C58(arg0);
        }
        var_r3 = (int *) (fn_80016388(3U, 0U));
        /* Duplicate return node #18. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    return (u32) var_r3;
}
