#include <dolphin.h>
#include <dolphin/ax.h>
#include <dolphin/axfx.h>

extern double lbl_8038AA40;
extern f32 lbl_80268830[];

asm void fn_8014ACD4(register AXFX_CHORUS_SRCINFO* src) {
    nofralloc
	stwu r1, -64(r1)
	stmw r26, 40(r1)
	lwz r4,  AXFX_CHORUS_SRCINFO.posLo(src)
	lwz r5,  AXFX_CHORUS_SRCINFO.posHi(src)
	lwz r6,  AXFX_CHORUS_SRCINFO.pitchLo(src)
	lwz r8,  AXFX_CHORUS_SRCINFO.trigger(src)
	lwz r7,  AXFX_CHORUS_SRCINFO.target(src)
	lwz r31, AXFX_CHORUS_SRCINFO.smpBase(src)
	lwz r30, AXFX_CHORUS_SRCINFO.dest(src)
	lwz r9,  AXFX_CHORUS_SRCINFO.old(src)
	lis r10, 0x4330
	stw r10, 8(r1)
	stw r10, 16(r1)
	stw r10, 24(r1)
	stw r10, 32(r1)
	lis r10, lbl_8038AA40@ha
	lfd f9, lbl_8038AA40@l(r10)
	slwi r10, r5, 2
	lwz r11, 0(r9)
	lwz r29, 4(r9)
	lwz r28, 8(r9)
	lwzx r27, r31, r10
	xoris r11, r11, 0x8000
	xoris r29, r29, 0x8000
	stw r11, 12(r1)
	xoris r28, r28, 0x8000
	stw r29, 20(r1)
	xoris r27, r27, 0x8000
	stw r28, 28(r1)
	lfd f1, 8(r1)
	stw r27, 36(r1)
	lfd f2, 16(r1)
	fsubs f1, f1, f9
	lfd f3, 24(r1)
	fsubs f2, f2, f9
	lfd f4, 32(r1)
	fsubs f3, f3, f9
	fsubs f4, f4, f9
	li r26, -4
	lis r12, lbl_80268830@ha
	addi r12, r12, lbl_80268830@l
	li r9, 160
	mtctr r9
L_00000244:
	rlwinm r10, r4, 7, 21, 27
	addc r4, r4, r6
	add r10, r10, r12
	mcrxr cr0
	addi r5, r5, 1
	lfs f5, 0(r10)
	beq L_000002C0
	lfs f6, 4(r10)
	fmuls f10, f1, f5
	cmpw r5, r8
	fmr f1, f2
	lfs f7, 8(r10)
	fmadds f10, f2, f6, f10
	fmr f2, f3
	lfs f8, 12(r10)
	fmadds f10, f3, f7, f10
	addi r30, r30, 4
	fmr f3, f4
	bne+ L_00000294
	mr r5, r7
L_00000294:
	fmadds f10, f4, f8, f10
	slwi r9, r5, 2
	bdz L_00000344
	lwzx r10, r9, r31
	fctiwz f10, f10
	xoris r10, r10, 0x8000
	stw r10, 12(r1)
	stfiwx f10, r26, r30
	lfd f4, 8(r1)
	fsubs f4, f4, f9
	b L_00000244
L_000002C0:
	cmpw r5, r8
	lfs f6, 4(r10)
	bne+ L_000002D0
	mr r5, r7
L_000002D0:
	slwi r11, r5, 2
	addi r5, r5, 1
	lwzx r29, r11, r31
	fmuls f10, f1, f5
	cmpw r5, r8
	xoris r29, r29, 0x8000
	fmr f1, f3
	lfs f7, 8(r10)
	stw r29, 12(r1)
	fmadds f10, f2, f6, f10
	lfs f8, 12(r10)
	fmadds f10, f3, f7, f10
	lfd f3, 8(r1)
	fmr f2, f4
	addi r30, r30, 4
	fsubs f3, f3, f9
	bne+ L_00000318
	mr r5, r7
L_00000318:
	fmadds f10, f4, f8, f10
	slwi r9, r5, 2
	bdz L_00000344
	lwzx r10, r9, r31
	fctiwz f10, f10
	xoris r10, r10, 0x8000
	stw r10, 12(r1)
	stfiwx f10, r26, r30
	lfd f4, 8(r1)
	fsubs f4, f4, f9
	b L_00000244
L_00000344:
	fctiwz f10, f10
	stfiwx f10, r26, r30
	lwz r9, AXFX_CHORUS_SRCINFO.old(src)
	fctiwz f1, f1
	fctiwz f2, f2
	fctiwz f3, f3
	stfiwx f1, r0, r9
	addi r10, r9, 4
	stfiwx f2, r0, r10
	addi r10, r9, 8
	stfiwx f3, r0, r10
	stw r4, AXFX_CHORUS_SRCINFO.posLo(src)
	stw r5, AXFX_CHORUS_SRCINFO.posHi(src)
	lmw r26, 40(r1)
	addi r1, r1, 64
	blr
}
