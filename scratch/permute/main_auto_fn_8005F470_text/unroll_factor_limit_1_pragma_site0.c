#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 fn_8005EFCC();
extern u32 fn_8005F040();

u32 fn_80018960();                                  /* extern */
M2C_UNK fn_800A984C();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020A764;
__declspec(section ".data") extern M2C_UNK lbl_8020A774;
__declspec(section ".data") extern M2C_UNK lbl_80229748;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u8 lbl_80386148;
extern const f32 lbl_80387D08;

u32 fn_8005F470(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK sp8;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;

    if ((arg1 < 0) || ((s32) arg1 >= 0x3B)) {
        return 0U;
    }
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x50;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8020A764;
        if ((s32) M2C_FIELD(((u8 *)&lbl_80229748 + (arg1 * 0xC)), s32 *, 8) != 0) {
            fn_8001A8AC();
            temp_ret = fn_80018960();
            temp_ret_2 = fn_80067F84(temp_ret, (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
            fn_80016FA8(temp_ret_2, (s32) (u32) (u64) temp_ret_2, M2C_ERROR(/* Read from unset register $r5 */));
            fn_8005760C();
            fn_80044770();
            fn_80095750(0x7D000U, 0x10000U);
            fn_800714F8();
            fn_80071E58(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
            fn_800A984C();
            fn_800B1578();
        } else if ((s32) arg3 == 0) {
            fn_8005F470(temp_r3, arg1 - 1, arg2, 0U);
        }
        if ((s8) lbl_80386148 != 0) {
            fn_801F7320((u32) &sp8, (u32) &lbl_8020A774, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            fn_800C4AF0((s32) &sp8);
        }
        M2C_FIELD(temp_r3, s16 *, 0x48) = (s16) arg1;
        M2C_FIELD(temp_r3, s16 *, 0x4A) = (s16) arg2;
        M2C_FIELD(temp_r3, s16 *, 0x4C) = 1;
        M2C_FIELD(temp_r3, s32 *, 0x38) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x44) = (f32) lbl_80387D08;
        M2C_FIELD(temp_r3, s32 *, 0x40) = 0;
        M2C_FIELD(temp_r3, void (**)(void *), 0x20) = (void (*)(void *))(fn_8005F040);
        if ((s32) arg2 != 0) {
            M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *))(fn_8005EFCC);
            M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        }
    }
    return temp_r3;
}
