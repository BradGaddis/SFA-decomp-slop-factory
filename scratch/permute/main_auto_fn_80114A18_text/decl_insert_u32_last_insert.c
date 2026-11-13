#include "types.h"

u32 fn_800C2A5C();                                  /* extern */
M2C_UNK fn_8011542C();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern void *lbl_80386420;
extern u16 *lbl_80386424;
extern s32 lbl_80386428;

u32 fn_80114A18(u32 arg0, f32 farg0, void const * __restrict arg_sp0, M2C_UNK arg_sp10, M2C_UNK arg_sp20) {
    void *self = arg_sp0;
    u32 saved_reg_lr;
    s32 var_r29;
    u32 saved_reg_r31;
    u16 *var_r28;
    u16 *var_r31;
    u32 saved_reg_f31;
    u16 temp_r3;
    u32 *temp_r4;
    u32 b0;

    u8 *sp;
    u32 saved_reg_r28;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    s32 var_r5;
    u16 *var_r4;
    s32 var_r28_2;
    *(sp + (-0xC0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -8) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0xC) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x10) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r29;
    var_r29 = 0;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r28;
    var_r28 = lbl_80386424;
    var_r31 = var_r28;
loop_7:
    if (var_r29 < (s32) lbl_80386428) {
        if (M2C_FIELD(var_r28, u16 *, 0) & 0x8000) {
            temp_r4 = M2C_FIELD(var_r28, u32 **, 4);
            if (temp_r4 != NULL) {
                if ((u32) *temp_r4 == (u32) M2C_FIELD(var_r28, u32 *, 8)) {
                    fn_8003CE84((u32) &lbl_802B2900, (u32) temp_r4);
                    fn_8003CFD0((u32) &lbl_802B2900, (u32) M2C_FIELD(var_r28, u32 **, 4));
                }
                M2C_FIELD(var_r28, u16 *, 0) |= 0x2000;
            }
        }
        var_r29 += 1;
        var_r28 += 0x40;
        goto loop_7;
    }
    var_r4 = lbl_80386424;
    var_r5 = 0;
loop_12:
    if (var_r5 < (s32) lbl_80386428) {
        temp_r3 = *var_r4;
        if (temp_r3 & 0x8000) {
            *var_r4 = temp_r3 & ~0x6000;
        }
        var_r5 += 1;
        var_r4 += 0x40;
        goto loop_12;
    }
    fn_8011542C();
    fn_80106FBC(&arg_sp20);
    var_r28_2 = 0;
loop_19:
    if (var_r28_2 < (s32) lbl_80386428) {
        if ((s16) M2C_FIELD(var_r31, s16 *, 0x2C) < (s32) arg0) {
            M2C_FIELD(var_r31, u16 *, 0) |= 0x6000;
        } else {
            fn_8015E8A8(&arg_sp10, var_r31 + 0x10, &arg_sp20);
            if (M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0))) < farg0) {
                M2C_FIELD(var_r31, u16 *, 0) |= 0x6000;
            }
        }
        var_r28_2 += 1;
        var_r31 += 0x40;
        goto loop_19;
    }
    if ((void *) lbl_80386420 != NULL) {
        M2C_FIELD(lbl_80386420, s16 *, 0x3C) = (s16) ((s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xB0) & ((s32) (-(s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xB0) & ~(s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xB0)) >> 0x1F));
    }
    return fn_800C2A5C();
}
