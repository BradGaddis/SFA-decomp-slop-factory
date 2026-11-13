#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK gTRKExceptionStatus_8029840C;
__declspec(section ".data") extern M2C_UNK lbl_8021C510;
__declspec(section ".data") extern M2C_UNK lbl_8021C538;
__declspec(section ".data") extern M2C_UNK lbl_80383F4C;

u32 fn_801EC408(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 spE8;
    s32 spE4;
    s32 spE0;
    s32 spDC;
    s32 spD8;
    s32 spD4;
    s32 spD0;
    s32 spCC;
    s32 spC8;
    s32 spC4;
    s32 spC0;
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
    s32 spC;
    s32 sp8;
    s32 temp_cr0_eq;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r30;
    s32 var_r3;
    u32 var_r27;

    u8 *sp10;
    var_r27 = arg0;
    if (arg1 <= 0x1FU) {
        goto block_2;
    }
    return 0x701U;
block_2:
    spC4 = M2C_FIELD(&lbl_8021C510, s32 *, 0);
    spC8 = M2C_FIELD(&lbl_8021C510, s32 *, 4);
    spE8 = M2C_FIELD(&lbl_8021C510, s32 *, 0x24);
    sp14 = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0);
    sp18 = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 4);
    sp1C = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 8);
    sp20 = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0xC);
    M2C_FIELD(&gTRKExceptionStatus_8029840C, u8 *, 0xD) = 0U;
    spCC = M2C_FIELD(&lbl_8021C510, s32 *, 8);
    spD0 = M2C_FIELD(&lbl_8021C510, s32 *, 0xC);
    spD4 = M2C_FIELD(&lbl_8021C510, s32 *, 0x10);
    spD8 = M2C_FIELD(&lbl_8021C510, s32 *, 0x14);
    spDC = M2C_FIELD(&lbl_8021C510, s32 *, 0x18);
    spE0 = M2C_FIELD(&lbl_8021C510, s32 *, 0x1C);
    spE4 = M2C_FIELD(&lbl_8021C510, s32 *, 0x20);
    spC4 = 0x7C98E2A6;
    spC8 = 0x90830000;
    spE8 = 0x4E800020;
    TRK_flush_cache((s32) &spC4, 0x28);
    ((M2C_UNK (*)(s32 *, M2C_UNK *)) &spC4)(&sp8, &lbl_80383F4C);
    spA0 = M2C_FIELD(&lbl_8021C510, s32 *, 4);
    sp9C = M2C_FIELD(&lbl_8021C510, s32 *, 0);
    spC0 = M2C_FIELD(&lbl_8021C510, s32 *, 0x24);
    sp8 |= 0xA0000000;
    spA4 = M2C_FIELD(&lbl_8021C510, s32 *, 8);
    spA8 = M2C_FIELD(&lbl_8021C510, s32 *, 0xC);
    spAC = M2C_FIELD(&lbl_8021C510, s32 *, 0x10);
    spB0 = M2C_FIELD(&lbl_8021C510, s32 *, 0x14);
    spB4 = M2C_FIELD(&lbl_8021C510, s32 *, 0x18);
    spB8 = M2C_FIELD(&lbl_8021C510, s32 *, 0x1C);
    spBC = M2C_FIELD(&lbl_8021C510, s32 *, 0x20);
    sp9C = 0x80830000;
    spA0 = 0x7C98E3A6;
    spC0 = 0x4E800020;
    TRK_flush_cache((s32) &sp9C, 0x28);
    ((M2C_UNK (*)(s32 *, M2C_UNK *)) &sp9C)(&sp8, &lbl_80383F4C);
    sp78 = M2C_FIELD(&lbl_8021C510, s32 *, 4);
    sp74 = M2C_FIELD(&lbl_8021C510, s32 *, 0);
    sp98 = M2C_FIELD(&lbl_8021C510, s32 *, 0x24);
    sp8 = 0;
    sp7C = M2C_FIELD(&lbl_8021C510, s32 *, 8);
    sp80 = M2C_FIELD(&lbl_8021C510, s32 *, 0xC);
    sp84 = M2C_FIELD(&lbl_8021C510, s32 *, 0x10);
    sp88 = M2C_FIELD(&lbl_8021C510, s32 *, 0x14);
    sp8C = M2C_FIELD(&lbl_8021C510, s32 *, 0x18);
    sp90 = M2C_FIELD(&lbl_8021C510, s32 *, 0x1C);
    sp94 = M2C_FIELD(&lbl_8021C510, s32 *, 0x20);
    sp74 = 0x80830000;
    sp78 = 0x7C90E3A6;
    sp98 = 0x4E800020;
    TRK_flush_cache((s32) &sp74, 0x28);
    ((M2C_UNK (*)(s32 *, M2C_UNK *)) &sp74)(&sp8, &lbl_80383F4C);
    var_r30 = var_r27 << 0x15;
    M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
    var_r3 = 0;
    goto loop_11;
