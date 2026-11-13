#include "types.h"

extern M2C_UNK fn_801B8AF8();                              /* extern */
extern u32 fn_801BA9E4();                                  /* extern */
extern M2C_UNK fn_801BAB50();                              /* extern */
extern M2C_UNK fn_801BAC04();                              /* extern */
extern M2C_UNK fn_801BAFC0();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021A248;
__declspec(section ".data") extern M2C_UNK lbl_8036AB10;

u32 fn_801BB940(u32 arg0) {
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r3_8;
    s32 temp_r18;
    u32 temp_ret;
    void *temp_r24;
    void *temp_r25;
    void *temp_r26;
    void *temp_r27;
    void *temp_r3;
    void *temp_r3_10;
    void *temp_r3_11;
    void *temp_r3_12;
    void *temp_r3_13;
    void *temp_r3_14;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r3_9;
    void *temp_r6;
    u32 phi_r3;

    fn_801BB384(arg0, (u32) &lbl_8036AB10, (u32) &lbl_8021A248, ((s32)0), ((s32)0), ((s32)0));
    fn_801BAFC0();
    fn_801BAC04();
    fn_801BAB50();
    temp_ret = fn_801BA9E4();
    fn_801BA608(temp_ret, (u32) (u64) temp_ret, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_801B9C2C(fn_801BA460((u32) ((u8 *)&lbl_8036AB10 + 0xB00)));
    fn_801B99A8();
    fn_801B9734();
    fn_801B922C();
    fn_801B8DC0();
    fn_801B8AF8();
    temp_r24 = (u8 *)&lbl_8036AB10 + 0x10C0;
    temp_r25 = (u8 *)&lbl_8036AB10 + 0x1040;
    temp_r26 = (u8 *)&lbl_8036AB10 + 0xF40;
    temp_r27 = (u8 *)&lbl_8036AB10 + 0xF00;
    temp_r6 = (u8 *)&lbl_8021A248 + 0x40;
    temp_r3 = (u8 *)&lbl_8021A248 + 0x80;
    M2C_FIELD(&lbl_8036AB10, void **, 0x1654) = (void *) ((u8 *)&lbl_8036AB10 + 0x1400);
    M2C_FIELD(&lbl_8036AB10, void **, 0x1650) = (void *) ((u8 *)&lbl_8036AB10 + 0x1380);
    M2C_FIELD(&lbl_8036AB10, void **, 0x164C) = (void *) ((u8 *)&lbl_8036AB10 + 0x1280);
    M2C_FIELD(&lbl_8036AB10, void **, 0x1648) = (void *) ((u8 *)&lbl_8036AB10 + 0x1240);
    M2C_FIELD(&lbl_8036AB10, void **, 0x1644) = (void *) ((u8 *)&lbl_8036AB10 + 0x1140);
    M2C_FIELD(&lbl_8036AB10, void **, 0x1640) = (void *) ((u8 *)&lbl_8036AB10 + 0x1100);
    M2C_FIELD(&lbl_8036AB10, void **, 0x163C) = temp_r24;
    M2C_FIELD(&lbl_8036AB10, void **, 0x1638) = temp_r25;
    M2C_FIELD(&lbl_8036AB10, void **, 0x1634) = temp_r26;
    M2C_FIELD(&lbl_8036AB10, void **, 0x1630) = temp_r27;
    M2C_FIELD(&lbl_8036AB10, void **, 0x162C) = (void *) ((u8 *)&lbl_8036AB10 + 0xB00);
    M2C_FIELD(&lbl_8036AB10, void **, 0x1628) = (void *) ((u8 *)&lbl_8036AB10 + 0xA80);
    M2C_FIELD(&lbl_8036AB10, void **, 0x1624) = (void *) ((u8 *)&lbl_8036AB10 + 0xA00);
    M2C_FIELD(&lbl_8036AB10, void **, 0x1620) = (void *) ((u8 *)&lbl_8036AB10 + 0x600);
    M2C_FIELD(&lbl_8036AB10, void **, 0x161C) = (void *) ((u8 *)&lbl_8036AB10 + 0x200);
    M2C_FIELD(&lbl_8036AB10, M2C_UNK **, 0x1618) = &lbl_8021A248;
    M2C_FIELD(&lbl_8036AB10, void **, 0x1614) = (void *) ((u8 *)&lbl_8021A248 + 0x20);
    M2C_FIELD(&lbl_8036AB10, void **, 0x1610) = temp_r6;
    M2C_FIELD(&lbl_8036AB10, void **, 0x160C) = (void *) ((u8 *)&lbl_8021A248 + 0x60);
    M2C_FIELD(&lbl_8036AB10, void **, 0x1608) = temp_r3;
    M2C_FIELD(&lbl_8036AB10, void **, 0x1604) = (void *) ((u8 *)&lbl_8021A248 + 0xA0);
    M2C_FIELD(&lbl_8036AB10, M2C_UNK **, 0x1600) = &lbl_8036AB10;
    phi_r3 = (u32) temp_r3;
    if (!(arg0 != 0)) {
        return phi_r3;
    }
        temp_r3_2 = (int *) (arg0 + 0x3B0);
        M2C_FIELD(&lbl_8036AB10, M2C_UNK **, 0x1600) = temp_r3_2;
        fn_801DF4C0((u32) temp_r3_2, (u32) &lbl_8036AB10, 0x80U, (u32) temp_r6);
        temp_r3_3 = (void *) (arg0 + 0x3A0);
        M2C_FIELD(&lbl_8036AB10, void **, 0x1604) = temp_r3_3;
        fn_801DF4C0((u32) temp_r3_3, (u32) ((u8 *)&lbl_8021A248 + 0xA0), 4U, ((s32)0));
        temp_r3_4 = (void *) (arg0 + 0x380);
        M2C_FIELD(&lbl_8036AB10, void **, 0x1608) = temp_r3_4;
        fn_801DF4C0((u32) temp_r3_4, (u32) ((u8 *)&lbl_8021A248 + 0x80), 8U, ((s32)0));
        temp_r3_5 = (void *) (arg0 + 0x360);
        M2C_FIELD(&lbl_8036AB10, void **, 0x160C) = temp_r3_5;
        fn_801DF4C0((u32) temp_r3_5, (u32) ((u8 *)&lbl_8021A248 + 0x60), 8U, ((s32)0));
        temp_r3_6 = (void *) (arg0 + 0x340);
        M2C_FIELD(&lbl_8036AB10, void **, 0x1610) = temp_r3_6;
        fn_801DF4C0((u32) temp_r3_6, (u32) ((u8 *)&lbl_8021A248 + 0x40), 8U, ((s32)0));
        temp_r3_7 = (void *) (arg0 + 0x320);
        M2C_FIELD(&lbl_8036AB10, void **, 0x1614) = temp_r3_7;
        fn_801DF4C0((u32) temp_r3_7, (u32) ((u8 *)&lbl_8021A248 + 0x20), 8U, ((s32)0));
        temp_r3_8 = (int *) (arg0 + 0x300);
        M2C_FIELD(&lbl_8036AB10, M2C_UNK **, 0x1618) = temp_r3_8;
        fn_801DF4C0((u32) temp_r3_8, (u32) &lbl_8021A248, 8U, ((s32)0));
        temp_r3_9 = (void *) (arg0 + 0x280);
        temp_r18 = arg0 + 0x300;
        M2C_FIELD(&lbl_8036AB10, void **, 0x1628) = temp_r3_9;
        fn_801DF4C0((u32) temp_r3_9, (u32) ((u8 *)&lbl_8036AB10 + 0xA80), 0x20U, ((s32)0));
        temp_r3_10 = (void *) (temp_r18 - 0x100);
        M2C_FIELD(&lbl_8036AB10, void **, 0x1624) = temp_r3_10;
        fn_801DF4C0((u32) temp_r3_10, (u32) ((u8 *)&lbl_8036AB10 + 0xA00), 0x20U, ((s32)0));
        temp_r3_11 = (void *) (temp_r18 - 0x200);
        M2C_FIELD(&lbl_8036AB10, void **, 0x1634) = temp_r3_11;
        fn_801DF4C0((u32) temp_r3_11, (u32) temp_r26, 0x40U, ((s32)0));
        temp_r3_12 = (void *) (temp_r18 - 0x240);
        M2C_FIELD(&lbl_8036AB10, void **, 0x1630) = temp_r3_12;
        fn_801DF4C0((u32) temp_r3_12, (u32) temp_r27, 0x10U, ((s32)0));
        temp_r3_13 = (void *) (temp_r18 - 0x280);
        M2C_FIELD(&lbl_8036AB10, void **, 0x163C) = temp_r3_13;
        fn_801DF4C0((u32) temp_r3_13, (u32) temp_r24, 0x10U, ((s32)0));
        temp_r3_14 = (void *) (temp_r18 - 0x300);
        M2C_FIELD(&lbl_8036AB10, void **, 0x1638) = temp_r3_14;
        phi_r3 = fn_801DF4C0((u32) temp_r3_14, (u32) temp_r25, 0x20U, ((s32)0));
}
