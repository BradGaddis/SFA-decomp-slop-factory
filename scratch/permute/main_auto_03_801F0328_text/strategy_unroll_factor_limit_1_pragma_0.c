#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 sp78;
extern u32 sp74;
extern u32 sp70;
extern u32 sp80;

extern M2C_UNK arg_sp0;
u32 fn_801F0328(u32 arg0, u32 arg1, u32 arg2) {
    u32 temp_r3;

    M2C_ERROR(/* unknown instruction: mtcrf 0xff, $r0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f14, $zero, $r7, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f15, $zero, $r7, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f16, $zero, $r7, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f17, $zero, $r7, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f18, $zero, $r7, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f19, $zero, $r7, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f20, $zero, $r7, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f21, $zero, $r7, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f22, $zero, $r7, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f23, $zero, $r7, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f24, $zero, $r7, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f25, $zero, $r7, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f26, $zero, $r7, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f27, $zero, $r7, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f28, $zero, $r7, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f29, $zero, $r7, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f30, $zero, $r7, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_lx $f31, $zero, $r7, 0x0, qr0 */);
    temp_r3 = *M2C_FIELD(arg0, u32 **, 0x284);
    arg_sp0 = temp_r3;
    return temp_r3;
}

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0xf8, 0xfc, 0x108, 0x10c, 0x118, 0x11c, 0x128, 0x12c, 0x138, 0x13c, 0x148, 0x14c, 0x158, 0x15c, 0x168, 0x16c, 0x178, 0x17c, 0x188, 0x18c, 0x198, 0x19c, 0x1a8, 0x1ac, 0x1b8, 0x1bc, 0x1c8, 0x1cc, 0x1d8, 0x1dc, 0x1e8, 0x1ec, 0x1f8, 0x1fc, 0x208, 0x20c, 0x24c, 0x250, 0x254, 0x258, 0x25c, 0x260, 0x264, 0x268, 0x26c, 0x270, 0x274, 0x278, 0x27c, 0x280, 0x284, 0x288, 0x28c, 0x290, 0x294], gap at: 0x100. */
void fn_801F042C(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp2B4;
    s32 sp2B0;
    s32 sp2AC;
    u32 sp0;
    void *sp2A4;
    void *sp29C;
    s32 sp298;
    M2C_UNK sp18;
    s32 sp10;
    s32 spC;
    s32 sp8;

    s32 sp2A8;
    *((s32 *) &sp8) = arg0;
    *((s32 *) &spC) = arg1;
    *((s32 *) &sp10) = arg2;
    M2C_ERROR(/* unknown instruction: psq_stx $f14, $zero, $r3, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_stx $f15, $zero, $r3, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_stx $f16, $zero, $r3, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_stx $f17, $zero, $r3, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_stx $f18, $zero, $r3, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_stx $f19, $zero, $r3, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_stx $f20, $zero, $r3, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_stx $f21, $zero, $r3, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_stx $f22, $zero, $r3, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_stx $f23, $zero, $r3, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_stx $f24, $zero, $r3, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_stx $f25, $zero, $r3, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_stx $f26, $zero, $r3, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_stx $f27, $zero, $r3, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_stx $f28, $zero, $r3, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_stx $f29, $zero, $r3, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_stx $f30, $zero, $r3, 0x0, qr0 */);
    M2C_ERROR(/* unknown instruction: psq_stx $f31, $zero, $r3, 0x0, qr0 */);
    sp298 = M2C_ERROR(/* unknown instruction: mfcr $r3 */);
    sp29C = (void *) (sp0);
    sp2A4 = (void *) (sp0);
    sp2A8 = M2C_FIELD(sp0, s32 *, 4);
    sp2AC = arg0;
    sp2B0 = spC;
    sp2B4 = sp10;
    fn_801F05B4((u32) &sp18);
}
