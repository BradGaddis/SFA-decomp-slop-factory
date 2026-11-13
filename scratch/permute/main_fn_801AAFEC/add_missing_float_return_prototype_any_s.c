#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80219848;
__declspec(section ".data") extern M2C_UNK lbl_803632C0;

u32 fn_801AAFEC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u8 *temp_r3;
    void *temp_r27;
    u32 phi_r3;

    if ((arg1 < 0) || ((s32) arg1 >= 6)) {
        fn_801FA8A0((u8 *)&lbl_803632C0 + 0x40, (u8 *)&lbl_80219848 + 0xD0, 0x7F);
        if (((u32 (*)(s32, void *)) M2C_FIELD(&lbl_803632C0, u32 (**)(s32, void *), 0xC0)) != NULL) {
            M2C_FIELD(&lbl_803632C0, u32 (**)(s32, void *), 0xC0)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xC0), s32 *, 4), (u8 *)&lbl_803632C0 + 0x40);
        }
    }
    if (((s32) arg0 < 0) || ((s32) arg1 >= 8)) {
        fn_801FA8A0((u8 *)&lbl_803632C0 + 0x40, (u8 *)&lbl_80219848 + 0xF4, 0x7F);
        if (((u32 (*)(s32, void *)) M2C_FIELD(&lbl_803632C0, u32 (**)(s32, void *), 0xC0)) != NULL) {
            M2C_FIELD(&lbl_803632C0, u32 (**)(s32, void *), 0xC0)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xC0), s32 *, 4), (u8 *)&lbl_803632C0 + 0x40);
        }
    }
    if (((M2C_UNK (*)(s32)) M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xD0)) != NULL) {
        M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xD0)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xD0), s32 *, 4));
        if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 4) == 0) {
            M2C_FIELD(&lbl_803632C0, s32 *, 8) = 1;
        }
        M2C_FIELD(&lbl_803632C0, s32 *, 4) = (s32) (M2C_FIELD(&lbl_803632C0, s32 *, 4) + 1);
    }
    temp_r3 = (u8 *)&lbl_803632C0 + 0x118;
    temp_r27 = temp_r3 + ((arg0 * 0x30) + (arg1 * 8));
    phi_r3 = (u32) temp_r3;
    if ((u32) M2C_FIELD(temp_r27, u32 *, 0) != 0) {
        /* add `extern f32 fn_801FA8A0(s32);` at file scope if retail shows a bare `bl` with no conversion */
        phi_r3 = fn_801FA8A0((u8 *)&lbl_803632C0 + 0x40, (u8 *)&lbl_80219848 + 0x11C, 0x7F);
        if (((u32 (*)(s32, void *)) M2C_FIELD(&lbl_803632C0, u32 (**)(s32, void *), 0xC0)) != NULL) {
            phi_r3 = M2C_FIELD(&lbl_803632C0, u32 (**)(s32, void *), 0xC0)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xC0), s32 *, 4), (u8 *)&lbl_803632C0 + 0x40);
        }
    }
    M2C_FIELD(temp_r27, u32 *, 0) = arg2;
    M2C_FIELD(temp_r27, u32 *, 4) = arg3;
    if (((u32 (*)(s32)) M2C_FIELD(&lbl_803632C0, u32 (**)(s32), 0xC8)) != NULL) {
        M2C_FIELD(&lbl_803632C0, s32 *, 4) = (s32) (M2C_FIELD(&lbl_803632C0, s32 *, 4) - 1);
        if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 4) == 0) {
            if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 8) != 1) {
                fn_801AB4BC((u32) ((u8 *)&lbl_80219848 + 0x34), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            }
            M2C_FIELD(&lbl_803632C0, s32 *, 8) = 0;
        }
        phi_r3 = M2C_FIELD(&lbl_803632C0, u32 (**)(s32), 0xC8)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xC8), s32 *, 4));
    }
    return phi_r3;
}
