#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021987C;
__declspec(section ".data") extern M2C_UNK lbl_803632C0;

u32 fn_801AA8C0(u32 arg0) {
    s32 temp_r3;
    u32 var_r30;

    if (((u32 (*)()) M2C_FIELD(&lbl_803632C0, u32 (**)(), 0x3C)) == NULL) {
        goto block_2;
    }
    var_r30 = M2C_FIELD(&lbl_803632C0, u32 (**)(), 0x3C)();
    goto block_12;
block_2:
    if (((M2C_UNK (*)(s32)) M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xD0)) == NULL) {
        goto block_6;
    }
    M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xD0)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xD0), s32 *, 4));
    if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 4) != 0) {
        goto block_5;
    }
    M2C_FIELD(&lbl_803632C0, s32 *, 8) = 1;
block_5:
    M2C_FIELD(&lbl_803632C0, s32 *, 4) = (s32) (M2C_FIELD(&lbl_803632C0, s32 *, 4) + 1);
block_6:
    temp_r3 = M2C_FIELD(arg0, M2C_UNK *, 0);
    M2C_FIELD(arg0, M2C_UNK *, 0) = 1;
    var_r30 = (u32) ((1 - temp_r3) | (temp_r3 - 1)) >> 0x1FU;
    if (((M2C_UNK (*)(s32)) M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xC8)) == NULL) {
        goto block_12;
    }
    M2C_FIELD(&lbl_803632C0, s32 *, 4) = (s32) (M2C_FIELD(&lbl_803632C0, s32 *, 4) - 1);
    if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 4) != 0) {
        goto block_11;
    }
    if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 8) == 1) {
        goto block_10;
    }
    fn_801AB4BC((u32) &lbl_8021987C, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_10:
    M2C_FIELD(&lbl_803632C0, s32 *, 8) = 0;
block_11:
    M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xC8)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xC8), s32 *, 4));
block_12:
    return var_r30;
}