block_3:
    temp_cr0_eq = (s32) !arg4;
    if (temp_cr0_eq) {
        goto block_7;
    }
    var_r0 = var_r30 | 0xE0030000;
    sp4C = M2C_FIELD(&lbl_8021C538, s32 *, 0);
    sp50 = M2C_FIELD(&lbl_8021C538, s32 *, 4);
    sp54 = M2C_FIELD(&lbl_8021C538, s32 *, 8);
    sp58 = M2C_FIELD(&lbl_8021C538, s32 *, 0xC);
    sp5C = M2C_FIELD(&lbl_8021C538, s32 *, 0x10);
    sp60 = M2C_FIELD(&lbl_8021C538, s32 *, 0x14);
    sp64 = M2C_FIELD(&lbl_8021C538, s32 *, 0x18);
    sp68 = M2C_FIELD(&lbl_8021C538, s32 *, 0x1C);
    sp6C = M2C_FIELD(&lbl_8021C538, s32 *, 0x20);
    sp70 = M2C_FIELD(&lbl_8021C538, s32 *, 0x24);
    if (temp_cr0_eq != 0) {
        goto block_6;
    }
    var_r0 = var_r30 | 0xF0030000;
block_6:
    sp4C = var_r0;
    sp70 = 0x4E800020;
    TRK_flush_cache((s32) &sp4C, 0x28);
    var_r3 = TRKAppendBuffer1_ui64((void *) arg2, (s32) (u32) ((u64 (*)(s32 *, M2C_UNK *)) &sp4C)(&spC, &lbl_80383F4C), spC, sp10);
    goto block_10;
block_7:
    fn_801E93CC((void *) arg2, &spC);
    var_r0_2 = var_r30 | 0xE0030000;
    sp24 = M2C_FIELD(&lbl_8021C538, s32 *, 0);
    sp28 = M2C_FIELD(&lbl_8021C538, s32 *, 4);
    sp2C = M2C_FIELD(&lbl_8021C538, s32 *, 8);
    sp30 = M2C_FIELD(&lbl_8021C538, s32 *, 0xC);
    sp34 = M2C_FIELD(&lbl_8021C538, s32 *, 0x10);
    sp38 = M2C_FIELD(&lbl_8021C538, s32 *, 0x14);
    sp3C = M2C_FIELD(&lbl_8021C538, s32 *, 0x18);
    sp40 = M2C_FIELD(&lbl_8021C538, s32 *, 0x1C);
    sp44 = M2C_FIELD(&lbl_8021C538, s32 *, 0x20);
    sp48 = M2C_FIELD(&lbl_8021C538, s32 *, 0x24);
    if ((s32) arg4 == 0) {
        goto block_9;
    }
    var_r0_2 = var_r30 | 0xF0030000;
block_9:
    sp24 = var_r0_2;
    sp48 = 0x4E800020;
    TRK_flush_cache((s32) &sp24, 0x28);
    ((M2C_UNK (*)(s32 *, M2C_UNK *)) &sp24)(&spC, &lbl_80383F4C);
    var_r3 = 0;
block_10:
    var_r30 += 0x200000;
    var_r27 += 1;
    M2C_FIELD(arg3, u8 ***, 0) = (unsigned char **) ((s32) (M2C_FIELD(arg3, M2C_UNK *, 0) + 8));
loop_11:
    if ((var_r27 > arg1) != 0) {
        goto block_13;
    }
    if (var_r3 == 0) {
        goto block_3;
    }
block_13:
    if ((u8) M2C_FIELD(&gTRKExceptionStatus_8029840C, u8 *, 0xD) == 0) {
        goto block_15;
    }
    var_r3 = 0x702;
    M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
block_15:
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0) = sp14;
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 4) = sp18;
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 8) = sp1C;
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0xC) = sp20;
    return (u32) var_r3;
}
