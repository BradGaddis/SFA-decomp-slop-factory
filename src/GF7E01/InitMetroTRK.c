#include "types.h"

extern u8 gTRKCPUState[];
extern u8 _db_stack_addr[];
extern void TRKSaveExtended1Block(void);
extern int InitMetroTRKCommTable(u32 id);
extern void TRK_main(void);

/* MetroTRK debug-monitor entry: save the interrupted context into
 * gTRKCPUState, hand the extended register block to TRKSaveExtended1Block,
 * switch to the debug stack and dispatch through the comm table. */
asm void InitMetroTRK(void) {
    nofralloc
    subi r1, r1, 0x4
    stw r3, 0x0(r1)
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    stmw r0, 0x0(r3)
    lwz r4, 0x0(r1)
    addi r1, r1, 0x4
    stw r1, 0x4(r3)
    stw r4, 0xc(r3)
    mflr r4
    stw r4, 0x84(r3)
    stw r4, 0x80(r3)
    mfcr r4
    stw r4, 0x88(r3)
    mfmsr r4
    ori r3, r4, 0x8000
    xori r3, r3, 0x8000
    mtmsr r3
    mtsrr1 r4
    bl TRKSaveExtended1Block
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    lmw r0, 0x0(r3)
    li r0, 0x0
    mtspr IABR, r0
    mtspr DABR, r0
    lis r1, _db_stack_addr@h
    ori r1, r1, _db_stack_addr@l
    mr r3, r5
    bl InitMetroTRKCommTable
    cmpwi r3, 0x1
    bne lbl_801ED810
    lwz r4, 0x84(r3)
    mtlr r4
    lmw r0, 0x0(r3)
    blr
lbl_801ED810:
    b TRK_main
}
