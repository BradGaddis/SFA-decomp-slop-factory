#pragma ppc_unroll_factor_limit 1
#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015E8A8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015ECE4(f32, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 fn_80020F44();

__declspec(section ".data") extern M2C_UNK lbl_80223480;
__declspec(section ".data") extern M2C_UNK lbl_802A65A0;
extern "C" const f32 lbl_80387088;
extern "C" const f32 lbl_803870A0;

extern "C" u32 fn_80025494(u32 arg0, f32 farg0) {
    u8 sp50;
    f32 sp28;
    f32 sp48;
    u32 var_r29;
    f32 sp40;
    f32 sp24;
    f32 sp38;
    f32 sp34;
    void *sp30;
    f32 sp4C;
    f32 sp3C;
    f32 sp20;
    M2C_UNK sp10;
    u32 saved_reg_lr;
    f32 (*temp_r12)(u32, void **);
    f32 var_f1;
    s16 temp_r27;
    s32 var_r28;
    void *temp_r3;
    void *temp_r25;
    f32 sp44;
    u8 *var_r30;

    *((s32 *) &var_f1) = farg0;
    M2C_FIELD(((u8 *)0), s32 *, 4) = (s32) saved_reg_lr;
    var_r29 = 0;
    var_r28 = 0;
    sp30 = (void *) 0;
    var_r30 = (unsigned char *) (M2C_FIELD(&lbl_802A65A0, void **, 0));
    sp34 = lbl_80387088;
    temp_r27 = M2C_FIELD(&lbl_802A65A0, s16 *, 8);
loop_13:
    if (var_r28 < temp_r27) {
        temp_r25 = M2C_FIELD(var_r30, void **, 0);
        if (((u32) temp_r25 != 0) && ((u32) M2C_FIELD((u32) temp_r25, u32 *, 0) == (u32) M2C_FIELD((u32) var_r30, u32 *, 4)) && ((u32) M2C_FIELD(arg0, u32 *, 0) != (u32) temp_r25) && (M2C_FIELD(arg0, s32 *, 0x24) & M2C_FIELD((u32) temp_r25, u16 *, 0xC8))) {
            sp20 = M2C_FIELD(var_r30, f32 *, 0x40);
            sp24 = M2C_FIELD(var_r30, f32 *, 0x44);
            sp28 = M2C_FIELD(var_r30, f32 *, 0x48);
            var_f1 = M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(var_f1, ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0)));
            if (var_f1 < M2C_FIELD(arg0, f32 *, 0x10)) {
                temp_r3 = M2C_FIELD(var_r30, void **, 0);
                var_r29 += 1;
                var_f1 = M2C_FIELD(&lbl_80223480, f32 *, 4);
                sp30 = temp_r3;
                sp34 = lbl_803870A0;
                sp38 = sp20;
                sp3C = sp24;
                sp40 = sp28;
                sp44 = M2C_FIELD(&lbl_80223480, f32 *, 0);
                sp48 = var_f1;
                sp4C = M2C_FIELD(&lbl_80223480, f32 *, 8);
                sp50 = M2C_FIELD(temp_r25, u8 *, 0xCC);
                if ((temp_r3 != NULL) && (M2C_FIELD(temp_r3, u8 *, 5) & 2) && ((u32) (M2C_FIELD(temp_r3, u32 *, 0) + 0x10000) != -1U)) {
                    temp_r12 = M2C_FIELD(temp_r3, f32 (**)(u32, void **), 0xC4);
                    if ((temp_r12 != NULL) && ((u16) M2C_FIELD(arg0, u16 *, 0x28) < 0xA8U)) {
                        var_f1 = temp_r12(arg0, &sp30);
                    }
                }
            }
        }
        var_r28 += 1;
        var_r30 += 0xA0;
        goto loop_13;
    }
    return var_r29;
}
