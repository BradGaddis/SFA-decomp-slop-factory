#include "types.h"

extern M2C_UNK gTRKExceptionStatus_8029840C;
__declspec(section ".data") extern M2C_UNK lbl_8021C510;
__declspec(section ".data") extern M2C_UNK lbl_8021C560;
__declspec(section ".data") extern M2C_UNK lbl_80383F4C;

u32 fn_801EC9B0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 spBC;
    s32 spB8;
    s32 spB4;
    s32 spB0;
    s32 spAC;
    s32 spA8;
    s32 spA4;
    s32 spA0;
    s32 sp9C;
    s32 sp98;
    s32 sp94;
    s32 sp90;
    s32 sp8C;
    s32 sp88;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r3;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r26;
    s32 var_r3;
    s32 var_r4;
    u32 var_r21;

    if (arg1 <= 0x21U) {
        goto block_2;
    }
    return 0x701U;
block_2:
    sp10 = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0);
    sp14 = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 4);
    sp18 = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 8);
    sp1C = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0xC);
    M2C_FIELD(&gTRKExceptionStatus_8029840C, u8 *, 0xD) = 0U;
    fn_801EB868(fn_801EB860() | 0x2000);
    var_r21 = arg0;
    M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
    var_r26 = arg0 << 0x15;
    var_r3 = 0;
    goto loop_41;
block_3:
    if ((s32) arg4 == 0) {
        goto block_22;
    }
    var_r4 = M2C_FIELD(&lbl_8021C560, s32 *, 0x1C);
    sp98 = M2C_FIELD(&lbl_8021C560, s32 *, 0);
    sp9C = M2C_FIELD(&lbl_8021C560, s32 *, 4);
    spA0 = M2C_FIELD(&lbl_8021C560, s32 *, 8);
    spA4 = M2C_FIELD(&lbl_8021C560, s32 *, 0xC);
    spA8 = M2C_FIELD(&lbl_8021C560, s32 *, 0x10);
    spAC = M2C_FIELD(&lbl_8021C560, s32 *, 0x14);
    spB0 = M2C_FIELD(&lbl_8021C560, s32 *, 0x18);
    spB4 = var_r4;
    spB8 = M2C_FIELD(&lbl_8021C560, s32 *, 0x20);
    spBC = M2C_FIELD(&lbl_8021C560, s32 *, 0x24);
    if (var_r21 >= 0x20U) {
        goto block_8;
    }
    var_r0 = var_r26 | 0xC8030000;
    if ((s32) arg4 == 0) {
        goto block_7;
    }
    var_r0 = var_r26 | 0xD8030000;
block_7:
    sp98 = var_r0;
    spBC = 0x4E800020;
    TRK_flush_cache((s32) &sp98, 0x28);
    var_r4 = (s32) (u32) ((u64 (*)(s32 *, M2C_UNK *)) &sp98)(&sp8, &lbl_80383F4C);
    goto block_21;
block_8:
    if (var_r21 != 0x20) {
        goto block_13;
    }
    if ((s32) arg4 == 0) {
        goto block_11;
    }
    ReadFPSCR(&sp8);
    goto block_12;
block_11:
    WriteFPSCR(&sp8);
block_12:
    var_r4 = sp8;
    sp8 = var_r4 & 0;
    spC &= ~0;
    goto block_21;
block_13:
    if (var_r21 != 0x21) {
        goto block_21;
    }
    if ((s32) arg4 != 0) {
        goto block_16;
    }
    sp8 = spC;
block_16:
    sp48 = M2C_FIELD(&lbl_8021C510, s32 *, 0);
    sp4C = M2C_FIELD(&lbl_8021C510, s32 *, 4);
    sp50 = M2C_FIELD(&lbl_8021C510, s32 *, 8);
    sp54 = M2C_FIELD(&lbl_8021C510, s32 *, 0xC);
    sp58 = M2C_FIELD(&lbl_8021C510, s32 *, 0x10);
    sp5C = M2C_FIELD(&lbl_8021C510, s32 *, 0x14);
    sp60 = M2C_FIELD(&lbl_8021C510, s32 *, 0x18);
    sp64 = M2C_FIELD(&lbl_8021C510, s32 *, 0x1C);
    sp68 = M2C_FIELD(&lbl_8021C510, s32 *, 0x20);
    sp6C = M2C_FIELD(&lbl_8021C510, s32 *, 0x24);
    if ((s32) arg4 == 0) {
        goto block_18;
    }
    sp4C = 0x90830000;
    sp48 = 0x7C9EFAA6;
    goto block_19;
block_18:
    sp48 = 0x80830000;
    sp4C = 0x7C9EFBA6;
