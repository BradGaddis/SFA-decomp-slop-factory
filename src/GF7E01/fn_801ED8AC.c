#include "types.h"

extern u32 ARGetDMAStatus(void);
extern u32 fn_80144394(void);
extern void __ARClearInterrupt(void);
extern s32 fn_80144064(u32, u32, u32, u32);
extern void fn_80003488(u32, u32, u32);

asm void fn_801ED8AC(void) {
    nofralloc
    clrlwi r11, r1, 27
    mr r12, r1
    subfic r11, r11, -0x80
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stmw r23, -0x24(r12)
    mr r31, r4
    cmplwi r31, 0x4000
    mr r30, r3
    mr r23, r5
    blt L_801EDA80
    lwz r4, 0x0(r23)
    lis r0, 0x800
    add r3, r31, r4
    cmplw r3, r0
    ble L_801ED8F4
    b L_801EDA80
L_801ED8F4:
    clrlwi r0, r31, 27
    clrrwi r27, r31, 5
    add r26, r4, r0
    li r24, 0x0
    addi r0, r26, 0x1f
    clrrwi r26, r0, 5
    cmplwi r26, 0x0
    addi r3, r26, 0x1f
    srwi r3, r3, 5
    ble L_801ED984
    srwi. r0, r3, 3
    mtctr r0
    beq L_801ED974
L_801ED928:
    dcbf r24, r30
    addi r24, r24, 0x20
    dcbf r24, r30
    addi r24, r24, 0x20
    dcbf r24, r30
    addi r24, r24, 0x20
    dcbf r24, r30
    addi r24, r24, 0x20
    dcbf r24, r30
    addi r24, r24, 0x20
    dcbf r24, r30
    addi r24, r24, 0x20
    dcbf r24, r30
    addi r24, r24, 0x20
    dcbf r24, r30
    addi r24, r24, 0x20
    bdnz L_801ED928
    andi. r3, r3, 0x7
    beq L_801ED984
L_801ED974:
    mtctr r3
L_801ED978:
    dcbf r24, r30
    addi r24, r24, 0x20
    bdnz L_801ED978
L_801ED984:
    bl ARGetDMAStatus
    cmplwi r3, 0x0
    bne L_801ED984
    bl fn_80144394
    clrlwi. r24, r31, 27
    mr r29, r3
    lis r25, 0x800
    beq L_801ED9E8
    addi r28, r1, 0x20
    mr r25, r27
    dcbi r0, r28
    bl __ARClearInterrupt
    mr r4, r28
    mr r5, r27
    li r3, 0x1
    li r6, 0x20
    bl fn_80144064
L_801ED9C8:
    bl fn_80144394
    clrlwi. r0, r3, 16
    beq L_801ED9C8
    mr r3, r30
    mr r5, r24
    addi r4, r1, 0x20
    bl fn_80003488
    dcbf r0, r30
L_801ED9E8:
    lwz r0, 0x0(r23)
    add r31, r31, r0
    clrlwi. r24, r31, 27
    beq L_801EDA4C
    clrrwi r23, r31, 5
    cmplw r23, r25
    beq L_801EDA30
    addi r28, r1, 0x20
    dcbi r0, r28
    bl __ARClearInterrupt
    mr r4, r28
    mr r5, r23
    li r3, 0x1
    li r6, 0x20
    bl fn_80144064
L_801EDA24:
    bl fn_80144394
    clrlwi. r0, r3, 16
    beq L_801EDA24
L_801EDA30:
    add r25, r30, r31
    addi r4, r1, 0x20
    mr r3, r25
    subfic r5, r24, 0x20
    add r4, r4, r24
    bl fn_80003488
    dcbf r0, r25
L_801EDA4C:
    sync
    bl __ARClearInterrupt
    mr r4, r30
    mr r5, r27
    mr r6, r26
    li r3, 0x0
    bl fn_80144064
    clrlwi. r0, r29, 16
    bne L_801EDA80
L_801EDA70:
    bl fn_80144394
    clrlwi. r0, r3, 16
    beq L_801EDA70
    bl __ARClearInterrupt
L_801EDA80:
    lwz r10, 0x0(r1)
    lmw r23, -0x24(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
