#include "types.h"

extern void TRKInterruptHandler(u32);

asm void TRKLoadContext(register void* context, register u32 exception) {
    nofralloc
    lwz     r0, 0x0(r3)
    lwz     r1, 0x4(r3)
    lwz     r2, 0x8(r3)
    lhz     r5, 0x1A2(r3)
    rlwinm. r6, r5, 0, 30, 30
    beq     lbl_no_exc
    rlwinm  r5, r5, 0, 31, 29
    sth     r5, 0x1A2(r3)
    lmw     r5, 0x14(r3)
    b       lbl_restore
lbl_no_exc:
    lmw     r13, 0x34(r3)
lbl_restore:
    mr      r31, r3
    mr      r3, r4
    lwz     r4, 0x80(r31)
    mtcrf   255, r4
    lwz     r4, 0x84(r31)
    mtlr    r4
    lwz     r4, 0x88(r31)
    mtctr   r4
    lwz     r4, 0x8C(r31)
    mtxer   r4
    mfmsr   r4
    rlwinm  r4, r4, 0, 17, 15
    rlwinm  r4, r4, 0, 31, 29
    mtmsr   r4
    mtsprg  1, r2
    lwz     r4, 0xC(r31)
    mtsprg  2, r4
    lwz     r4, 0x10(r31)
    mtsprg  3, r4
    lwz     r2, 0x198(r31)
    lwz     r4, 0x19C(r31)
    lwz     r31, 0x7C(r31)
    b       TRKInterruptHandler
}
