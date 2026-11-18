#include "types.h"

/* m2c lift failed: multi-function translation unit: a single-body lift cannot represent it (needs the TU path).
 * Raw disassembly follows for hand-authoring. */
/*
 * .include "macros.inc"
 * .file "tu_12_E8CC"
 * 
 * # 0x0000E8CC..0x0000F2D8 | size: 0xA0C
 * .text
 * .balign 4
 * 
 * # .text:0x0 | 0xE8CC | size: 0x3D0
 * .fn fn_12_E8CC, global
 * /* 0000E8CC 0000E9A0  54 2B 07 3E *\/	clrlwi r11, r1, 28
 * /* 0000E8D0 0000E9A4  7C 2C 0B 78 *\/	mr r12, r1
 * /* 0000E8D4 0000E9A8  21 6B FE 80 *\/	subfic r11, r11, -0x180
 * /* 0000E8D8 0000E9AC  7C 21 59 6E *\/	stwux r1, r1, r11
 * /* 0000E8DC 0000E9B0  7C 08 02 A6 *\/	mflr r0
 * /* 0000E8E0 0000E9B4  90 0C 00 04 *\/	stw r0, 0x4(r12)
 * /* 0000E8E4 0000E9B8  93 EC FF FC *\/	stw r31, -0x4(r12)
 * /* 0000E8E8 0000E9BC  7C 7F 1B 78 *\/	mr r31, r3
 * /* 0000E8EC 0000E9C0  38 61 00 D0 *\/	addi r3, r1, 0xd0
 * /* 0000E8F0 0000E9C4  93 CC FF F8 *\/	stw r30, -0x8(r12)
 * /* 0000E8F4 0000E9C8  93 AC FF F4 *\/	stw r29, -0xc(r12)
 * /* 0000E8F8 0000E9CC  4B FF 17 09 *\/	bl fn_80106FBC
 * /* 0000E8FC 0000E9D0  80 81 00 F0 *\/	lwz r4, 0xf0(r1)
 * /* 0000E900 0000E9D4  80 01 00 F8 *\/	lwz r0, 0xf8(r1)
 * /* 0000E904 0000E9D8  80 61 00 F4 *\/	lwz r3, 0xf4(r1)
 * /* 0000E908 0000E9DC  1C 84 FF FF *\/	mulli r4, r4, -0x1
 * /* 0000E90C 0000E9E0  3C 63 00 01 *\/	addis r3, r3, 0x1
 * /* 0000E910 0000E9E4  1C 00 FF FF *\/	mulli r0, r0, -0x1
 * /* 0000E914 0000E9E8  90 81 00 F0 *\/	stw r4, 0xf0(r1)
 * /* 0000E918 0000E9EC  38 63 80 00 *\/	addi r3, r3, -0x8000
 * /* 0000E91C 0000E9F0  90 61 00 F4 *\/	stw r3, 0xf4(r1)
 * /* 0000E920 0000E9F4  90 01 00 F8 *\/	stw r0, 0xf8(r1)
 * /* 0000E924 0000E9F8  88 BF 01 0E *\/	lbz r5, 0x10e(r31)
 * /* 0000E928 0000E9FC  7C A0 07 75 *\/	extsb. r0, r5
 * /* 0000E92C 0000EA00  41 82 00 88 *\/	beq .L_0000E9B4
 * /* 0000E930 0000EA04  3C 80 00 00 *\/	lis r4, lbl_12_rodata_6E8@ha
 * /* 0000E934 0000EA08  3C 60 00 00 *\/	lis r3, lbl_80385B08@ha
 * /* 0000E938 0000EA0C  C0 24 00 00 *\/	lfs f1, lbl_12_rodata_6E8@l(r4)
 * /* 0000E93C 0000EA10  7C A0 07 74 *\/	extsb r0, r5
 * /* 0000E940 0000EA14  C0 03 00 00 *\/	lfs f0, lbl_80385B08@l(r3)
 * /* 0000E944 0000EA18  2C 00 00 01 *\/	cmpwi r0, 0x1
 * /* 0000E948 0000EA1C  38 80 FF FF *\/	li r4, -0x1
 * /* 0000E94C 0000EA20  EC 61 00 32 *\/	fmuls f3, f1, f0
 * /* 0000E950 0000EA24  40 82 00 08 *\/	bne .L_0000E958
 * /* 0000E954 0000EA28  38 80 00 01 *\/	li r4, 0x1
 * .L_0000E958:
 * /* 0000E958 0000EA2C  3C 60 43 30 *\/	lis r3, 0x4330
 * /* 0000E95C 0000EA30  80 1F 01 1C *\/	lwz r0, 0x11c(r31)
 * /* 0000E960 0000EA34  6C 84 80 00 *\/	xoris r4, r4, 0x8000
 * /* 0000E964 0000EA38  90 61 01 50 *\/	stw r3, 0x150(r1)
 * /* 0000E968 0000EA3C  3C A0 00 00 *\/	lis r5, lbl_12_rodata_6F8@ha
 * /* 0000E96C 0000EA40  6C 00 80 00 *\/	xoris r0, r0, 0x8000
 * /* 0000E970 0000EA44  90 81 01 54 *\/	stw r4, 0x154(r1)
 * /* 0000E974 0000EA48  C8 45 00 00 *\/	lfd f2, lbl_12_rodata_6F8@l(r5)
 * /* 0000E978 0000EA4C  C8 01 01 50 *\/	lfd f0, 0x150(r1)
 * /* 0000E97C 0000EA50  90 01 01 5C *\/	stw r0, 0x15c(r1)
 * /* 0000E980 0000EA54  EC 20 10 28 *\/	fsubs f1, f0, f2
 * /* 0000E984 0000EA58  90 61 01 58 *\/	stw r3, 0x158(r1)
 * /* 0000E988 0000EA5C  C8 01 01 58 *\/	lfd f0, 0x158(r1)
 * /* 0000E98C 0000EA60  EC 00 10 28 *\/	fsubs f0, f0, f2
 * /* 0000E990 0000EA64  EC 03 00 7A *\/	fmadds f0, f3, f1, f0
 * /* 0000E994 0000EA68  FC 00 00 1E *\/	fctiwz f0, f0
 * /* 0000E998 0000EA6C  D8 01 01 60 *\/	stfd f0, 0x160(r1)
 * /* 0000E99C 0000EA70  80 01 01 64 *\/	lwz r0, 0x164(r1)
 * /* 0000E9A0 0000EA74  90 1F 01 1C *\/	stw r0, 0x11c(r31)
 * /* 0000E9A4 0000EA78  80 61 00 F8 *\/	lwz r3, 0xf8(r1)
 * /* 0000E9A8 0000EA7C  80 1F 01 1C *\/	lwz r0, 0x11c(r31)
 * /* 0000E9AC 0000EA80  7C 03 02 14 *\/	add r0, r3, r0
 * /* 0000E9B0 0000EA84  90 01 00 F8 *\/	stw r0, 0xf8(r1)
 * .L_0000E9B4:
 * /* 0000E9B4 0000EA88  80 01 00 F0 *\/	lwz r0, 0xf0(r1)
 * /* 0000E9B8 0000EA8C  3C 60 00 00 *\/	lis r3, lbl_12_rodata_6EC@ha
 * /* 0000E9BC 0000EA90  38 A3 00 00 *\/	addi r5, r3, lbl_12_rodata_6EC@l
 * /* 0000E9C0 0000EA94  38 61 00 14 *\/	addi r3, r1, 0x14
 * /* 0000E9C4 0000EA98  90 1F 00 90 *\/	stw r0, 0x90(r31)
 * /* 0000E9C8 0000EA9C  38 81 00 10 *\/	addi r4, r1, 0x10
 * /* 0000E9CC 0000EAA0  C0 25 00 00 *\/	lfs f1, 0x0(r5)
 * /* 0000E9D0 0000EAA4  38 A0 00 00 *\/	li r5, 0x0
 * /* 0000E9D4 0000EAA8  80 01 00 F4 *\/	lwz r0, 0xf4(r1)
 * /* 0000E9D8 0000EAAC  38 C0 00 01 *\/	li r6, 0x1
 * /* 0000E9DC 0000EAB0  90 1F 00 94 *\/	stw r0, 0x94(r31)
 * /* 0000E9E0 0000EAB4  80 01 00 F8 *\/	lwz r0, 0xf8(r1)
 * /* 0000E9E4 0000EAB8  90 1F 00 98 *\/	stw r0, 0x98(r31)
 * /* 0000E9E8 0000EABC  80 01 01 3C *\/	lwz r0, 0x13c(r1)
 * /* 0000E9EC 0000EAC0  C0 01 01 40 *\/	lfs f0, 0x140(r1)
 * /* 0000E9F0 0000EAC4  90 01 00 14 *\/	stw r0, 0x14(r1)
 * /* 0000E9F4 0000EAC8  D0 01 00 10 *\/	stfs f0, 0x10(r1)
 * /* 0000E9F8 0000EACC  4B FF 16 09 *\/	bl fn_800F9BA4
 * /* 0000E9FC 0000EAD0  2C 03 00 00 *\/	cmpwi r3, 0x0
 * /* 0000EA00 0000EAD4  40 82 00 30 *\/	bne .L_0000EA30
 * /* 0000EA04 0000EAD8  80 81 00 14 *\/	lwz r4, 0x14(r1)
 * /* 0000EA08 0000EADC  38 61 00 D0 *\/	addi r3, r1, 0xd0
 * /* 0000EA0C 0000EAE0  C0 21 00 10 *\/	lfs f1, 0x10(r1)
 * /* 0000EA10 0000EAE4  4B FF 15 F1 *\/	bl fn_80106DE0
 * /* 0000EA14 0000EAE8  C0 01 00 D0 *\/	lfs f0, 0xd0(r1)
 * /* 0000EA18 0000EAEC  D0 1F 00 80 *\/	stfs f0, 0x80(r31)
 * /* 0000EA1C 0000EAF0  C0 01 00 D4 *\/	lfs f0, 0xd4(r1)
 * /* 0000EA20 0000EAF4  D0 1F 00 84 *\/	stfs f0, 0x84(r31)
 * /* 0000EA24 0000EAF8  C0 01 00 D8 *\/	lfs f0, 0xd8(r1)
 * /* 0000EA28 0000EAFC  D0 1F 00 88 *\/	stfs f0, 0x88(r31)
 * /* 0000EA2C 0000EB00  48 00 00 94 *\/	b .L_0000EAC0
 * .L_0000EA30:
 * /* 0000EA30 0000EB04  3C 60 00 00 *\/	lis r3, lbl_12_rodata_6F0@ha
 * /* 0000EA34 0000EB08  3C 80 00 00 *\/	lis r4, lbl_12_rodata_6F4@ha
 * /* 0000EA38 0000EB0C  38 A3 00 00 *\/	addi r5, r3, lbl_12_rodata_6F0@l
 * /* 0000EA3C 0000EB10  C0 04 00 00 *\/	lfs f0, lbl_12_rodata_6F4@l(r4)
 * /* 0000EA40 0000EB14  C0 25 00 00 *\/	lfs f1, 0x0(r5)
 * /* 0000EA44 0000EB18  38 61 00 50 *\/	addi r3, r1, 0x50
 * /* 0000EA48 0000EB1C  D0 01 00 28 *\/	stfs f0, 0x28(r1)
 * /* 0000EA4C 0000EB20  D0 21 00 20 *\/	stfs f1, 0x20(r1)
 * /* 0000EA50 0000EB24  D0 21 00 24 *\/	stfs f1, 0x24(r1)
 * /* 0000EA54 0000EB28  4B FF 15 AD *\/	bl fn_80106FBC
 * /* 0000EA58 0000EB2C  80 A1 00 70 *\/	lwz r5, 0x70(r1)
 * /* 0000EA5C 0000EB30  38 61 00 2C *\/	addi r3, r1, 0x2c
 * /* 0000EA60 0000EB34  80 C1 00 74 *\/	lwz r6, 0x74(r1)
 * /* 0000EA64 0000EB38  38 81 00 18 *\/	addi r4, r1, 0x18
 * /* 0000EA68 0000EB3C  80 01 00 78 *\/	lwz r0, 0x78(r1)
 * /* 0000EA6C 0000EB40  B0 A1 00 18 *\/	sth r5, 0x18(r1)
 * /* 0000EA70 0000EB44  38 A0 00 05 *\/	li r5, 0x5
 * /* 0000EA74 0000EB48  B0 C1 00 1A *\/	sth r6, 0x1a(r1)
 * /* 0000EA78 0000EB4C  B0 01 00 1C *\/	sth r0, 0x1c(r1)
 * /* 0000EA7C 0000EB50  4B FF 15 85 *\/	bl fn_8001295C
 * /* 0000EA80 0000EB54  38 7F 00 80 *\/	addi r3, r31, 0x80
 * /* 0000EA84 0000EB58  38 81 00 20 *\/	addi r4, r1, 0x20
 * /* 0000EA88 0000EB5C  38 A1 00 2C *\/	addi r5, r1, 0x2c
 * /* 0000EA8C 0000EB60  4B FF 15 75 *\/	bl fn_800131C4
 * /* 0000EA90 0000EB64  C0 21 00 50 *\/	lfs f1, 0x50(r1)
 * /* 0000EA94 0000EB68  C0 1F 00 80 *\/	lfs f0, 0x80(r31)
 * /* 0000EA98 0000EB6C  EC 01 00 2A *\/	fadds f0, f1, f0
 * /* 0000EA9C 0000EB70  D0 1F 00 80 *\/	stfs f0, 0x80(r31)
 * /* 0000EAA0 0000EB74  C0 21 00 54 *\/	lfs f1, 0x54(r1)
 * /* 0000EAA4 0000EB78  C0 1F 00 84 *\/	lfs f0, 0x84(r31)
 * /* 0000EAA8 0000EB7C  EC 01 00 2A *\/	fadds f0, f1, f0
 * /* 0000EAAC 0000EB80  D0 1F 00 84 *\/	stfs f0, 0x84(r31)
 * /* 0000EAB0 0000EB84  C0 21 00 58 *\/	lfs f1, 0x58(r1)
 * /* 0000EAB4 0000EB88  C0 1F 00 88 *\/	lfs f0, 0x88(r31)
 * /* 0000EAB8 0000EB8C  EC 01 00 2A *\/	fadds f0, f1, f0
 * /* 0000EABC 0000EB90  D0 1F 00 88 *\/	stfs f0, 0x88(r31)
 * .L_0000EAC0:
 * /* 0000EAC0 0000EB94  88 1F 01 0F *\/	lbz r0, 0x10f(r31)
 * /* 0000EAC4 0000EB98  A0 7F 00 08 *\/	lhz r3, 0x8(r31)
 * /* 0000EAC8 0000EB9C  7C 00 07 75 *\/	extsb. r0, r0
 * /* 0000EACC 0000EBA0  7C 60 07 74 *\/	extsb r0, r3
 * /* 0000EAD0 0000EBA4  41 82 00 64 *\/	beq .L_0000EB34
 * /* 0000EAD4 0000EBA8  7C 00 07 75 *\/	extsb. r0, r0
 * /* 0000EAD8 0000EBAC  40 82 00 5C *\/	bne .L_0000EB34
 * /* 0000EADC 0000EBB0  88 1F 01 10 *\/	lbz r0, 0x110(r31)
 * /* 0000EAE0 0000EBB4  7C 00 07 75 *\/	extsb. r0, r0
 * /* 0000EAE4 0000EBB8  40 82 00 28 *\/	bne .L_0000EB0C
 * /* 0000EAE8 0000EBBC  38 7F 01 20 *\/	addi r3, r31, 0x120
 * /* 0000EAEC 0000EBC0  38 80 00 0A *\/	li r4, 0xa
 * /* 0000EAF0 0000EBC4  38 A0 00 01 *\/	li r5, 0x1
 * /* 0000EAF4 0000EBC8  4B FF 15 0D *\/	bl fn_8010E1E4
 * /* 0000EAF8 0000EBCC  3C 60 00 00 *\/	lis r3, lbl_802A2D20@ha
 * /* 0000EAFC 0000EBD0  38 83 00 00 *\/	addi r4, r3, lbl_802A2D20@l
 * /* 0000EB00 0000EBD4  80 64 00 0C *\/	lwz r3, 0xc(r4)
 * /* 0000EB04 0000EBD8  38 03 00 0A *\/	addi r0, r3, 0xa
 * /* 0000EB08 0000EBDC  90 04 00 0C *\/	stw r0, 0xc(r4)
 * .L_0000EB0C:
 * /* 0000EB0C 0000EBE0  38 80 00 00 *\/	li r4, 0x0
 * /* 0000EB10 0000EBE4  98 9F 01 10 *\/	stb r4, 0x110(r31)
 * /* 0000EB14 0000EBE8  88 7F 01 0E *\/	lbz r3, 0x10e(r31)
 * /* 0000EB18 0000EBEC  38 03 00 01 *\/	addi r0, r3, 0x1
 * /* 0000EB1C 0000EBF0  98 1F 01 0E *\/	stb r0, 0x10e(r31)
 * /* 0000EB20 0000EBF4  88 1F 01 0E *\/	lbz r0, 0x10e(r31)
 * /* 0000EB24 0000EBF8  7C 00 07 74 *\/	extsb r0, r0
 * /* 0000EB28 0000EBFC  2C 00 00 03 *\/	cmpwi r0, 0x3
 * /* 0000EB2C 0000EC00  41 80 00 08 *\/	blt .L_0000EB34
 * /* 0000EB30 0000EC04  98 9F 01 0E *\/	stb r4, 0x10e(r31)
 * .L_0000EB34:
 * /* 0000EB34 0000EC08  88 1F 01 13 *\/	lbz r0, 0x113(r31)
 * /* 0000EB38 0000EC0C  7C 00 07 75 *\/	extsb. r0, r0
 * /* 0000EB3C 0000EC10  41 82 00 24 *\/	beq .L_0000EB60
 * /* 0000EB40 0000EC14  A0 1F 00 08 *\/	lhz r0, 0x8(r31)
 * /* 0000EB44 0000EC18  28 00 00 00 *\/	cmplwi r0, 0x0
 * /* 0000EB48 0000EC1C  40 82 00 18 *\/	bne .L_0000EB60
 * /* 0000EB4C 0000EC20  3C 60 00 00 *\/	lis r3, lbl_802B2900@ha
 * /* 0000EB50 0000EC24  7F E4 FB 78 *\/	mr r4, r31
 * /* 0000EB54 0000EC28  38 63 00 00 *\/	addi r3, r3, lbl_802B2900@l
 * /* 0000EB58 0000EC2C  4B FF 14 A9 *\/	bl fn_8003CFD0
 * /* 0000EB5C 0000EC30  48 00 01 20 *\/	b .L_0000EC7C
 * .L_0000EB60:
 * /* 0000EB60 0000EC34  88 1F 01 11 *\/	lbz r0, 0x111(r31)
 * /* 0000EB64 0000EC38  7C 00 07 75 *\/	extsb. r0, r0
 * /* 0000EB68 0000EC3C  41 82 00 18 *\/	beq .L_0000EB80
 * /* 0000EB6C 0000EC40  A0 1F 00 08 *\/	lhz r0, 0x8(r31)
 * /* 0000EB70 0000EC44  28 00 00 00 *\/	cmplwi r0, 0x0
 * /* 0000EB74 0000EC48  40 82 00 0C *\/	bne .L_0000EB80
 * /* 0000EB78 0000EC4C  38 00 00 00 *\/	li r0, 0x0
 * /* 0000EB7C 0000EC50  98 1F 01 11 *\/	stb r0, 0x111(r31)
 * .L_0000EB80:
 * /* 0000EB80 0000EC54  3C 60 00 00 *\/	lis r3, lbl_802A2B60@ha
 * /* 0000EB84 0000EC58  38 63 00 00 *\/	addi r3, r3, lbl_802A2B60@l
 * /* 0000EB88 0000EC5C  A8 03 00 18 *\/	lha r0, 0x18(r3)
 * /* 0000EB8C 0000EC60  2C 00 00 00 *\/	cmpwi r0, 0x0
 * /* 0000EB90 0000EC64  41 81 00 10 *\/	bgt .L_0000EBA0
 * /* 0000EB94 0000EC68  38 00 00 01 *\/	li r0, 0x1
 * /* 0000EB98 0000EC6C  98 1F 01 11 *\/	stb r0, 0x111(r31)
 * /* 0000EB9C 0000EC70  98 1F 01 13 *\/	stb r0, 0x113(r31)
 * .L_0000EBA0:
 * /* 0000EBA0 0000EC74  38 61 00 D0 *\/	addi r3, r1, 0xd0
 * /* 0000EBA4 0000EC78  4B FF 14 5D *\/	bl fn_80106FBC
 * /* 0000EBA8 0000EC7C  88 1F 01 12 *\/	lbz r0, 0x112(r31)
 * /* 0000EBAC 0000EC80  7C 00 07 75 *\/	extsb. r0, r0
 * /* 0000EBB0 0000EC84  41 82 00 38 *\/	beq .L_0000EBE8
 * /* 0000EBB4 0000EC88  80 61 01 3C *\/	lwz r3, 0x13c(r1)
 * /* 0000EBB8 0000EC8C  A8 1F 01 14 *\/	lha r0, 0x114(r31)
 * /* 0000EBBC 0000EC90  7C 03 00 00 *\/	cmpw r3, r0
 * /* 0000EBC0 0000EC94  41 80 00 64 *\/	blt .L_0000EC24
 * /* 0000EBC4 0000EC98  C0 21 01 40 *\/	lfs f1, 0x140(r1)
 * /* 0000EBC8 0000EC9C  C0 1F 01 18 *\/	lfs f0, 0x118(r31)
 * /* 0000EBCC 0000ECA0  FC 01 00 40 *\/	fcmpo cr0, f1, f0
 * /* 0000EBD0 0000ECA4  4C 41 13 82 *\/	cror eq, gt, eq
 * /* 0000EBD4 0000ECA8  40 82 00 50 *\/	bne .L_0000EC24
 * /* 0000EBD8 0000ECAC  38 00 00 01 *\/	li r0, 0x1
 * /* 0000EBDC 0000ECB0  98 1F 01 11 *\/	stb r0, 0x111(r31)
 * /* 0000EBE0 0000ECB4  98 1F 01 13 *\/	stb r0, 0x113(r31)
 * /* 0000EBE4 0000ECB8  48 00 00 40 *\/	b .L_0000EC24
 * .L_0000EBE8:
 * /* 0000EBE8 0000ECBC  88 1F 00 FE *\/	lbz r0, 0xfe(r31)
 * /* 0000EBEC 0000ECC0  2C 00 00 01 *\/	cmpwi r0, 0x1
 * /* 0000EBF0 0000ECC4  40 82 00 14 *\/	bne .L_0000EC04
 * /* 0000EBF4 0000ECC8  38 00 00 01 *\/	li r0, 0x1
 * /* 0000EBF8 0000ECCC  98 1F 01 11 *\/	stb r0, 0x111(r31)
 * /* 0000EBFC 0000ECD0  98 1F 01 13 *\/	stb r0, 0x113(r31)
 * /* 0000EC00 0000ECD4  48 00 00 24 *\/	b .L_0000EC24
 * .L_0000EC04:
 * /* 0000EC04 0000ECD8  A8 7F 01 0C *\/	lha r3, 0x10c(r31)
 * /* 0000EC08 0000ECDC  80 01 01 3C *\/	lwz r0, 0x13c(r1)
 * /* 0000EC0C 0000ECE0  7C 03 00 50 *\/	subf r0, r3, r0
 * /* 0000EC10 0000ECE4  2C 00 00 04 *\/	cmpwi r0, 0x4
 * /* 0000EC14 0000ECE8  40 81 00 10 *\/	ble .L_0000EC24
 * /* 0000EC18 0000ECEC  38 00 00 01 *\/	li r0, 0x1
 * /* 0000EC1C 0000ECF0  98 1F 01 11 *\/	stb r0, 0x111(r31)
 * /* 0000EC20 0000ECF4  98 1F 01 13 *\/	stb r0, 0x113(r31)
 * .L_0000EC24:
 * /* 0000EC24 0000ECF8  88 1F 01 11 *\/	lbz r0, 0x111(r31)
 * /* 0000EC28 0000ECFC  7C 00 07 75 *\/	extsb. r0, r0
 * /* 0000EC2C 0000ED00  40 82 00 50 *\/	bne .L_0000EC7C
 * /* 0000EC30 0000ED04  A0 1F 00 08 *\/	lhz r0, 0x8(r31)
 * /* 0000EC34 0000ED08  28 00 00 00 *\/	cmplwi r0, 0x0
 * /* 0000EC38 0000ED0C  40 82 00 44 *\/	bne .L_0000EC7C
 * /* 0000EC3C 0000ED10  3B A0 00 00 *\/	li r29, 0x0
 * /* 0000EC40 0000ED14  3B C0 00 01 *\/	li r30, 0x1
 * .L_0000EC44:
 * /* 0000EC44 0000ED18  88 1F 01 0E *\/	lbz r0, 0x10e(r31)
 * /* 0000EC48 0000ED1C  7F E3 FB 78 *\/	mr r3, r31
 * /* 0000EC4C 0000ED20  7F A4 07 74 *\/	extsb r4, r29
 * /* 0000EC50 0000ED24  7C 05 07 74 *\/	extsb r5, r0
 * /* 0000EC54 0000ED28  48 00 00 49 *\/	bl fn_12_EC9C
 * /* 0000EC58 0000ED2C  28 03 00 00 *\/	cmplwi r3, 0x0
 * /* 0000EC5C 0000ED30  41 82 00 08 *\/	beq .L_0000EC64
 * /* 0000EC60 0000ED34  9B C3 00 FE *\/	stb r30, 0xfe(r3)
 * .L_0000EC64:
 * /* 0000EC64 0000ED38  3B BD 00 01 *\/	addi r29, r29, 0x1
 * /* 0000EC68 0000ED3C  2C 1D 00 06 *\/	cmpwi r29, 0x6
 * /* 0000EC6C 0000ED40  41 80 FF D8 *\/	blt .L_0000EC44
 * /* 0000EC70 0000ED44  88 7F 01 0F *\/	lbz r3, 0x10f(r31)
 * /* 0000EC74 0000ED48  38 03 00 01 *\/	addi r0, r3, 0x1
 * /* 0000EC78 0000ED4C  98 1F 01 0F *\/	stb r0, 0x10f(r31)
 * .L_0000EC7C:
 * /* 0000EC7C 0000ED50  81 41 00 00 *\/	lwz r10, 0x0(r1)
 * /* 0000EC80 0000ED54  80 0A 00 04 *\/	lwz r0, 0x4(r10)
 * /* 0000EC84 0000ED58  83 EA FF FC *\/	lwz r31, -0x4(r10)
 * /* 0000EC88 0000ED5C  83 CA FF F8 *\/	lwz r30, -0x8(r10)
 * /* 0000EC8C 0000ED60  83 AA FF F4 *\/	lwz r29, -0xc(r10)
 * /* 0000EC90 0000ED64  7C 08 03 A6 *\/	mtlr r0
 * /* 0000EC94 0000ED68  7D 41 53 78 *\/	mr r1, r10
 * /* 0000EC98 0000ED6C  4E 80 00 20 *\/	blr
 * .endfn fn_12_E8CC
 * 
 * # .text:0xEC9C | 0x3D0 | size: 0x2F8
 * .fn fn_12_EC9C, global
 * /* 0000EC9C 0000ED70  54 2B 07 3E *\/	clrlwi r11, r1, 28
 * /* 0000ECA0 0000ED74  7C 2C 0B 78 *\/	mr r12, r1
 * /* 0000ECA4 0000ED78  21 6B FF 10 *\/	subfic r11, r11, -0xf0
 * /* 0000ECA8 0000ED7C  7C 21 59 6E *\/	stwux r1, r1, r11
 * /* 0000ECAC 0000ED80  7C 08 02 A6 *\/	mflr r0
 * /* 0000ECB0 0000ED84  3C C0 00 00 *\/	lis r6, lbl_802B2900@ha
 * /* 0000ECB4 0000ED88  90 0C 00 04 *\/	stw r0, 0x4(r12)
 * /* 0000ECB8 0000ED8C  93 EC FF FC *\/	stw r31, -0x4(r12)
 * /* 0000ECBC 0000ED90  93 CC FF F8 *\/	stw r30, -0x8(r12)
 * /* 0000ECC0 0000ED94  7C BE 2B 78 *\/	mr r30, r5
 * /* 0000ECC4 0000ED98  38 A0 FF FF *\/	li r5, -0x1
 * /* 0000ECC8 0000ED9C  93 AC FF F4 *\/	stw r29, -0xc(r12)
 * /* 0000ECCC 0000EDA0  7C 9D 23 78 *\/	mr r29, r4
 * /* 0000ECD0 0000EDA4  93 8C FF F0 *\/	stw r28, -0x10(r12)
 * /* 0000ECD4 0000EDA8  7C 7C 1B 78 *\/	mr r28, r3
 * /* 0000ECD8 0000EDAC  38 66 00 00 *\/	addi r3, r6, lbl_802B2900@l
 * /* 0000ECDC 0000EDB0  38 C0 02 20 *\/	li r6, 0x220
 * /* 0000ECE0 0000EDB4  7F 84 E3 78 *\/	mr r4, r28
 * /* 0000ECE4 0000EDB8  4B FF 13 1D *\/	bl fn_8003D1D4
 * /* 0000ECE8 0000EDBC  7C 7F 1B 79 *\/	mr. r31, r3
 * /* 0000ECEC 0000EDC0  41 82 02 80 *\/	beq .L_0000EF6C
 * /* 0000ECF0 0000EDC4  38 80 00 04 *\/	li r4, 0x4
 * /* 0000ECF4 0000EDC8  38 A0 00 80 *\/	li r5, 0x80
 * /* 0000ECF8 0000EDCC  4B FF 13 09 *\/	bl fn_8002010C
 * /* 0000ECFC 0000EDD0  3C 80 00 01 *\/	lis r4, 0x1
 * /* 0000ED00 0000EDD4  3C 60 00 00 *\/	lis r3, fn_801239BC@ha
 * /* 0000ED04 0000EDD8  38 04 91 00 *\/	subi r0, r4, 0x6f00
 * /* 0000ED08 0000EDDC  3C 80 00 00 *\/	lis r4, fn_12_EF94@ha
 * /* 0000ED0C 0000EDE0  B0 1F 00 C8 *\/	sth r0, 0xc8(r31)
 * /* 0000ED10 0000EDE4  38 03 00 00 *\/	addi r0, r3, fn_801239BC@l
 * /* 0000ED14 0000EDE8  3C 60 00 00 *\/	lis r3, fn_80123034@ha
 * /* 0000ED18 0000EDEC  38 A4 00 00 *\/	addi r5, r4, fn_12_EF94@l
 * /* 0000ED1C 0000EDF0  90 1F 00 C4 *\/	stw r0, 0xc4(r31)
 * /* 0000ED20 0000EDF4  38 03 00 00 *\/	addi r0, r3, fn_80123034@l
 * /* 0000ED24 0000EDF8  38 80 00 01 *\/	li r4, 0x1
 * /* 0000ED28 0000EDFC  38 61 00 50 *\/	addi r3, r1, 0x50
 * /* 0000ED2C 0000EE00  90 BF 00 20 *\/	stw r5, 0x20(r31)
 * /* 0000ED30 0000EE04  90 1F 00 2C *\/	stw r0, 0x2c(r31)
 * /* 0000ED34 0000EE08  88 1F 00 B0 *\/	lbz r0, 0xb0(r31)
 * /* 0000ED38 0000EE0C  50 80 3E 30 *\/	rlwimi r0, r4, 7, 24, 24
 * /* 0000ED3C 0000EE10  98 1F 00 B0 *\/	stb r0, 0xb0(r31)
 * /* 0000ED40 0000EE14  4B FF 12 C1 *\/	bl fn_80106FBC
 * /* 0000ED44 0000EE18  7F A0 07 74 *\/	extsb r0, r29
 * /* 0000ED48 0000EE1C  2C 00 00 02 *\/	cmpwi r0, 0x2
 * /* 0000ED4C 0000EE20  40 80 00 10 *\/	bge .L_0000ED5C
 * /* 0000ED50 0000EE24  C0 01 00 5C *\/	lfs f0, 0x5c(r1)
 * /* 0000ED54 0000EE28  D0 01 00 20 *\/	stfs f0, 0x20(r1)
 * /* 0000ED58 0000EE2C  48 00 00 24 *\/	b .L_0000ED7C
 * .L_0000ED5C:
 * /* 0000ED5C 0000EE30  2C 00 00 03 *\/	cmpwi r0, 0x3
 * /* 0000ED60 0000EE34  40 81 00 10 *\/	ble .L_0000ED70
 * /* 0000ED64 0000EE38  C0 01 00 60 *\/	lfs f0, 0x60(r1)
 * /* 0000ED68 0000EE3C  D0 01 00 20 *\/	stfs f0, 0x20(r1)
 * /* 0000ED6C 0000EE40  48 00 00 10 *\/	b .L_0000ED7C
 * .L_0000ED70:
 * /* 0000ED70 0000EE44  3C 60 00 00 *\/	lis r3, lbl_12_rodata_6F0@ha
 * /* 0000ED74 0000EE48  C0 03 00 00 *\/	lfs f0, lbl_12_rodata_6F0@l(r3)
 * /* 0000ED78 0000EE4C  D0 01 00 20 *\/	stfs f0, 0x20(r1)
 * .L_0000ED7C:
 * /* 0000ED7C 0000EE50  7F A7 07 74 *\/	extsb r7, r29
 * /* 0000ED80 0000EE54  54 E0 07 FF *\/	clrlwi. r0, r7, 31
 * /* 0000ED84 0000EE58  41 82 00 0C *\/	beq .L_0000ED90
 * /* 0000ED88 0000EE5C  C0 01 00 68 *\/	lfs f0, 0x68(r1)
 * /* 0000ED8C 0000EE60  48 00 00 08 *\/	b .L_0000ED94
 * .L_0000ED90:
 * /* 0000ED90 0000EE64  C0 01 00 64 *\/	lfs f0, 0x64(r1)
 * .L_0000ED94:
 * /* 0000ED94 0000EE68  7F C0 07 74 *\/	extsb r0, r30
 * /* 0000ED98 0000EE6C  3C 60 00 00 *\/	lis r3, lbl_12_bss_2C@ha
 * /* 0000ED9C 0000EE70  1C 80 00 06 *\/	mulli r4, r0, 0x6
 * /* 0000EDA0 0000EE74  3C C0 00 00 *\/	lis r6, lbl_12_rodata_6F4@ha
 * /* 0000EDA4 0000EE78  38 A3 00 00 *\/	addi r5, r3, lbl_12_bss_2C@l
 * /* 0000EDA8 0000EE7C  D0 01 00 24 *\/	stfs f0, 0x24(r1)
 * /* 0000EDAC 0000EE80  38 66 00 00 *\/	addi r3, r6, lbl_12_rodata_6F4@l
 * /* 0000EDB0 0000EE84  88 05 00 00 *\/	lbz r0, 0x0(r5)
 * /* 0000EDB4 0000EE88  38 C0 00 00 *\/	li r6, 0x0
 * /* 0000EDB8 0000EE8C  C0 03 00 00 *\/	lfs f0, 0x0(r3)
 * /* 0000EDBC 0000EE90  7C 67 22 14 *\/	add r3, r7, r4
 * /* 0000EDC0 0000EE94  7C 00 07 75 *\/	extsb. r0, r0
 * /* 0000EDC4 0000EE98  54 60 08 3C *\/	slwi r0, r3, 1
 * /* 0000EDC8 0000EE9C  D0 01 00 28 *\/	stfs f0, 0x28(r1)
 * /* 0000EDCC 0000EEA0  7C 0A 07 74 *\/	extsb r10, r0
 * /* 0000EDD0 0000EEA4  90 C1 00 30 *\/	stw r6, 0x30(r1)
 * /* 0000EDD4 0000EEA8  90 C1 00 34 *\/	stw r6, 0x34(r1)
 * /* 0000EDD8 0000EEAC  90 C1 00 38 *\/	stw r6, 0x38(r1)
 * /* 0000EDDC 0000EEB0  B0 C1 00 1C *\/	sth r6, 0x1c(r1)
 * /* 0000EDE0 0000EEB4  B0 C1 00 1E *\/	sth r6, 0x1e(r1)
 * /* 0000EDE4 0000EEB8  90 C1 00 40 *\/	stw r6, 0x40(r1)
 * /* 0000EDE8 0000EEBC  40 82 00 1C *\/	bne .L_0000EE04
 * /* 0000EDEC 0000EEC0  3C 80 00 00 *\/	lis r4, lbl_12_rodata_700@ha
 * /* 0000EDF0 0000EEC4  38 00 00 01 *\/	li r0, 0x1
 * /* 0000EDF4 0000EEC8  C0 04 00 00 *\/	lfs f0, lbl_12_rodata_700@l(r4)
 * /* 0000EDF8 0000EECC  3C 60 00 00 *\/	lis r3, lbl_12_bss_28@ha
 * /* 0000EDFC 0000EED0  98 05 00 00 *\/	stb r0, 0x0(r5)
 * /* 0000EE00 0000EED4  D0 03 00 00 *\/	stfs f0, lbl_12_bss_28@l(r3)
 * .L_0000EE04:
 * /* 0000EE04 0000EED8  3C 60 00 00 *\/	lis r3, lbl_12_data_3D8@ha
 * /* 0000EE08 0000EEDC  3C C0 43 30 *\/	lis r6, 0x4330
 * /* 0000EE0C 0000EEE0  39 03 00 00 *\/	addi r8, r3, lbl_12_data_3D8@l
 * /* 0000EE10 0000EEE4  3C A0 00 00 *\/	lis r5, lbl_12_rodata_704@ha
 * /* 0000EE14 0000EEE8  7C 08 50 AE *\/	lbzx r0, r8, r10
 * /* 0000EE18 0000EEEC  3C 60 00 00 *\/	lis r3, lbl_12_rodata_6F8@ha
 * /* 0000EE1C 0000EEF0  38 E3 00 00 *\/	addi r7, r3, lbl_12_rodata_6F8@l
 * /* 0000EE20 0000EEF4  39 25 00 00 *\/	addi r9, r5, lbl_12_rodata_704@l
 * /* 0000EE24 0000EEF8  7C 00 07 74 *\/	extsb r0, r0
 * /* 0000EE28 0000EEFC  3C 80 00 00 *\/	lis r4, lbl_12_bss_28@ha
 * /* 0000EE2C 0000EF00  6C 00 80 00 *\/	xoris r0, r0, 0x8000
 * /* 0000EE30 0000EF04  90 C1 00 D0 *\/	stw r6, 0xd0(r1)
 * /* 0000EE34 0000EF08  38 A4 00 00 *\/	addi r5, r4, lbl_12_bss_28@l
 * /* 0000EE38 0000EF0C  C8 A7 00 00 *\/	lfd f5, 0x0(r7)
 * /* 0000EE3C 0000EF10  90 01 00 D4 *\/	stw r0, 0xd4(r1)
 * /* 0000EE40 0000EF14  7F C0 07 74 *\/	extsb r0, r30
 * /* 0000EE44 0000EF18  C0 69 00 00 *\/	lfs f3, 0x0(r9)
 * /* 0000EE48 0000EF1C  7C 88 52 14 *\/	add r4, r8, r10
 * /* 0000EE4C 0000EF20  C8 01 00 D0 *\/	lfd f0, 0xd0(r1)
 * /* 0000EE50 0000EF24  2C 00 00 02 *\/	cmpwi r0, 0x2
 * /* 0000EE54 0000EF28  C0 25 00 00 *\/	lfs f1, 0x0(r5)
 * /* 0000EE58 0000EF2C  3C 60 00 00 *\/	lis r3, lbl_12_rodata_6F0@ha
 * /* 0000EE5C 0000EF30  EC 40 28 28 *\/	fsubs f2, f0, f5
 * /* 0000EE60 0000EF34  90 C1 00 D8 *\/	stw r6, 0xd8(r1)
 * /* 0000EE64 0000EF38  C0 03 00 00 *\/	lfs f0, lbl_12_rodata_6F0@l(r3)
 * /* 0000EE68 0000EF3C  EC 43 00 B2 *\/	fmuls f2, f3, f2
 * /* 0000EE6C 0000EF40  EC 22 00 72 *\/	fmuls f1, f2, f1
 * /* 0000EE70 0000EF44  D0 3F 02 00 *\/	stfs f1, 0x200(r31)
 * /* 0000EE74 0000EF48  88 04 00 01 *\/	lbz r0, 0x1(r4)
 * /* 0000EE78 0000EF4C  C0 25 00 00 *\/	lfs f1, 0x0(r5)
 * /* 0000EE7C 0000EF50  7C 00 07 74 *\/	extsb r0, r0
 * /* 0000EE80 0000EF54  6C 00 80 00 *\/	xoris r0, r0, 0x8000
 * /* 0000EE84 0000EF58  90 01 00 DC *\/	stw r0, 0xdc(r1)
 * /* 0000EE88 0000EF5C  C8 41 00 D8 *\/	lfd f2, 0xd8(r1)
 * /* 0000EE8C 0000EF60  EC 42 28 28 *\/	fsubs f2, f2, f5
 * /* 0000EE90 0000EF64  EC 43 00 B2 *\/	fmuls f2, f3, f2
 * /* 0000EE94 0000EF68  EC 22 00 72 *\/	fmuls f1, f2, f1
 * /* 0000EE98 0000EF6C  D0 3F 02 04 *\/	stfs f1, 0x204(r31)
 * /* 0000EE9C 0000EF70  D0 1F 02 08 *\/	stfs f0, 0x208(r31)
 * /* 0000EEA0 0000EF74  40 82 00 44 *\/	bne .L_0000EEE4
 * /* 0000EEA4 0000EF78  7F A0 07 74 *\/	extsb r0, r29
 * /* 0000EEA8 0000EF7C  3C 80 00 00 *\/	lis r4, lbl_12_rodata_708@ha
 * /* 0000EEAC 0000EF80  6C 00 80 00 *\/	xoris r0, r0, 0x8000
 * /* 0000EEB0 0000EF84  C0 81 00 5C *\/	lfs f4, 0x5c(r1)
 * /* 0000EEB4 0000EF88  90 01 00 DC *\/	stw r0, 0xdc(r1)
 * /* 0000EEB8 0000EF8C  3C 60 00 00 *\/	lis r3, lbl_12_rodata_6EC@ha
 * /* 0000EEBC 0000EF90  C0 61 00 68 *\/	lfs f3, 0x68(r1)
 * /* 0000EEC0 0000EF94  90 C1 00 D8 *\/	stw r6, 0xd8(r1)
 * /* 0000EEC4 0000EF98  C0 44 00 00 *\/	lfs f2, lbl_12_rodata_708@l(r4)
 * /* 0000EEC8 0000EF9C  C8 01 00 D8 *\/	lfd f0, 0xd8(r1)
 * /* 0000EECC 0000EFA0  D0 81 00 20 *\/	stfs f4, 0x20(r1)
 * /* 0000EED0 0000EFA4  EC 20 28 28 *\/	fsubs f1, f0, f5
 * /* 0000EED4 0000EFA8  C0 03 00 00 *\/	lfs f0, lbl_12_rodata_6EC@l(r3)
 * /* 0000EED8 0000EFAC  D0 61 00 24 *\/	stfs f3, 0x24(r1)
 * /* 0000EEDC 0000EFB0  EC 02 00 7E *\/	fnmadds f0, f2, f1, f0
 * /* 0000EEE0 0000EFB4  D0 01 00 28 *\/	stfs f0, 0x28(r1)
 * .L_0000EEE4:
 * /* 0000EEE4 0000EFB8  7F E3 FB 78 *\/	mr r3, r31
 * /* 0000EEE8 0000EFBC  38 81 00 10 *\/	addi r4, r1, 0x10
 * /* 0000EEEC 0000EFC0  4B FF 11 15 *\/	bl fn_80123238
 * /* 0000EEF0 0000EFC4  28 03 00 00 *\/	cmplwi r3, 0x0
 * /* 0000EEF4 0000EFC8  41 82 00 68 *\/	beq .L_0000EF5C
 * /* 0000EEF8 0000EFCC  A0 BF 01 00 *\/	lhz r5, 0x100(r31)
 * /* 0000EEFC 0000EFD0  38 00 08 7E *\/	li r0, 0x87e
 * /* 0000EF00 0000EFD4  7F E3 FB 78 *\/	mr r3, r31
 * /* 0000EF04 0000EFD8  38 80 00 3C *\/	li r4, 0x3c
 * /* 0000EF08 0000EFDC  60 A5 00 80 *\/	ori r5, r5, 0x80
 * /* 0000EF0C 0000EFE0  B0 BF 01 00 *\/	sth r5, 0x100(r31)
 * /* 0000EF10 0000EFE4  90 1F 00 A8 *\/	stw r0, 0xa8(r31)
 * /* 0000EF14 0000EFE8  4B FF 10 ED *\/	bl fn_8001F4C0
 * /* 0000EF18 0000EFEC  38 00 00 01 *\/	li r0, 0x1
 * /* 0000EF1C 0000EFF0  3C 60 00 00 *\/	lis r3, lbl_12_rodata_70C@ha
 * /* 0000EF20 0000EFF4  B0 1F 00 E4 *\/	sth r0, 0xe4(r31)
 * /* 0000EF24 0000EFF8  C0 03 00 00 *\/	lfs f0, lbl_12_rodata_70C@l(r3)
 * /* 0000EF28 0000EFFC  9B DF 02 11 *\/	stb r30, 0x211(r31)
 * /* 0000EF2C 0000F000  9B BF 02 12 *\/	stb r29, 0x212(r31)
 * /* 0000EF30 0000F004  D0 1F 02 0C *\/	stfs f0, 0x20c(r31)
 * /* 0000EF34 0000F008  C0 1F 01 10 *\/	lfs f0, 0x110(r31)
 * /* 0000EF38 0000F00C  D0 1F 01 F0 *\/	stfs f0, 0x1f0(r31)
 * /* 0000EF3C 0000F010  C0 1F 01 14 *\/	lfs f0, 0x114(r31)
 * /* 0000EF40 0000F014  D0 1F 01 F4 *\/	stfs f0, 0x1f4(r31)
 * /* 0000EF44 0000F018  C0 1F 01 18 *\/	lfs f0, 0x118(r31)
 * /* 0000EF48 0000F01C  D0 1F 01 F8 *\/	stfs f0, 0x1f8(r31)
 * /* 0000EF4C 0000F020  93 9F 02 14 *\/	stw r28, 0x214(r31)
 * /* 0000EF50 0000F024  80 1C 00 00 *\/	lwz r0, 0x0(r28)
 * /* 0000EF54 0000F028  90 1F 02 18 *\/	stw r0, 0x218(r31)
 * /* 0000EF58 0000F02C  48 00 00 14 *\/	b .L_0000EF6C
 * .L_0000EF5C:
 * /* 0000EF5C 0000F030  3C 60 00 00 *\/	lis r3, lbl_802B2900@ha
 * /* 0000EF60 0000F034  7F E4 FB 78 *\/	mr r4, r31
 * /* 0000EF64 0000F038  38 63 00 00 *\/	addi r3, r3, lbl_802B2900@l
 * /* 0000EF68 0000F03C  4B FF 10 99 *\/	bl fn_8003CFD0
 * .L_0000EF6C:
 * /* 0000EF6C 0000F040  7F E3 FB 78 *\/	mr r3, r31
 * /* 0000EF70 0000F044  81 41 00 00 *\/	lwz r10, 0x0(r1)
 * /* 0000EF74 0000F048  80 0A 00 04 *\/	lwz r0, 0x4(r10)
 * /* 0000EF78 0000F04C  83 EA FF FC *\/	lwz r31, -0x4(r10)
 * /* 0000EF7C 0000F050  83 CA FF F8 *\/	lwz r30, -0x8(r10)
 * /* 0000EF80 0000F054  83 AA FF F4 *\/	lwz r29, -0xc(r10)
 * /* 0000EF84 0000F058  83 8A FF F0 *\/	lwz r28, -0x10(r10)
 * /* 0000EF88 0000F05C  7C 08 03 A6 *\/	mtlr r0
 * /* 0000EF8C 0000F060  7D 41 53 78 *\/	mr r1, r10
 * /* 0000EF90 0000F064  4E 80 00 20 *\/	blr
 * .endfn fn_12_EC9C
 * 
 * # .text:0x6C8 | 0xEF94 | size: 0x344
 * .fn fn_12_EF94, global
 * /* 0000EF94 0000F068  54 2B 07 3E *\/	clrlwi r11, r1, 28
 * /* 0000EF98 0000F06C  7C 2C 0B 78 *\/	mr r12, r1
 * /* 0000EF9C 0000F070  21 6B FF 40 *\/	subfic r11, r11, -0xc0
 * /* 0000EFA0 0000F074  7C 21 59 6E *\/	stwux r1, r1, r11
 * /* 0000EFA4 0000F078  7C 08 02 A6 *\/	mflr r0
 * /* 0000EFA8 0000F07C  90 0C 00 04 *\/	stw r0, 0x4(r12)
 * /* 0000EFAC 0000F080  93 EC FF FC *\/	stw r31, -0x4(r12)
 * /* 0000EFB0 0000F084  93 CC FF F8 *\/	stw r30, -0x8(r12)
 * /* 0000EFB4 0000F088  7C 7E 1B 78 *\/	mr r30, r3
 * /* 0000EFB8 0000F08C  80 03 02 14 *\/	lwz r0, 0x214(r3)
 * /* 0000EFBC 0000F090  80 83 00 10 *\/	lwz r4, 0x10(r3)
 * /* 0000EFC0 0000F094  7C 00 20 40 *\/	cmplw r0, r4
 * /* 0000EFC4 0000F098  40 82 00 14 *\/	bne .L_0000EFD8
 * /* 0000EFC8 0000F09C  80 7E 02 18 *\/	lwz r3, 0x218(r30)
 * /* 0000EFCC 0000F0A0  80 04 00 00 *\/	lwz r0, 0x0(r4)
 * /* 0000EFD0 0000F0A4  7C 03 00 40 *\/	cmplw r3, r0
 * /* 0000EFD4 0000F0A8  41 82 00 18 *\/	beq .L_0000EFEC
 * .L_0000EFD8:
 * /* 0000EFD8 0000F0AC  3C 60 00 00 *\/	lis r3, lbl_802B2900@ha
 * /* 0000EFDC 0000F0B0  7F C4 F3 78 *\/	mr r4, r30
 * /* 0000EFE0 0000F0B4  38 63 00 00 *\/	addi r3, r3, lbl_802B2900@l
 * /* 0000EFE4 0000F0B8  4B FF 10 1D *\/	bl fn_8003CFD0
 * /* 0000EFE8 0000F0BC  48 00 02 D4 *\/	b .L_0000F2BC
 * .L_0000EFEC:
 * /* 0000EFEC 0000F0C0  38 61 00 30 *\/	addi r3, r1, 0x30
 * /* 0000EFF0 0000F0C4  4B FF 10 11 *\/	bl fn_80106FBC
 * /* 0000EFF4 0000F0C8  83 FE 00 10 *\/	lwz r31, 0x10(r30)
 * /* 0000EFF8 0000F0CC  38 7E 00 E8 *\/	addi r3, r30, 0xe8
 * /* 0000EFFC 0000F0D0  4B FF 10 05 *\/	bl fn_801243BC
 * /* 0000F000 0000F0D4  3C 80 00 00 *\/	lis r4, lbl_80385B08@ha
 * /* 0000F004 0000F0D8  3C 60 00 00 *\/	lis r3, lbl_12_rodata_710@ha
 * /* 0000F008 0000F0DC  C0 5E 01 1C *\/	lfs f2, 0x11c(r30)
 * /* 0000F00C 0000F0E0  C0 24 00 00 *\/	lfs f1, lbl_80385B08@l(r4)
 * /* 0000F010 0000F0E4  C0 03 00 00 *\/	lfs f0, lbl_12_rodata_710@l(r3)
 * /* 0000F014 0000F0E8  EC 22 08 2A *\/	fadds f1, f2, f1
 * /* 0000F018 0000F0EC  D0 3E 01 1C *\/	stfs f1, 0x11c(r30)
 * /* 0000F01C 0000F0F0  C0 3E 01 1C *\/	lfs f1, 0x11c(r30)
 * /* 0000F020 0000F0F4  FC 01 00 40 *\/	fcmpo cr0, f1, f0
 * /* 0000F024 0000F0F8  40 81 00 0C *\/	ble .L_0000F030
 * /* 0000F028 0000F0FC  38 00 00 01 *\/	li r0, 0x1
 * /* 0000F02C 0000F100  98 1E 02 13 *\/	stb r0, 0x213(r30)
 * .L_0000F030:
 * /* 0000F030 0000F104  88 7F 01 11 *\/	lbz r3, 0x111(r31)
 * /* 0000F034 0000F108  7C 60 07 75 *\/	extsb. r0, r3
 * /* 0000F038 0000F10C  41 82 00 08 *\/	beq .L_0000F040
 * /* 0000F03C 0000F110  98 7E 02 13 *\/	stb r3, 0x213(r30)
 * .L_0000F040:
 * /* 0000F040 0000F114  88 1E 02 13 *\/	lbz r0, 0x213(r30)
 * /* 0000F044 0000F118  7C 00 07 75 *\/	extsb. r0, r0
 * /* 0000F048 0000F11C  41 82 00 88 *\/	beq .L_0000F0D0
 * /* 0000F04C 0000F120  88 9E 02 12 *\/	lbz r4, 0x212(r30)
 * /* 0000F050 0000F124  7C 80 07 74 *\/	extsb r0, r4
 * /* 0000F054 0000F128  2C 00 00 02 *\/	cmpwi r0, 0x2
 * /* 0000F058 0000F12C  40 80 00 0C *\/	bge .L_0000F064
 * /* 0000F05C 0000F130  C0 41 00 3C *\/	lfs f2, 0x3c(r1)
 * /* 0000F060 0000F134  48 00 00 1C *\/	b .L_0000F07C
 * .L_0000F064:
 * /* 0000F064 0000F138  2C 00 00 03 *\/	cmpwi r0, 0x3
 * /* 0000F068 0000F13C  40 81 00 0C *\/	ble .L_0000F074
 * /* 0000F06C 0000F140  C0 41 00 40 *\/	lfs f2, 0x40(r1)
 * /* 0000F070 0000F144  48 00 00 0C *\/	b .L_0000F07C
 * .L_0000F074:
 * /* 0000F074 0000F148  3C 60 00 00 *\/	lis r3, lbl_12_rodata_6F0@ha
 * /* 0000F078 0000F14C  C0 43 00 00 *\/	lfs f2, lbl_12_rodata_6F0@l(r3)
 * .L_0000F07C:
 * /* 0000F07C 0000F150  54 80 07 FF *\/	clrlwi. r0, r4, 31
 * /* 0000F080 0000F154  41 82 00 0C *\/	beq .L_0000F08C
 * /* 0000F084 0000F158  C0 61 00 48 *\/	lfs f3, 0x48(r1)
 * /* 0000F088 0000F15C  48 00 00 08 *\/	b .L_0000F090
 * .L_0000F08C:
 * /* 0000F08C 0000F160  C0 61 00 44 *\/	lfs f3, 0x44(r1)
 * .L_0000F090:
 * /* 0000F090 0000F164  3C 80 00 00 *\/	lis r4, lbl_12_rodata_714@ha
 * /* 0000F094 0000F168  3C 60 00 00 *\/	lis r3, lbl_12_rodata_718@ha
 * /* 0000F098 0000F16C  C0 24 00 00 *\/	lfs f1, lbl_12_rodata_714@l(r4)
 * /* 0000F09C 0000F170  C0 03 00 00 *\/	lfs f0, lbl_12_rodata_718@l(r3)
 * /* 0000F0A0 0000F174  EC 41 00 B2 *\/	fmuls f2, f1, f2
 * /* 0000F0A4 0000F178  EC 21 00 F2 *\/	fmuls f1, f1, f3
 * /* 0000F0A8 0000F17C  D0 5E 02 00 *\/	stfs f2, 0x200(r30)
 * /* 0000F0AC 0000F180  D0 3E 02 04 *\/	stfs f1, 0x204(r30)
 * /* 0000F0B0 0000F184  D0 1E 02 08 *\/	stfs f0, 0x208(r30)
 * /* 0000F0B4 0000F188  A0 7E 01 00 *\/	lhz r3, 0x100(r30)
 * /* 0000F0B8 0000F18C  54 60 05 EF *\/	rlwinm. r0, r3, 0, 23, 23
 * /* 0000F0BC 0000F190  40 82 00 14 *\/	bne .L_0000F0D0
 * /* 0000F0C0 0000F194  60 63 40 00 *\/	ori r3, r3, 0x4000
 * /* 0000F0C4 0000F198  38 00 FF FF *\/	li r0, -0x1
 * /* 0000F0C8 0000F19C  B0 7E 01 00 *\/	sth r3, 0x100(r30)
 * /* 0000F0CC 0000F1A0  98 1F 01 10 *\/	stb r0, 0x110(r31)
 * .L_0000F0D0:
 * /* 0000F0D0 0000F1A4  3C 80 00 00 *\/	lis r4, lbl_12_rodata_71C@ha
 * /* 0000F0D4 0000F1A8  38 7E 00 80 *\/	addi r3, r30, 0x80
 * /* 0000F0D8 0000F1AC  38 A4 00 00 *\/	addi r5, r4, lbl_12_rodata_71C@l
 * /* 0000F0DC 0000F1B0  38 9E 02 00 *\/	addi r4, r30, 0x200
 * /* 0000F0E0 0000F1B4  C0 25 00 00 *\/	lfs f1, 0x0(r5)
 * /* 0000F0E4 0000F1B8  38 A0 00 96 *\/	li r5, 0x96
 * /* 0000F0E8 0000F1BC  4B FF 0F 19 *\/	bl fn_800315D8
 * /* 0000F0EC 0000F1C0  38 00 40 00 *\/	li r0, 0x4000
 * /* 0000F0F0 0000F1C4  B0 1E 01 DC *\/	sth r0, 0x1dc(r30)
 * /* 0000F0F4 0000F1C8  88 1E 02 11 *\/	lbz r0, 0x211(r30)
 * /* 0000F0F8 0000F1CC  7C 00 07 75 *\/	extsb. r0, r0
 * /* 0000F0FC 0000F1D0  41 82 00 10 *\/	beq .L_0000F10C
 * /* 0000F100 0000F1D4  80 1F 01 1C *\/	lwz r0, 0x11c(r31)
 * /* 0000F104 0000F1D8  7C 00 00 D0 *\/	neg r0, r0
 * /* 0000F108 0000F1DC  90 1E 00 98 *\/	stw r0, 0x98(r30)
 * .L_0000F10C:
 * /* 0000F10C 0000F1E0  C0 3E 02 00 *\/	lfs f1, 0x200(r30)
 * /* 0000F110 0000F1E4  38 7E 01 F0 *\/	addi r3, r30, 0x1f0
 * /* 0000F114 0000F1E8  C0 1E 00 80 *\/	lfs f0, 0x80(r30)
 * /* 0000F118 0000F1EC  EC 01 00 28 *\/	fsubs f0, f1, f0
 * /* 0000F11C 0000F1F0  D0 1E 01 F0 *\/	stfs f0, 0x1f0(r30)
 * /* 0000F120 0000F1F4  C0 3E 02 04 *\/	lfs f1, 0x204(r30)
 * /* 0000F124 0000F1F8  C0 1E 00 84 *\/	lfs f0, 0x84(r30)
 * /* 0000F128 0000F1FC  EC 01 00 28 *\/	fsubs f0, f1, f0
 * /* 0000F12C 0000F200  D0 1E 01 F4 *\/	stfs f0, 0x1f4(r30)
 * /* 0000F130 0000F204  C0 3E 02 08 *\/	lfs f1, 0x208(r30)
 * /* 0000F134 0000F208  C0 1E 00 88 *\/	lfs f0, 0x88(r30)
 * /* 0000F138 0000F20C  EC 01 00 28 *\/	fsubs f0, f1, f0
 * /* 0000F13C 0000F210  D0 1E 01 F8 *\/	stfs f0, 0x1f8(r30)
 * /* 0000F140 0000F214  4B FF 0E C1 *\/	bl fn_8015ECE4
 * /* 0000F144 0000F218  3C 60 00 00 *\/	lis r3, lbl_12_rodata_6F0@ha
 * /* 0000F148 0000F21C  C0 03 00 00 *\/	lfs f0, lbl_12_rodata_6F0@l(r3)
 * /* 0000F14C 0000F220  FC 00 08 00 *\/	fcmpu cr0, f0, f1
 * /* 0000F150 0000F224  41 82 00 10 *\/	beq .L_0000F160
 * /* 0000F154 0000F228  38 7E 01 F0 *\/	addi r3, r30, 0x1f0
 * /* 0000F158 0000F22C  7C 64 1B 78 *\/	mr r4, r3
 * /* 0000F15C 0000F230  4B FF 0E A5 *\/	bl fn_8015E904
 * .L_0000F160:
 * /* 0000F160 0000F234  3C 60 00 00 *\/	lis r3, lbl_80385B08@ha
 * /* 0000F164 0000F238  C0 5E 02 0C *\/	lfs f2, 0x20c(r30)
 * /* 0000F168 0000F23C  C0 1E 01 80 *\/	lfs f0, 0x180(r30)
 * /* 0000F16C 0000F240  C0 23 00 00 *\/	lfs f1, lbl_80385B08@l(r3)
 * /* 0000F170 0000F244  EC 02 00 7A *\/	fmadds f0, f2, f1, f0
 * /* 0000F174 0000F248  D0 1E 01 80 *\/	stfs f0, 0x180(r30)
 * /* 0000F178 0000F24C  C0 1E 01 80 *\/	lfs f0, 0x180(r30)
 * /* 0000F17C 0000F250  C0 3E 02 0C *\/	lfs f1, 0x20c(r30)
 * /* 0000F180 0000F254  FC 00 08 40 *\/	fcmpo cr0, f0, f1
 * /* 0000F184 0000F258  40 81 00 08 *\/	ble .L_0000F18C
 * /* 0000F188 0000F25C  D0 3E 01 80 *\/	stfs f1, 0x180(r30)
 * .L_0000F18C:
 * /* 0000F18C 0000F260  3C 80 00 00 *\/	lis r4, lbl_12_rodata_71C@ha
 * /* 0000F190 0000F264  38 7E 01 10 *\/	addi r3, r30, 0x110
 * /* 0000F194 0000F268  38 A4 00 00 *\/	addi r5, r4, lbl_12_rodata_71C@l
 * /* 0000F198 0000F26C  38 9E 01 F0 *\/	addi r4, r30, 0x1f0
 * /* 0000F19C 0000F270  C0 25 00 00 *\/	lfs f1, 0x0(r5)
 * /* 0000F1A0 0000F274  38 A0 01 AE *\/	li r5, 0x1ae
 * /* 0000F1A4 0000F278  4B FF 0E 5D *\/	bl fn_800315D8
 * /* 0000F1A8 0000F27C  38 7E 01 10 *\/	addi r3, r30, 0x110
 * /* 0000F1AC 0000F280  7C 64 1B 78 *\/	mr r4, r3
 * /* 0000F1B0 0000F284  4B FF 0E 51 *\/	bl fn_8015E904
 * /* 0000F1B4 0000F288  3C 80 00 00 *\/	lis r4, lbl_12_rodata_720@ha
 * /* 0000F1B8 0000F28C  38 7E 01 10 *\/	addi r3, r30, 0x110
 * /* 0000F1BC 0000F290  C0 24 00 00 *\/	lfs f1, lbl_12_rodata_720@l(r4)
 * /* 0000F1C0 0000F294  7C 64 1B 78 *\/	mr r4, r3
 * /* 0000F1C4 0000F298  4B FF 0E 3D *\/	bl fn_8015E8DC
 * /* 0000F1C8 0000F29C  7F C7 F3 78 *\/	mr r7, r30
 * /* 0000F1CC 0000F2A0  38 7E 00 70 *\/	addi r3, r30, 0x70
 * /* 0000F1D0 0000F2A4  38 9E 01 A0 *\/	addi r4, r30, 0x1a0
 * /* 0000F1D4 0000F2A8  38 BE 01 B8 *\/	addi r5, r30, 0x1b8
 * /* 0000F1D8 0000F2AC  38 DE 01 90 *\/	addi r6, r30, 0x190
 * /* 0000F1DC 0000F2B0  39 00 00 06 *\/	li r8, 0x6
 * /* 0000F1E0 0000F2B4  39 20 00 00 *\/	li r9, 0x0
 * /* 0000F1E4 0000F2B8  4B FF 0E 1D *\/	bl fn_8008C92C
 * /* 0000F1E8 0000F2BC  A0 7E 01 00 *\/	lhz r3, 0x100(r30)
 * /* 0000F1EC 0000F2C0  54 60 04 63 *\/	rlwinm. r0, r3, 0, 17, 17
 * /* 0000F1F0 0000F2C4  41 82 00 CC *\/	beq .L_0000F2BC
 * /* 0000F1F4 0000F2C8  54 60 04 A5 *\/	rlwinm. r0, r3, 0, 18, 18
 * /* 0000F1F8 0000F2CC  41 82 00 B4 *\/	beq .L_0000F2AC
 * /* 0000F1FC 0000F2D0  C0 1E 00 70 *\/	lfs f0, 0x70(r30)
 * /* 0000F200 0000F2D4  3C 80 00 00 *\/	lis r4, lbl_12_rodata_724@ha
 * /* 0000F204 0000F2D8  80 DE 00 10 *\/	lwz r6, 0x10(r30)
 * /* 0000F208 0000F2DC  3C 60 00 00 *\/	lis r3, lbl_12_rodata_6F0@ha
 * /* 0000F20C 0000F2E0  38 A4 00 00 *\/	addi r5, r4, lbl_12_rodata_724@l
 * /* 0000F210 0000F2E4  38 9E 00 70 *\/	addi r4, r30, 0x70
 * /* 0000F214 0000F2E8  D0 06 01 20 *\/	stfs f0, 0x120(r6)
 * /* 0000F218 0000F2EC  38 E3 00 00 *\/	addi r7, r3, lbl_12_rodata_6F0@l
 * /* 0000F21C 0000F2F0  C0 25 00 00 *\/	lfs f1, 0x0(r5)
 * /* 0000F220 0000F2F4  38 60 00 39 *\/	li r3, 0x39
 * /* 0000F224 0000F2F8  C0 1E 00 74 *\/	lfs f0, 0x74(r30)
 * /* 0000F228 0000F2FC  38 A0 00 00 *\/	li r5, 0x0
 * /* 0000F22C 0000F300  81 1E 00 10 *\/	lwz r8, 0x10(r30)
 * /* 0000F230 0000F304  38 C0 00 00 *\/	li r6, 0x0
 * /* 0000F234 0000F308  C0 47 00 00 *\/	lfs f2, 0x0(r7)
 * /* 0000F238 0000F30C  D0 08 01 24 *\/	stfs f0, 0x124(r8)
 * /* 0000F23C 0000F310  C0 1E 00 78 *\/	lfs f0, 0x78(r30)
 * /* 0000F240 0000F314  80 FE 00 10 *\/	lwz r7, 0x10(r30)
 * /* 0000F244 0000F318  D0 07 01 28 *\/	stfs f0, 0x128(r7)
 * /* 0000F248 0000F31C  4B FF 0D B9 *\/	bl fn_8009145C
 * /* 0000F24C 0000F320  3C 80 00 00 *\/	lis r4, lbl_12_rodata_728@ha
 * /* 0000F250 0000F324  38 61 00 18 *\/	addi r3, r1, 0x18
 * /* 0000F254 0000F328  C0 24 00 00 *\/	lfs f1, lbl_12_rodata_728@l(r4)
 * /* 0000F258 0000F32C  38 FE 00 70 *\/	addi r7, r30, 0x70
 * /* 0000F25C 0000F330  38 80 00 00 *\/	li r4, 0x0
 * /* 0000F260 0000F334  38 A0 00 00 *\/	li r5, 0x0
 * /* 0000F264 0000F338  38 C0 00 01 *\/	li r6, 0x1
 * /* 0000F268 0000F33C  39 00 00 00 *\/	li r8, 0x0
 * /* 0000F26C 0000F340  39 20 00 00 *\/	li r9, 0x0
 * /* 0000F270 0000F344  39 40 00 01 *\/	li r10, 0x1
 * /* 0000F274 0000F348  4B FF 0D 8D *\/	bl fn_800D335C
 * /* 0000F278 0000F34C  80 A1 00 18 *\/	lwz r5, 0x18(r1)
 * /* 0000F27C 0000F350  38 61 00 10 *\/	addi r3, r1, 0x10
 * /* 0000F280 0000F354  80 01 00 1C *\/	lwz r0, 0x1c(r1)
 * /* 0000F284 0000F358  38 80 00 01 *\/	li r4, 0x1
 * /* 0000F288 0000F35C  90 A1 00 20 *\/	stw r5, 0x20(r1)
 * /* 0000F28C 0000F360  90 01 00 24 *\/	stw r0, 0x24(r1)
 * /* 0000F290 0000F364  90 A1 00 10 *\/	stw r5, 0x10(r1)
 * /* 0000F294 0000F368  90 01 00 14 *\/	stw r0, 0x14(r1)
 * /* 0000F298 0000F36C  4B FF 0D 69 *\/	bl fn_800D2044
 * /* 0000F29C 0000F370  A0 1E 01 00 *\/	lhz r0, 0x100(r30)
 * /* 0000F2A0 0000F374  54 00 04 E2 *\/	rlwinm r0, r0, 0, 19, 17
 * /* 0000F2A4 0000F378  B0 1E 01 00 *\/	sth r0, 0x100(r30)
 * /* 0000F2A8 0000F37C  48 00 00 14 *\/	b .L_0000F2BC
 * .L_0000F2AC:
 * /* 0000F2AC 0000F380  3C 60 00 00 *\/	lis r3, lbl_802B2900@ha
 * /* 0000F2B0 0000F384  7F C4 F3 78 *\/	mr r4, r30
 * /* 0000F2B4 0000F388  38 63 00 00 *\/	addi r3, r3, lbl_802B2900@l
 * /* 0000F2B8 0000F38C  4B FF 0D 49 *\/	bl fn_8003CFD0
 * .L_0000F2BC:
 * /* 0000F2BC 0000F390  81 41 00 00 *\/	lwz r10, 0x0(r1)
 * /* 0000F2C0 0000F394  80 0A 00 04 *\/	lwz r0, 0x4(r10)
 * /* 0000F2C4 0000F398  83 EA FF FC *\/	lwz r31, -0x4(r10)
 * /* 0000F2C8 0000F39C  83 CA FF F8 *\/	lwz r30, -0x8(r10)
 * /* 0000F2CC 0000F3A0  7C 08 03 A6 *\/	mtlr r0
 * /* 0000F2D0 0000F3A4  7D 41 53 78 *\/	mr r1, r10
 * /* 0000F2D4 0000F3A8  4E 80 00 20 *\/	blr
 * .endfn fn_12_EF94
 */
M2C_UNK fn_12_E8CC(void) {
    return 0;
}
