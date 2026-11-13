#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK gTRKRestoreFlags;

void TRKRestoreExtended1Block(void) {
    u8 temp_r3;

    temp_r3 = M2C_FIELD(&gTRKRestoreFlags, u8 *, 0);
    M2C_FIELD(&gTRKRestoreFlags, u8 *, 0) = 0U;
    M2C_FIELD(&gTRKRestoreFlags, u8 *, 1) = 0U;
    if ((s32) temp_r3 != 0) {
        M2C_ERROR(/* unknown instruction: mttbl $r24 */);
        M2C_ERROR(/* unknown instruction: mttbu $r25 */);
    }
    M2C_ERROR(/* unknown instruction: mtspr GQR0, $r20 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR1, $r21 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR2, $r22 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR3, $r23 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR4, $r24 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR5, $r25 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR6, $r26 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR7, $r27 */);
    M2C_ERROR(/* unknown instruction: mtspr HID2, $r28 */);
    M2C_ERROR(/* unknown instruction: mtspr DMA_U, $r30 */);
    M2C_ERROR(/* unknown instruction: mtspr DMA_L, $r31 */);
    M2C_ERROR(/* unknown instruction: mtspr DABR, $r19 */);
    M2C_ERROR(/* unknown instruction: mtspr PMC1, $r20 */);
    M2C_ERROR(/* unknown instruction: mtspr PMC2, $r21 */);
    M2C_ERROR(/* unknown instruction: mtspr PMC3, $r22 */);
    M2C_ERROR(/* unknown instruction: mtspr PMC4, $r23 */);
    M2C_ERROR(/* unknown instruction: mtspr SIA, $r24 */);
    M2C_ERROR(/* unknown instruction: mtspr MMCR0, $r25 */);
    M2C_ERROR(/* unknown instruction: mtspr MMCR1, $r26 */);
    M2C_ERROR(/* unknown instruction: mtspr THRM1, $r27 */);
    M2C_ERROR(/* unknown instruction: mtspr THRM2, $r28 */);
    M2C_ERROR(/* unknown instruction: mtspr THRM3, $r29 */);
    M2C_ERROR(/* unknown instruction: mtspr ICTC, $r30 */);
    M2C_ERROR(/* unknown instruction: mtspr L2CR, $r31 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x0, $r16 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x1, $r17 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x2, $r18 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x3, $r19 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x4, $r20 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x5, $r21 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x6, $r22 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x7, $r23 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x8, $r24 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x9, $r25 */);
    M2C_ERROR(/* unknown instruction: mtsr 0xa, $r26 */);
    M2C_ERROR(/* unknown instruction: mtsr 0xb, $r27 */);
    M2C_ERROR(/* unknown instruction: mtsr 0xc, $r28 */);
    M2C_ERROR(/* unknown instruction: mtsr 0xd, $r29 */);
    M2C_ERROR(/* unknown instruction: mtsr 0xe, $r30 */);
    M2C_ERROR(/* unknown instruction: mtsr 0xf, $r31 */);
    M2C_ERROR(/* unknown instruction: mtspr HID0, $r12 */);
    M2C_ERROR(/* unknown instruction: mtspr HID1, $r13 */);
    M2C_ERROR(/* unknown instruction: mtsrr1 $r14 */);
    M2C_ERROR(/* unknown instruction: mtspr PVR, $r15 */);
    M2C_ERROR(/* unknown instruction: mtibatu 0x0, $r16 */);
    M2C_ERROR(/* unknown instruction: mtibatl 0x0, $r17 */);
    M2C_ERROR(/* unknown instruction: mtibatu 0x1, $r18 */);
    M2C_ERROR(/* unknown instruction: mtibatl 0x1, $r19 */);
    M2C_ERROR(/* unknown instruction: mtibatu 0x2, $r20 */);
    M2C_ERROR(/* unknown instruction: mtibatl 0x2, $r21 */);
    M2C_ERROR(/* unknown instruction: mtibatu 0x3, $r22 */);
    M2C_ERROR(/* unknown instruction: mtibatl 0x3, $r23 */);
    M2C_ERROR(/* unknown instruction: mtdbatu 0x0, $r24 */);
    M2C_ERROR(/* unknown instruction: mtdbatl 0x0, $r25 */);
    M2C_ERROR(/* unknown instruction: mtdbatu 0x1, $r26 */);
    M2C_ERROR(/* unknown instruction: mtdbatl 0x1, $r27 */);
    M2C_ERROR(/* unknown instruction: mtdbatu 0x2, $r28 */);
    M2C_ERROR(/* unknown instruction: mtdbatl 0x2, $r29 */);
    M2C_ERROR(/* unknown instruction: mtdbatu 0x3, $r30 */);
    M2C_ERROR(/* unknown instruction: mtdbatl 0x3, $r31 */);
    M2C_ERROR(/* unknown instruction: mtsdr1 $r22 */);
    M2C_ERROR(/* unknown instruction: mtdar $r23 */);
    M2C_ERROR(/* unknown instruction: mtdsisr $r24 */);
    M2C_ERROR(/* unknown instruction: mtsprg 0x0, $r25 */);
    M2C_ERROR(/* unknown instruction: mtsprg 0x1, $r26 */);
    M2C_ERROR(/* unknown instruction: mtsprg 0x2, $r27 */);
    M2C_ERROR(/* unknown instruction: mtsprg 0x3, $r28 */);
    M2C_ERROR(/* unknown instruction: mtspr IABR, $r30 */);
    M2C_ERROR(/* unknown instruction: mtear $r31 */);
}
