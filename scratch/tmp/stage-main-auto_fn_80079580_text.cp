#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80094D18(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" f32 lbl_803881C0;

extern "C" void fn_80079580(void) {
    s32 temp_r29;
    u8 temp_r3;
    s32 phi_r30;
    phi_r31 * u8;

    phi_r31 = (unsigned char *) (M2C_FIELD(&lbl_802B2900, void **, 0));
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) != 3) {
        if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) < 3) {
            if (((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) != 1) && ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) < 1)) {
                goto block_10;
            }
        } else if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) != 5) {
block_10:
            temp_r29 = M2C_FIELD(&lbl_802B2900, s32 *, 0x20) + M2C_FIELD(&lbl_802B2900, s32 *, 0x3C) + M2C_FIELD(&lbl_802B2900, s32 *, 0x58) + M2C_FIELD(&lbl_802B2900, s32 *, 0x74);
            phi_r30 = 0;
loop_17:
            if (phi_r30 < temp_r29) {
                if ((u8) M2C_FIELD(phi_r31, u8 *, 4) == 5) {
                    temp_r3 = M2C_FIELD(phi_r31, u8 *, 0x1FE);
                    if (((s8) temp_r3 != 0) && ((s8) temp_r3 != 0x15) && ((s8) temp_r3 != 0x17)) {
                        fn_80094D18(M2C_FIELD(phi_r31, s32 *, 0x32C), 1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                        fn_80094D18((s32) (phi_r31 + 0x330), 1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                        M2C_FIELD(phi_r31, s16 *, 0x360) = 1;
                        M2C_FIELD(phi_r31, s16 *, 0x362) = 1;
                        M2C_FIELD(phi_r31, u8 *, 0x1FE) = 9U;
                        M2C_FIELD(phi_r31, s8 *, 0x1FF) = 0;
                        M2C_FIELD(phi_r31, s8 *, 0x367) = 1;
                        M2C_FIELD(phi_r31, f32 *, 0x260) = (f32) lbl_803881C0;
                    }
                }
                phi_r30 += 1;
                phi_r31 = (unsigned char *) (M2C_FIELD(phi_r31, void **, 0x18));
                goto loop_17;
            }
        }
    }
}
