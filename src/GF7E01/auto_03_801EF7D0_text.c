/* Metrowerks C++ runtime: pointer-to-member-function helpers.  The shipped
   build carries these as hand-written assembly (MSL ptmf support), so the
   reconstruction keeps them as asm blocks and only the symbol names are the
   split's.  The MSL names are __ptmf_test / __ptmf_scall / __ptmf_rcall; the
   preprocessor renames two of them to the split's address-based symbols. */

#define __ptmf_test fn_801EF7D0
#define __ptmf_rcall fn_801EF828

asm void __ptmf_test(void) {
    nofralloc
    lwz r5, 0x0(r3)
    lwz r6, 0x4(r3)
    lwz r7, 0x8(r3)
    li r3, 1
    cmpwi r5, 0
    cmpwi cr6, r6, 0
    cmpwi cr7, r7, 0
    bnelr
    bnelr cr6
    bnelr cr7
    li r3, 0
    blr
}

asm void __ptmf_scall(void) {
    nofralloc
    lwz r0, 0x0(r12)
    lwz r11, 0x4(r12)
    lwz r12, 0x8(r12)
    add r3, r3, r0
    cmpwi r11, 0
    blt L_801EF820
    lwzx r12, r3, r12
    lwzx r12, r12, r11
L_801EF820:
    mtctr r12
    bctr
}

asm void __ptmf_rcall(void) {
    nofralloc
    lwz r0, 0x0(r12)
    lwz r11, 0x4(r12)
    lwz r12, 0x8(r12)
    add r4, r4, r0
    cmpwi r11, 0
    blt L_801EF848
    lwzx r12, r4, r12
    lwzx r12, r12, r11
L_801EF848:
    mtctr r12
    bctr
}
