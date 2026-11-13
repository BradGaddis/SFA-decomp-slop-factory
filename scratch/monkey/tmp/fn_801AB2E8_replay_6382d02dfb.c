#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021987C;
__declspec(section ".data") extern M2C_UNK lbl_802199BC;
__declspec(section ".data") extern M2C_UNK lbl_803632C0;

u32 fn_801AB2E8(u32 arg0, u32 arg1, u32 arg2) {
    s32 var_ctr;
    s32 var_r30;
    u8 *var_r4;

    if (((M2C_UNK (*)(s32)) M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xD0)) == NULL) {
        goto block_4;
    }
    M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xD0)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xD0), s32 *, 4));
    if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 4) != 0) {
        goto block_3;
    }
    M2C_FIELD(&lbl_803632C0, s32 *, 8) = 1;
block_3:
    M2C_FIELD(&lbl_803632C0, s32 *, 4) = (s32) (M2C_FIELD(&lbl_803632C0, s32 *, 4) + 1);
block_4:
    var_r30 = 0;
    var_r4 = (u8 *)&lbl_803632C0 + 0x118 + (arg0 * 0x30);
    var_ctr = 6;
loop_5:
    if ((u32) M2C_FIELD(var_r4, u32 *, 0) != 0) {
        goto block_7;
    }
    M2C_FIELD(var_r4, u32 *, 0) = arg1;
    M2C_FIELD(var_r4, u32 *, 4) = arg2;
    goto block_8;
block_7:
    var_r4 += 8;
    var_r30 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_5;
    }
block_8:
    if (var_r30 != 6) {
        goto block_11;
    }
    fn_801FA8A0((u8 *)&lbl_803632C0 + 0x40, &lbl_802199BC, 0x7F);
    if (((M2C_UNK (*)(s32, void *)) M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32, void *), 0xC0)) == NULL) {
        goto block_11;
    }
    M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32, void *), 0xC0)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xC0), s32 *, 4), (u8 *)&lbl_803632C0 + 0x40);
block_11:
    if (((M2C_UNK (*)(s32)) M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xC8)) == NULL) {
        goto block_17;
    }
    M2C_FIELD(&lbl_803632C0, s32 *, 4) = (s32) (M2C_FIELD(&lbl_803632C0, s32 *, 4) - 1);
    if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 4) != 0) {
        goto block_16;
    }
    if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 8) == 1) {
        goto block_15;
    }
    fn_801AB4BC((u32) &lbl_8021987C, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
block_15:
    M2C_FIELD(&lbl_803632C0, s32 *, 8) = 0;
block_16:
    M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xC8)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xC8), s32 *, 4));
block_17:
    if (var_r30 != 6) {
        goto block_19;
    }
    return -1U;
block_19:
    return (u32) var_r30;
}