#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s32 TRKInitializeSerialHandler();                   /* extern */
extern M2C_UNK lbl_8021C044;
__declspec(section ".data") extern s32 gTRKBigEndian;
extern s32 gTRKInputPendingPtr;

s32 TRKInitializeNub(void) {
    u16 s0;
    s8 spB;
    u8 spA;
    s8 sp9;
    s8 sp8;
    s32 temp_r30;
    u32 b0;
    s32 var_r31;

    sp8 = 0x12;
    var_r31 = 0;
    sp9 = 0x34;
    spA = 0x56;
    spB = 0x78;
    gTRKBigEndian = 1;
    if ((u32) ((s32) sp8 + 0xEDCC0000) != 0x5678U) {
        goto block_2;
    }
    gTRKBigEndian = 1;
    goto block_5;
block_2:
    if ((u32) ((s32) sp8 + 0x87AA0000) != 0x3412U) {
        goto block_7;
    }
    gTRKBigEndian = 0;
        goto block_20;
block_4:
    var_r31 = 1;
block_5:
    MWTRACE(1, (s32) &lbl_8021C044);
    if (var_r31 != 0) {
        goto block_4;
    }
    usr_put_initialize();
block_7:
    if (var_r31 != 0) {
        goto block_9;
    }
    var_r31 = TRKInitializeEventQueue();
block_9:
    if (var_r31 != 0) {
        goto block_11;
    }
    var_r31 = TRKInitializeMessageBuffers();
block_11:
    if (var_r31 != 0) {
        goto block_13;
    }
    var_r31 = TRKInitializeDispatcher();
block_13:
    InitializeProgramEndTrap();
    if (var_r31 != 0) {
        goto block_15;
    }
    var_r31 = TRKInitializeSerialHandler();
block_15:
    if (var_r31 != 0) {
        goto block_17;
    }
    var_r31 = TRKInitializeTarget();
block_17:
    if (var_r31 != 0) {
    goto block_5;
    }
    temp_r30 = TRKInitializeIntDrivenUART(0xE100, 1, 0, (s32) &gTRKInputPendingPtr);
    TRKTargetSetInputPendingPtr(gTRKInputPendingPtr);
    if (temp_r30 == 0) {
        goto block_20;
    }
    *((s32 *) &var_r31) = temp_r30;
block_20:
    return var_r31;
}
