#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003C180(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80089FA4(void *);
extern "C" M2C_UNK fn_80106FBC(void *);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" f32 lbl_80387CEC;
extern "C" const f32 lbl_80387CF0;

extern "C" void fn_8005E62C(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp_frame[140] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    f32 temp_f2;
    f32 temp_f0;
    u32 *var_r4;

    var_r4 = M2C_FIELD(arg0, u32 **, 0x38);
    if ((var_r4 != NULL) && ((u32) *var_r4 == (u32) M2C_FIELD(arg0, u32 *, 0x3C))) {

    } else {
        var_r4 = (u32 *) 0;
    }
    if (var_r4 != NULL) {
        fn_80089FA4(&arg_sp10);
        M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) + arg_sp10);
        M2C_FIELD(arg0, f32 *, 0x44) = (f32) (M2C_FIELD(arg0, f32 *, 0x44) + arg_sp14);
        M2C_FIELD(arg0, f32 *, 0x48) = (f32) (M2C_FIELD(arg0, f32 *, 0x48) + arg_sp18);
        fn_80106FBC(&arg_sp20);
        if ((M2C_FIELD(arg0, f32 *, 0x48) / M2C_FIELD(arg0, f32 *, 0x54)) < lbl_80387CEC) {

        }
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x4C);
        if (temp_f2 > arg_sp30) {
            M2C_FIELD(arg0, f32 *, 0x40) = fn_8003C180(0, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
        } else if (temp_f2 < arg_sp2C) {
            M2C_FIELD(arg0, f32 *, 0x40) = fn_8003C180(0, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
        }
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x44);
        if (arg_sp34 < temp_f0) {
            M2C_FIELD(arg0, f32 *, 0x44) = fn_8003C180(0, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
        } else if (temp_f0 < arg_sp38) {
            M2C_FIELD(arg0, f32 *, 0x44) = fn_8003C180(0, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
        }
        M2C_FIELD(var_r4, f32 *, 0xE0) = (f32) M2C_FIELD(arg0, f32 *, 0x40);
        M2C_FIELD(var_r4, f32 *, 0xE4) = (f32) M2C_FIELD(arg0, f32 *, 0x44);
        M2C_FIELD(var_r4, f32 *, 0xE8) = (f32) M2C_FIELD(arg0, f32 *, 0x48);
        if (M2C_FIELD(arg0, f32 *, 0x48) < lbl_80387CF0) {
            fn_8003CFD0((u32) &lbl_802B2900, (u32) var_r4);
            fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
    } else {
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
}
