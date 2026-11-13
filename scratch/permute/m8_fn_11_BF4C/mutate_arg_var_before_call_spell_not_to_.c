#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_11_3C2E4(s16);                           /* extern */
s32 fn_8001CFEC();                                  /* extern */
__declspec(section ".data") extern const f32 lbl_11_rodata_98C;
__declspec(section ".data") extern const f32 lbl_11_rodata_990;

s32 fn_11_BF4C(void *arg0, void const *arg1, u8 const *arg2) {
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        return 1;
    }
    if ((arg1 == 0)) {
        return 0;
    }
    if ((u16) M2C_FIELD(arg1, u16 *, 0x28) >= 0x27U) {
        return 0;
    }
    if (fn_8001CFEC() != 0) {
        return 0;
    }
    if (((s32) M2C_FIELD(arg0, s32 *, 0x120) == 1) && ((s32) M2C_FIELD(arg0, s32 *, 0x11C) != 0)) {
        fn_11_3C2E4(M2C_FIELD(arg0, s16 *, 0xF4));
        M2C_FIELD(arg2, s8 *, 0x20) = 0x1C;
        return 0;
    }
    M2C_FIELD(arg0, u16 *, 0xE2) = fn_8001EEC0((u32) arg1, (u32) (u64) fn_800EB088((u32) (arg2 + 8), (u32) M2C_FIELD(arg1, u8 *, 0x2A), 5U, 0U));
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_11_rodata_98C;
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) - M2C_FIELD(arg0, u16 *, 0xE2));
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        M2C_FIELD(arg0, s16 *, 0xDE) = 0;
        fn_80020FD4((u32) arg0);
        return 1;
    }
    fn_8009145C(0x36U, (u32) (arg2 + 8), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_98C, lbl_11_rodata_990);
    return 0;
}
