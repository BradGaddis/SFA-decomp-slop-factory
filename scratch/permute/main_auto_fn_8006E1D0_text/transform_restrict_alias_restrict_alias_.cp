#include "types.h"


extern "C" {
extern "C" M2C_UNK fn_80016D70(...);
extern "C" M2C_UNK fn_800A22B4(...);
extern "C" M2C_UNK fn_800134B4(...);
extern "C" M2C_UNK saved_reg_f30;
extern "C" M2C_UNK saved_reg_f31;
extern "C" M2C_UNK sp;
M2C_UNK fn_80011CCC(M2C_UNK *, M2C_UNK *);          /* extern */
M2C_UNK fn_8015D214(M2C_UNK *);                     /* extern */
extern "C" f32 lbl_80385DDC;
extern "C" s16 lbl_80385E68;

void fn_8006E1D0(void * __restrict arg0, void * __restrict arg1, f32 farg0, f32 farg1, void * __restrict arg_sp0, M2C_UNK arg_sp10, M2C_UNK arg_sp50) {
    void *self = arg0;
    s16 temp_r31;

    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    fn_800134B4(farg0, farg1);
    if (!(M2C_FIELD(self, s16 *, 8) & 1) && (farg0 < lbl_80385DDC) && ((s16) lbl_80385E68)) {
        temp_r31 = M2C_FIELD(self, s16 *, 0);
        fn_80011CCC(&arg_sp10, &arg_sp50);
        fn_8015D214(&arg_sp10);
        fn_800A22B4((u32) temp_r31, farg1);
        return;
    }
    fn_80016D70((s32) M2C_FIELD(self, s16 *, 0), (s32) &arg_sp50);
}
}
