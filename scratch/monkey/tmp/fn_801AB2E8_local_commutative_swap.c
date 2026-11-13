#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021987C;
__declspec(section ".data") extern M2C_UNK lbl_802199BC;
__declspec(section ".data") extern M2C_UNK lbl_803632C0;

u32 fn_801AB2E8(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_ctr;
    s32 temp_r30;
    phi_r4 * u8;
    s32 phi_ctr;
    s32 phi_r30;
    s32 phi_r30_2;

    if (((M2C_UNK (*)(s32)) M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xD0)) != NULL) {
        M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xD0)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xD0), s32 *, 4));
        if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 4) == 0) {
            M2C_FIELD(&lbl_803632C0, s32 *, 8) = 1;
        }
        M2C_FIELD(&lbl_803632C0, s32 *, 4) = (s32) (M2C_FIELD(&lbl_803632C0, s32 *, 4) + 1);
    }
    phi_r4 = (u8 *)&lbl_803632C0 + 0x118 + (arg0 * 0x30);
    phi_ctr = 6;
    phi_r30 = 0;
    phi_r30_2 = 0;
loop_5:
    if ((u32) M2C_FIELD(phi_r4, u32 *, 0) == 0) {
        M2C_FIELD(phi_r4, u32 *, 0) = arg1;
        M2C_FIELD(phi_r4, u32 *, 4) = arg2;
    } else {
        temp_r30 = phi_r30_2 + 1;
        temp_ctr = phi_ctr - 1;
        phi_r4 += 8;
        *((s32 *) &phi_ctr) = temp_ctr;
        phi_r30 = temp_r30;
        phi_r30 = temp_r30;
        phi_r30_2 = temp_r30;
        if (temp_ctr != 0) {
            goto loop_5;
        }
    }
    if (phi_r30 == 6) {
        fn_801FA8A0((u8 *)&lbl_803632C0 + 0x40, &lbl_802199BC, 0x7F);
        if (((M2C_UNK (*)(s32, void *)) M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32, void *), 0xC0)) != NULL) {
            M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32, void *), 0xC0)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xC0), s32 *, 4), (u8 *)&lbl_803632C0 + 0x40);
        }
    }
    if (((M2C_UNK (*)(s32)) M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xC8)) != NULL) {
        M2C_FIELD(&lbl_803632C0, s32 *, 4) = (s32) (M2C_FIELD(&lbl_803632C0, s32 *, 4) - 1);
        if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 4) == 0) {
            if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 8) != 1) {
                fn_801AB4BC((u32) &lbl_8021987C, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            }
            M2C_FIELD(&lbl_803632C0, s32 *, 8) = 0;
        }
        M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xC8)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xC8), s32 *, 4));
    }
    if (phi_r30 == 6) {
        return -1U;
    }
    return (u32) phi_r30;
}
