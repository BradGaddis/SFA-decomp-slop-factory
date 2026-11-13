#include "types.h"

extern u8 *lbl_80385B10;
extern const f32 lbl_80389BE4;
extern f32 lbl_80389C10;
extern const f32 lbl_80389C38;
extern f32 lbl_80389C3C;
extern const f32 lbl_80389C40;
extern f32 lbl_80389C44;

u32 fn_800FB058(u32 arg0, f32 farg0, void * __restrict arg_sp0, M2C_UNK arg_sp10) {
    void *self = arg_sp0;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f31;
    s32 temp_r31;

    u8 *sp;
    u32 saved_reg_r31;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x70 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(sp, s32 *, -0x34) = (s32) saved_reg_r31;
    var_f31 = M2C_FIELD(lbl_80385B10, f32 *, 0x5C);
    fn_8015E8A8(&arg_sp10, (void *) arg0, lbl_80385B10 + 0x40);
    temp_f30 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    if (lbl_80389BE4 == var_f31) {
        var_f31 = lbl_80389C38;
    }
    temp_r31 = (s32) ((lbl_80389C3C * (var_f31 * lbl_80389C10)) / lbl_80389C40);
    temp_f31 = fn_8015EFD0(temp_r31);
    return M2C_BITWISE(u32, (((lbl_80389C44 / (fn_8015F068(temp_r31) / temp_f31)) * farg0) / temp_f30));
}
