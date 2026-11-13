#include <dolphin/ai.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/hw_regs.h>
#include "__gx.h"


extern u8 *lbl_80386700;
extern u8 *lbl_80386704;

/* The AI callback stack-switch helper the SDK ships as `static asm void
 * __AICallbackStackSwitch` (src/sdk/ai/ai.c); this TU is that function's own
 * split, so the asm block keeps its shipped name and the preprocessor renames
 * it to the split's symbol. */
#define __AICallbackStackSwitch fn_80143DA8
asm void __AICallbackStackSwitch(register void* cb) {
    nofralloc
    mflr r0
    stw r0, 0x4(r1)
    stwu r1, -0x18(r1)
    stw r31, 0x14(r1)
    mr r31, r3
    lis r5, lbl_80386704@ha
    addi r5, r5, lbl_80386704@l
    stw r1, 0x0(r5)
    lis r5, lbl_80386700@ha
    addi r5, r5, lbl_80386700@l
    lwz r1, 0x0(r5)
    subi r1, r1, 0x8
    mtlr r31
    blrl
    lis r5, lbl_80386704@ha
    addi r5, r5, lbl_80386704@l
    lwz r1, 0x0(r5)
    lwz r0, 0x1c(r1)
    lwz r31, 0x14(r1)
    addi r1, r1, 0x18
    mtlr r0
    blr
}
