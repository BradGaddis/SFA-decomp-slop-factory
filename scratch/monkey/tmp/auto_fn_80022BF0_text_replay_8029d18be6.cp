#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015E8A8(void *, void *, void *);
extern "C" M2C_UNK fn_8015ECE4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80223B40;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" f32 lbl_80386FDC;

extern "C" u32 fn_80022BF0(u32 arg0, u32 arg1, f32 farg0, void *arg_sp0, M2C_UNK arg_sp10) {
    f32 temp_f1;
    f32 var_f31;
    s32 temp_cr0_gt;
    u8 *sp;
    u8 *var_r30;
    u32 saved_reg_lr;

    u16 var_r29;
    u32 saved_reg_f31;
    void *var_r31;
    *(sp + (-0x50 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    var_r30 = (unsigned char *) (M2C_FIELD(&lbl_802A2B60, void **, 0x184));
    var_f31 = farg0 + lbl_80386FDC;
    var_r31 = (void *) 0;
    if (var_r30 == NULL) {
        return -1U;
    }
    var_r29 = M2C_FIELD(var_r30, u16 *, 8);
loop_7:
    temp_cr0_gt = (s32) var_r29 > 0;
    var_r29 -= 1;
    if (temp_cr0_gt != 0) {
        var_r30 = (unsigned char *) (M2C_FIELD(var_r30, void **, 0x18));
        if (var_r30 != NULL) {
            if ((u8) M2C_FIELD(var_r30, u8 *, 4) == 9) {
                fn_8015E8A8(&arg_sp10, (void *) arg0, (void *)(M2C_UNK)(var_r30 + 0x80) );
                temp_f1 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                if (var_f31 > temp_f1) {
                    var_f31 = temp_f1;
                    var_r31 = var_r30;
                }
            }
            goto loop_7;
        }
    }
    if (var_r31 != NULL) {
        if ((u16) M2C_FIELD(var_r31, u16 *, 0x168) >= 0x1EU) {
            return -1U;
        }
        M2C_FIELD(var_r31, u32 *, 0x178) = arg1;
        M2C_FIELD(var_r31, s8 *, 0x172) = 2;
        return (u32) *((u8 *)&lbl_80223B40 + (M2C_FIELD(var_r31, u16 *, 0x168) * 0xE));
    }
    return -1U;
}
