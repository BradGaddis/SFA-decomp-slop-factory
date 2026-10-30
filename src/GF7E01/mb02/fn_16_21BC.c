#include "types.h"

extern void fn_80024194();

asm void fn_16_21BC(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x20
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    lwz r0, 0xe8(r3)
    cmpwi r0, 0x2
    beq L_00002274
    bge L_000021F4
    cmpwi r0, 0x0
    beq L_00002200
    bge L_00002258
    b L_000022BC
    L_000021F4:
    cmpwi r0, 0x4
    beq L_00002290
    b L_000022BC
    L_00002200:
    lwz r0, 0xe4(r3)
    li r4, 0x0
    lwz r6, 0xe0(r3)
    mulli r5, r0, 0x70
    addi r5, r5, 0x120
    add r5, r6, r5
    lfs f0, 0x0(r5)
    stfs f0, 0x80(r3)
    lfs f0, 0x4(r5)
    stfs f0, 0x84(r3)
    lfs f0, 0x8(r5)
    stfs f0, 0x88(r3)
    lwz r0, 0xe4(r3)
    lwz r5, 0xe0(r3)
    mulli r0, r0, 0x70
    add r5, r5, r0
    lwz r0, 0x174(r5)
    stw r0, 0x94(r3)
    lbz r0, 0xb0(r3)
    rlwimi r0, r4, 7, 24, 24
    stb r0, 0xb0(r3)
    b L_000022BC
    L_00002258:
    lwz r0, 0xe4(r3)
    lwz r4, 0xe0(r3)
    mulli r0, r0, 0x70
    add r4, r4, r0
    lwz r0, 0x16c(r4)
    stw r0, 0x90(r3)
    b L_000022BC
    L_00002274:
    lwz r0, 0xe4(r3)
    lwz r4, 0xe0(r3)
    mulli r0, r0, 0x70
    add r4, r4, r0
    lwz r0, 0x170(r4)
    stw r0, 0x90(r3)
    b L_000022BC
    L_00002290:
    lwz r0, 0xe4(r3)
    addi r4, r1, 0x10
    lwz r5, 0xe0(r3)
    mulli r0, r0, 0x70
    add r5, r5, r0
    lwz r0, 0x16c(r5)
    lwz r5, 0x170(r5)
    subfic r0, r0, 0x4000
    subf r0, r5, r0
    stw r0, 0x90(r3)
    bl fn_80024194
    L_000022BC:
    lwz r10, 0x0(r1)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