block_19:
    sp6C = 0x4E800020;
    TRK_flush_cache((s32) &sp48, 0x28);
    var_r4 = (s32) (u32) ((u64 (*)(s32 *, M2C_UNK *)) &sp48)(&sp8, &lbl_80383F4C);
    if ((s32) arg4 == 0) {
        goto block_21;
    }
    var_r4 = 0;
    spC = sp8 & ~0;
    sp8 = 0 & 0;
block_21:
    var_r3 = TRKAppendBuffer1_ui64((void *) arg2, var_r4, sp8, spC);
    goto block_40;
block_22:
    fn_801E93CC((void *) arg2, &sp8);
    sp70 = M2C_FIELD(&lbl_8021C560, s32 *, 0);
    sp74 = M2C_FIELD(&lbl_8021C560, s32 *, 4);
    sp78 = M2C_FIELD(&lbl_8021C560, s32 *, 8);
    sp7C = M2C_FIELD(&lbl_8021C560, s32 *, 0xC);
    sp80 = M2C_FIELD(&lbl_8021C560, s32 *, 0x10);
    sp84 = M2C_FIELD(&lbl_8021C560, s32 *, 0x14);
    sp88 = M2C_FIELD(&lbl_8021C560, s32 *, 0x18);
    sp8C = M2C_FIELD(&lbl_8021C560, s32 *, 0x1C);
    sp90 = M2C_FIELD(&lbl_8021C560, s32 *, 0x20);
    sp94 = M2C_FIELD(&lbl_8021C560, s32 *, 0x24);
    if (var_r21 >= 0x20U) {
        goto block_26;
    }
    var_r0_2 = var_r26 | 0xC8030000;
    if ((s32) arg4 == 0) {
        goto block_25;
    }
    var_r0_2 = var_r26 | 0xD8030000;
block_25:
    sp70 = var_r0_2;
    sp94 = 0x4E800020;
    TRK_flush_cache((s32) &sp70, 0x28);
    ((M2C_UNK (*)(s32 *, M2C_UNK *)) &sp70)(&sp8, &lbl_80383F4C);
    goto block_39;
block_26:
    if (var_r21 != 0x20) {
        goto block_31;
    }
    if ((s32) arg4 == 0) {
        goto block_29;
    }
    ReadFPSCR(&sp8);
    goto block_30;
block_29:
    WriteFPSCR(&sp8);
block_30:
    sp8 &= 0;
    spC &= ~0;
    goto block_39;
block_31:
    if (var_r21 != 0x21) {
        goto block_39;
    }
    if ((s32) arg4 != 0) {
        goto block_34;
    }
    sp8 = spC;
block_34:
    sp20 = M2C_FIELD(&lbl_8021C510, s32 *, 0);
    sp24 = M2C_FIELD(&lbl_8021C510, s32 *, 4);
    sp28 = M2C_FIELD(&lbl_8021C510, s32 *, 8);
    sp2C = M2C_FIELD(&lbl_8021C510, s32 *, 0xC);
    sp30 = M2C_FIELD(&lbl_8021C510, s32 *, 0x10);
    sp34 = M2C_FIELD(&lbl_8021C510, s32 *, 0x14);
    sp38 = M2C_FIELD(&lbl_8021C510, s32 *, 0x18);
    sp3C = M2C_FIELD(&lbl_8021C510, s32 *, 0x1C);
    sp40 = M2C_FIELD(&lbl_8021C510, s32 *, 0x20);
    sp44 = M2C_FIELD(&lbl_8021C510, s32 *, 0x24);
    if ((s32) arg4 == 0) {
        goto block_36;
    }
    sp24 = 0x90830000;
    sp20 = 0x7C9EFAA6;
    goto block_37;
block_36:
    sp20 = 0x80830000;
    sp24 = 0x7C9EFBA6;
block_37:
    sp44 = 0x4E800020;
    TRK_flush_cache((s32) &sp20, 0x28);
    ((M2C_UNK (*)(s32 *, M2C_UNK *)) &sp20)(&sp8, &lbl_80383F4C);
    if ((s32) arg4 == 0) {
        goto block_39;
    }
    temp_r3 = sp8 & ~0;
    sp8 = 0 & 0;
    spC = temp_r3;
block_39:
    var_r3 = 0;
block_40:
    var_r26 += 0x200000;
    var_r21 += 1;
    M2C_FIELD(arg3, u8 ***, 0) = (unsigned char **) ((s32) (M2C_FIELD(arg3, M2C_UNK *, 0) + 8));
loop_41:
    if (var_r21 > arg1) {
        goto block_43;
    }
    if (var_r3 == 0) {
        goto block_3;
    }
block_43:
    if ((u8) M2C_FIELD(&gTRKExceptionStatus_8029840C, u8 *, 0xD) == 0) {
        goto block_45;
    }
    var_r3 = 0x702;
    M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
block_45:
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0) = sp10;
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 4) = sp14;
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 8) = sp18;
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0xC) = sp1C;
    return (u32) var_r3;
}
