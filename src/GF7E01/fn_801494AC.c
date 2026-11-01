/* reverb_hi.c: shipped SDK source, reproduced as the retail object fn_801494AC.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/ax.h>
#include <dolphin/axfx.h>
#include <dolphin/os.h>

#define DoCrossTalk fn_801494AC
#define i2fMagic lbl_8038A9F0
#define value1_0 lbl_8038A9F8
extern const  double i2fMagic;
extern const  f32 value1_0;

asm void DoCrossTalk(register s32* l, register s32* r, register f32 cross, register f32 invcross) {
    nofralloc
	stwu r1, -48(r1)
	stfd f14, 40(r1)
	lis r5, i2fMagic@ha
	lfd f0, i2fMagic@l(r5)
	lis r5, 0x4330 // 176.0f (0x43300000)
	stw r5, 8(r1)
	stw r5, 16(r1)
	stw r5, 24(r1)
	stw r5, 32(r1)
	ps_merge00 f3, invcross, cross
	ps_merge00 f4, cross, invcross
	lis r5, value1_0@ha
	lfs f5, value1_0@l(r5)
	li r5, 79
	mtctr r5
	li r10, -8
	li r11, -4
	ps_muls0 f4, f4, f5
	lwz r6, 0(l)
	lwz r7, 0(r)
	xoris r6, r6, 0x8000
	lwz r8, 4(l)
	xoris r7, r7, 0x8000
	lwz r9, 4(r)
	xoris r8, r8, 0x8000
	stw r6, 12(r1)
	xoris r9, r9, 0x8000
	stw r7, 20(r1)
	stw r8, 28(r1)
	stw r9, 36(r1)
	lfd f5, 8(r1)
	lfd f6, 16(r1)
	fsubs f5, f5, f0
	lfd f7, 24(r1)
	fsubs f6, f6, f0
	lfd f8, 32(r1)
	fsubs f7, f7, f0
	fsubs f8, f8, f0
loop:
	ps_merge00 f9, f5, f6
	lwzu r6, 8(l)
	ps_merge00 f10, f7, f8
	lwzu r7, 8(r)
	xoris r6, r6, 0x8000
	lwz r8, 4(l)
	ps_mul f11, f9, f3
	xoris r7, r7, 0x8000
	ps_mul f12, f9, f4
	lwz r9, 4(r)
	ps_mul f13, f10, f3
	xoris r8, r8, 0x8000
	ps_mul f14, f10, f4
	stw r6, 12(r1)
	ps_sum0 f11, f11, f11, f11
	xoris r9, r9, 0x8000
	ps_sum0 f12, f12, f12, f12
	stw r7, 20(r1)
	ps_sum0 f13, f13, f13, f13
	stw r8, 28(r1)
	ps_sum0 f14, f14, f14, f14
	stw r9, 36(r1)
	fctiw f11, f11
	lfd f5, 8(r1)
	fctiw f12, f12
	lfd f6, 16(r1)
	fctiw f13, f13
	fsubs f5, f5, f0
	fctiw f14, f14
	lfd f7, 24(r1)
	stfiwx f11, r10, l
	fsubs f6, f6, f0
	stfiwx f12, r10, r
	lfd f8, 32(r1)
	stfiwx f13, r11, l
	fsubs f7, f7, f0
	stfiwx f14, r11, r
	fsubs f8, f8, f0
	bdnz loop
	ps_merge00 f9, f5, f6
	addi l, l, 8
	ps_merge00 f10, f7, f8
	addi r, r, 8
	ps_mul f11, f9, f3
	ps_mul f12, f9, f4
	ps_mul f13, f10, f3
	ps_mul f14, f10, f4
	ps_sum0 f11, f11, f11, f11
	ps_sum0 f12, f12, f12, f12
	ps_sum0 f13, f13, f13, f13
	ps_sum0 f14, f14, f14, f14
	fctiw f11, f11
	fctiw f12, f12
	fctiw f13, f13
	fctiw f14, f14
	stfiwx f11, r10, l
	stfiwx f12, r10, r
	stfiwx f13, r11, l
	stfiwx f14, r11, r
	lfd f14, 40(r1)
	addi r1, r1, 48
	blr
}
