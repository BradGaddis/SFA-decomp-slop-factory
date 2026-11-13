#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_803358E8;
__declspec(section ".data") extern M2C_UNK lbl_80336BC0;
__declspec(section ".data") extern M2C_UNK lbl_80336E20;
extern u32 lbl_80386B94;
extern u32 lbl_80386B98;
extern u32 lbl_80386B9C;
extern u32 lbl_80386BA0;
extern u32 lbl_80386BA4;

    extern M2C_UNK fn_80196D8C;
u32 fn_80197260(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK sp8;
    s32 *temp_r31;
    s32 temp_r25_3;
    s32 temp_r30;
    s32 temp_r3_2;
    s32 temp_r4;
    u32 temp_r24;
    u32 temp_r30_2;
    u32 temp_r3;
    void *temp_r25;
    void *temp_r25_2;

    u8 *sp40;
    u8 *sp4C;
    if (!(arg2 == 0)) {
        return arg0;
    }
        return 0U;
        }
        if ((s32) arg3 < 0) {
        return 0xFEFFFFFEU;
        }
        if (((s32) arg0 < 0) || ((s32) arg0 >= 0x10)) {
        return 0xFEFFFFFCU;
        }
        temp_r30 = arg0 * 0x14;
        temp_r31 = (int *) ((u8 *)&lbl_80336BC0 + temp_r30);
        temp_r25_2 = (u8 *)&lbl_80336E20 + (*temp_r31 * 0xA040);
        M2C_FIELD(temp_r25_2, u32 *, 0x10) = fn_8014FA7C(M2C_FIELD(temp_r25_2, s32 *, 0), 0xA040);
        if ((s32) M2C_FIELD(temp_r25_2, u32 *, 0x10) != 0) {
        temp_r4 = *temp_r31 * 0xA040;
        temp_r25 = (u8 *)&lbl_80336E20 + temp_r4;
        M2C_FIELD(temp_r25, u32 *, 0x10) = fn_8014FA7C(M2C_FIELD(temp_r25, s32 *, 0), temp_r4);
        return M2C_FIELD(temp_r25, u32 *, 0x10);
        }
        temp_r3_2 = CARDGetStatus(*temp_r31, M2C_FIELD(((u8 *)&lbl_80336BC0 + temp_r30), s32 *, 4), &sp8);
        if (temp_r3_2 < 0) {
        M2C_FIELD(((u8 *)&lbl_803358E8 + (arg0 * 0x5C)), s32 *, 0x54) = 0;
        return fn_80196E04(temp_r3_2);
        }
        if (((u32) (sp40 + 0x10000) == -1U) || ((u32) (sp4C + 0x10000) == -1U)) {
        return 0xFDFFFFF7U;
        }
        temp_r30_2 = ((s32) arg3 / 512) << 9;
        temp_r25_3 = (((s32) (arg3 + (arg2 + 0x1FF)) / 512) << 9) - temp_r30_2;
        if (temp_r25_3 & 0x1FF) {
        return 0xFDFFFFF6U;
        }
        temp_r24 = fn_8015FFD4(temp_r25_3);
        lbl_80386B94 = arg0;
        lbl_80386B98 = temp_r24;
        lbl_80386B9C = arg2;
        lbl_80386BA0 = arg1;
        lbl_80386BA4 = arg3;
        temp_r3 = fn_80154658((u32) temp_r31, temp_r24, (u32) temp_r25_3, temp_r30_2, (u32) fn_80196D8C);
        if (temp_r3 != 0) {
        if (temp_r24 != 0) {
        fn_80160030((s32) temp_r24);
        lbl_80386B98 = 0;
        }
        return fn_80196E04((s32) temp_r3);
}
