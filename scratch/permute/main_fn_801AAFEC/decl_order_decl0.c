#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80219848;
__declspec(section ".data") extern M2C_UNK lbl_803632C0;

u32 fn_801AAFEC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 temp_r27;
    u8 *var_r3;

    if (arg1 < 0) {
        goto block_2;
    }
    if ((s32) arg1 < 6) {
        goto block_4;
    }
block_2:
    fn_801FA8A0((u8 *)&lbl_803632C0 + 0x40, (u8 *)&lbl_80219848 + 0xD0, 0x7F);
    if (((u8 *(*)(s32, void *)) M2C_FIELD(&lbl_803632C0, u8 *(**)(s32, void *), 0xC0)) == NULL) {
        goto block_4;
    }
    M2C_FIELD(&lbl_803632C0, u8 *(**)(s32, void *), 0xC0)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xC0), s32 *, 4), (u8 *)&lbl_803632C0 + 0x40);
block_4:
    if ((s32) arg0 < 0) {
        goto block_6;
    }
    if ((s32) arg1 < 8) {
        goto block_8;
    }
block_6:
    fn_801FA8A0((u8 *)&lbl_803632C0 + 0x40, (u8 *)&lbl_80219848 + 0xF4, 0x7F);
    if (((u8 *(*)(s32, void *)) M2C_FIELD(&lbl_803632C0, u8 *(**)(s32, void *), 0xC0)) == NULL) {
        goto block_8;
    }
    M2C_FIELD(&lbl_803632C0, u8 *(**)(s32, void *), 0xC0)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xC0), s32 *, 4), (u8 *)&lbl_803632C0 + 0x40);
block_8:
    if (((M2C_UNK (*)(s32)) M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xD0)) == NULL) {
        goto block_12;
    }
    M2C_FIELD(&lbl_803632C0, M2C_UNK (**)(s32), 0xD0)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xD0), s32 *, 4));
    if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 4) != 0) {
        goto block_11;
    }
    M2C_FIELD(&lbl_803632C0, s32 *, 8) = 1;
block_11:
    M2C_FIELD(&lbl_803632C0, s32 *, 4) = (s32) (M2C_FIELD(&lbl_803632C0, s32 *, 4) + 1);
block_12:
    var_r3 = (u8 *)&lbl_803632C0 + 0x118;
    temp_r27 = (arg0 * 0x30) + (arg1 * 8);
    if ((u32) M2C_FIELD((var_r3 + temp_r27), u32 *, 0) == 0U) {
        goto block_15;
    }
    var_r3 = (unsigned char *) (fn_801FA8A0((u8 *)&lbl_803632C0 + 0x40, (u8 *)&lbl_80219848 + 0x11C, 0x7F));
    if (((u8 *(*)(s32, void *)) M2C_FIELD(&lbl_803632C0, u8 *(**)(s32, void *), 0xC0)) == NULL) {
        goto block_15;
    }
    var_r3 = M2C_FIELD(&lbl_803632C0, u8 *(**)(s32, void *), 0xC0)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xC0), s32 *, 4), (u8 *)&lbl_803632C0 + 0x40);
block_15:
    var_r3[temp_r27] = arg2;
    M2C_FIELD(&var_r3[temp_r27], u32 *, 4) = arg3;
    if (((u8 *(*)(s32)) M2C_FIELD(&lbl_803632C0, u8 *(**)(s32), 0xC8)) == NULL) {
        goto block_21;
    }
    M2C_FIELD(&lbl_803632C0, s32 *, 4) = (s32) (M2C_FIELD(&lbl_803632C0, s32 *, 4) - 1);
    if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 4) != 0) {
        goto block_20;
    }
    if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 8) == 1) {
        goto block_19;
    }
    fn_801AB4BC((u32) ((u8 *)&lbl_80219848 + 0x34));
block_19:
    M2C_FIELD(&lbl_803632C0, s32 *, 8) = 0;
block_20:
    var_r3 = M2C_FIELD(&lbl_803632C0, u8 *(**)(s32), 0xC8)(M2C_FIELD(((u8 *)&lbl_803632C0 + 0xC8), s32 *, 4));
block_21:
    return (u32) var_r3;
}
