#include "types.h"

/* m2c lift failed: m2c produced no body.
 * Raw disassembly follows for hand-authoring. */
/*
 * .include "macros.inc"
 * .file "auto_03_801EFB10_text"
 * 
 * # 0x801EFB10..0x801F02B4 | size: 0x7A4
 * .text
 * .balign 4
 * 
 * # .text:0x0 | 0x801EFB10 | size: 0xC
 * .fn fn_801EFB10, global
 * /* 801EFB10 001E4370  3C 60 80 22 *\/	lis r3, lbl_8021C8E4@ha
 * /* 801EFB14 001E4374  38 63 C8 E4 *\/	addi r3, r3, lbl_8021C8E4@l
 * /* 801EFB18 001E4378  4E 80 00 20 *\/	blr
 * .endfn fn_801EFB10
 * 
 * # .text:0xC | 0x801EFB1C | size: 0x5C
 * .fn fn_801EFB1C, global
 * /* 801EFB1C 001E437C  94 21 FF F0 *\/	stwu r1, -0x10(r1)
 * /* 801EFB20 001E4380  3C 80 80 21 *\/	lis r4, lbl_8021C8F0@h
 * /* 801EFB24 001E4384  60 84 C8 F0 *\/	ori r4, r4, lbl_8021C8F0@l
 * /* 801EFB28 001E4388  38 60 00 00 *\/	li r3, 0x0
 * /* 801EFB2C 001E438C  C8 04 00 00 *\/	lfd f0, 0x0(r4)
 * /* 801EFB30 001E4390  C8 64 00 08 *\/	lfd f3, 0x8(r4)
 * /* 801EFB34 001E4394  C8 84 00 10 *\/	lfd f4, 0x10(r4)
 * /* 801EFB38 001E4398  FC 01 00 00 *\/	fcmpu cr0, f1, f0
 * /* 801EFB3C 001E439C  FF 01 18 00 *\/	fcmpu cr6, f1, f3
 * /* 801EFB40 001E43A0  41 80 00 30 *\/	blt .L_801EFB70
 * /* 801EFB44 001E43A4  38 63 FF FF *\/	subi r3, r3, 0x1
 * /* 801EFB48 001E43A8  40 98 00 28 *\/	bge cr6, .L_801EFB70
 * /* 801EFB4C 001E43AC  FF 81 20 00 *\/	fcmpu cr7, f1, f4
 * /* 801EFB50 001E43B0  FC 40 08 90 *\/	fmr f2, f1
 * /* 801EFB54 001E43B4  41 9C 00 08 *\/	blt cr7, .L_801EFB5C
 * /* 801EFB58 001E43B8  FC 41 20 28 *\/	fsub f2, f1, f4
 * .L_801EFB5C:
 * /* 801EFB5C 001E43BC  FC 40 10 1E *\/	fctiwz f2, f2
 * /* 801EFB60 001E43C0  D8 41 00 08 *\/	stfd f2, 0x8(r1)
 * /* 801EFB64 001E43C4  80 61 00 0C *\/	lwz r3, 0xc(r1)
 * /* 801EFB68 001E43C8  41 9C 00 08 *\/	blt cr7, .L_801EFB70
 * /* 801EFB6C 001E43CC  3C 63 80 00 *\/	addis r3, r3, 0x8000
 * .L_801EFB70:
 * /* 801EFB70 001E43D0  38 21 00 10 *\/	addi r1, r1, 0x10
 * /* 801EFB74 001E43D4  4E 80 00 20 *\/	blr
 * .endfn fn_801EFB1C
 * 
 * # .text:0x68 | 0x801EFB78 | size: 0x4C
 * .fn __save_fpr, global
 * # .text:0x68 | 0x801EFB78 | size: 0x0
 * _savefpr_14:
 * /* 801EFB78 001E43D8  D9 CB FF 70 *\/	stfd f14, -0x90(r11)
 * # .text:0x6C | 0x801EFB7C | size: 0x0
 * _savefpr_15:
 * /* 801EFB7C 001E43DC  D9 EB FF 78 *\/	stfd f15, -0x88(r11)
 * # .text:0x70 | 0x801EFB80 | size: 0x0
 * _savefpr_16:
 * /* 801EFB80 001E43E0  DA 0B FF 80 *\/	stfd f16, -0x80(r11)
 * # .text:0x74 | 0x801EFB84 | size: 0x0
 * _savefpr_17:
 * /* 801EFB84 001E43E4  DA 2B FF 88 *\/	stfd f17, -0x78(r11)
 * # .text:0x78 | 0x801EFB88 | size: 0x0
 * _savefpr_18:
 * /* 801EFB88 001E43E8  DA 4B FF 90 *\/	stfd f18, -0x70(r11)
 * # .text:0x7C | 0x801EFB8C | size: 0x0
 * _savefpr_19:
 * /* 801EFB8C 001E43EC  DA 6B FF 98 *\/	stfd f19, -0x68(r11)
 * # .text:0x80 | 0x801EFB90 | size: 0x0
 * _savefpr_20:
 * /* 801EFB90 001E43F0  DA 8B FF A0 *\/	stfd f20, -0x60(r11)
 * # .text:0x84 | 0x801EFB94 | size: 0x0
 * _savefpr_21:
 * /* 801EFB94 001E43F4  DA AB FF A8 *\/	stfd f21, -0x58(r11)
 * # .text:0x88 | 0x801EFB98 | size: 0x0
 * _savefpr_22:
 * /* 801EFB98 001E43F8  DA CB FF B0 *\/	stfd f22, -0x50(r11)
 * # .text:0x8C | 0x801EFB9C | size: 0x0
 * _savefpr_23:
 * /* 801EFB9C 001E43FC  DA EB FF B8 *\/	stfd f23, -0x48(r11)
 * # .text:0x90 | 0x801EFBA0 | size: 0x0
 * _savefpr_24:
 * /* 801EFBA0 001E4400  DB 0B FF C0 *\/	stfd f24, -0x40(r11)
 * # .text:0x94 | 0x801EFBA4 | size: 0x0
 * _savefpr_25:
 * /* 801EFBA4 001E4404  DB 2B FF C8 *\/	stfd f25, -0x38(r11)
 * # .text:0x98 | 0x801EFBA8 | size: 0x0
 * _savefpr_26:
 * /* 801EFBA8 001E4408  DB 4B FF D0 *\/	stfd f26, -0x30(r11)
 * # .text:0x9C | 0x801EFBAC | size: 0x0
 * _savefpr_27:
 * /* 801EFBAC 001E440C  DB 6B FF D8 *\/	stfd f27, -0x28(r11)
 * # .text:0xA0 | 0x801EFBB0 | size: 0x0
 * _savefpr_28:
 * /* 801EFBB0 001E4410  DB 8B FF E0 *\/	stfd f28, -0x20(r11)
 * # .text:0xA4 | 0x801EFBB4 | size: 0x0
 * _savefpr_29:
 * /* 801EFBB4 001E4414  DB AB FF E8 *\/	stfd f29, -0x18(r11)
 * # .text:0xA8 | 0x801EFBB8 | size: 0x0
 * _savefpr_30:
 * /* 801EFBB8 001E4418  DB CB FF F0 *\/	stfd f30, -0x10(r11)
 * # .text:0xAC | 0x801EFBBC | size: 0x0
 * _savefpr_31:
 * /* 801EFBBC 001E441C  DB EB FF F8 *\/	stfd f31, -0x8(r11)
 * /* 801EFBC0 001E4420  4E 80 00 20 *\/	blr
 * .endfn __save_fpr
 * 
 * # .text:0xB4 | 0x801EFBC4 | size: 0x4C
 * .fn __restore_fpr, global
 * # .text:0xB4 | 0x801EFBC4 | size: 0x0
 * _restfpr_14:
 * /* 801EFBC4 001E4424  C9 CB FF 70 *\/	lfd f14, -0x90(r11)
 * # .text:0xB8 | 0x801EFBC8 | size: 0x0
 * _restfpr_15:
 * /* 801EFBC8 001E4428  C9 EB FF 78 *\/	lfd f15, -0x88(r11)
 * # .text:0xBC | 0x801EFBCC | size: 0x0
 * _restfpr_16:
 * /* 801EFBCC 001E442C  CA 0B FF 80 *\/	lfd f16, -0x80(r11)
 * # .text:0xC0 | 0x801EFBD0 | size: 0x0
 * _restfpr_17:
 * /* 801EFBD0 001E4430  CA 2B FF 88 *\/	lfd f17, -0x78(r11)
 * # .text:0xC4 | 0x801EFBD4 | size: 0x0
 * _restfpr_18:
 * /* 801EFBD4 001E4434  CA 4B FF 90 *\/	lfd f18, -0x70(r11)
 * # .text:0xC8 | 0x801EFBD8 | size: 0x0
 * _restfpr_19:
 * /* 801EFBD8 001E4438  CA 6B FF 98 *\/	lfd f19, -0x68(r11)
 * # .text:0xCC | 0x801EFBDC | size: 0x0
 * _restfpr_20:
 * /* 801EFBDC 001E443C  CA 8B FF A0 *\/	lfd f20, -0x60(r11)
 * # .text:0xD0 | 0x801EFBE0 | size: 0x0
 * _restfpr_21:
 * /* 801EFBE0 001E4440  CA AB FF A8 *\/	lfd f21, -0x58(r11)
 * # .text:0xD4 | 0x801EFBE4 | size: 0x0
 * _restfpr_22:
 * /* 801EFBE4 001E4444  CA CB FF B0 *\/	lfd f22, -0x50(r11)
 * # .text:0xD8 | 0x801EFBE8 | size: 0x0
 * _restfpr_23:
 * /* 801EFBE8 001E4448  CA EB FF B8 *\/	lfd f23, -0x48(r11)
 * # .text:0xDC | 0x801EFBEC | size: 0x0
 * _restfpr_24:
 * /* 801EFBEC 001E444C  CB 0B FF C0 *\/	lfd f24, -0x40(r11)
 * # .text:0xE0 | 0x801EFBF0 | size: 0x0
 * _restfpr_25:
 * /* 801EFBF0 001E4450  CB 2B FF C8 *\/	lfd f25, -0x38(r11)
 * # .text:0xE4 | 0x801EFBF4 | size: 0x0
 * _restfpr_26:
 * /* 801EFBF4 001E4454  CB 4B FF D0 *\/	lfd f26, -0x30(r11)
 * # .text:0xE8 | 0x801EFBF8 | size: 0x0
 * _restfpr_27:
 * /* 801EFBF8 001E4458  CB 6B FF D8 *\/	lfd f27, -0x28(r11)
 * # .text:0xEC | 0x801EFBFC | size: 0x0
 * _restfpr_28:
 * /* 801EFBFC 001E445C  CB 8B FF E0 *\/	lfd f28, -0x20(r11)
 * # .text:0xF0 | 0x801EFC00 | size: 0x0
 * _restfpr_29:
 * /* 801EFC00 001E4460  CB AB FF E8 *\/	lfd f29, -0x18(r11)
 * # .text:0xF4 | 0x801EFC04 | size: 0x0
 * _restfpr_30:
 * /* 801EFC04 001E4464  CB CB FF F0 *\/	lfd f30, -0x10(r11)
 * # .text:0xF8 | 0x801EFC08 | size: 0x0
 * _restfpr_31:
 * /* 801EFC08 001E4468  CB EB FF F8 *\/	lfd f31, -0x8(r11)
 * /* 801EFC0C 001E446C  4E 80 00 20 *\/	blr
 * .endfn __restore_fpr
 * 
 * # .text:0x100 | 0x801EFC10 | size: 0x4C
 * .fn __save_gpr, global
 * # .text:0x100 | 0x801EFC10 | size: 0x0
 * _savegpr_14:
 * /* 801EFC10 001E4470  91 CB FF B8 *\/	stw r14, -0x48(r11)
 * # .text:0x104 | 0x801EFC14 | size: 0x0
 * _savegpr_15:
 * /* 801EFC14 001E4474  91 EB FF BC *\/	stw r15, -0x44(r11)
 * # .text:0x108 | 0x801EFC18 | size: 0x0
 * _savegpr_16:
 * /* 801EFC18 001E4478  92 0B FF C0 *\/	stw r16, -0x40(r11)
 * # .text:0x10C | 0x801EFC1C | size: 0x0
 * _savegpr_17:
 * /* 801EFC1C 001E447C  92 2B FF C4 *\/	stw r17, -0x3c(r11)
 * # .text:0x110 | 0x801EFC20 | size: 0x0
 * _savegpr_18:
 * /* 801EFC20 001E4480  92 4B FF C8 *\/	stw r18, -0x38(r11)
 * # .text:0x114 | 0x801EFC24 | size: 0x0
 * _savegpr_19:
 * /* 801EFC24 001E4484  92 6B FF CC *\/	stw r19, -0x34(r11)
 * # .text:0x118 | 0x801EFC28 | size: 0x0
 * _savegpr_20:
 * /* 801EFC28 001E4488  92 8B FF D0 *\/	stw r20, -0x30(r11)
 * # .text:0x11C | 0x801EFC2C | size: 0x0
 * _savegpr_21:
 * /* 801EFC2C 001E448C  92 AB FF D4 *\/	stw r21, -0x2c(r11)
 * # .text:0x120 | 0x801EFC30 | size: 0x0
 * _savegpr_22:
 * /* 801EFC30 001E4490  92 CB FF D8 *\/	stw r22, -0x28(r11)
 * # .text:0x124 | 0x801EFC34 | size: 0x0
 * _savegpr_23:
 * /* 801EFC34 001E4494  92 EB FF DC *\/	stw r23, -0x24(r11)
 * # .text:0x128 | 0x801EFC38 | size: 0x0
 * _savegpr_24:
 * /* 801EFC38 001E4498  93 0B FF E0 *\/	stw r24, -0x20(r11)
 * # .text:0x12C | 0x801EFC3C | size: 0x0
 * _savegpr_25:
 * /* 801EFC3C 001E449C  93 2B FF E4 *\/	stw r25, -0x1c(r11)
 * # .text:0x130 | 0x801EFC40 | size: 0x0
 * _savegpr_26:
 * /* 801EFC40 001E44A0  93 4B FF E8 *\/	stw r26, -0x18(r11)
 * # .text:0x134 | 0x801EFC44 | size: 0x0
 * _savegpr_27:
 * /* 801EFC44 001E44A4  93 6B FF EC *\/	stw r27, -0x14(r11)
 * # .text:0x138 | 0x801EFC48 | size: 0x0
 * _savegpr_28:
 * /* 801EFC48 001E44A8  93 8B FF F0 *\/	stw r28, -0x10(r11)
 * # .text:0x13C | 0x801EFC4C | size: 0x0
 * _savegpr_29:
 * /* 801EFC4C 001E44AC  93 AB FF F4 *\/	stw r29, -0xc(r11)
 * # .text:0x140 | 0x801EFC50 | size: 0x0
 * _savegpr_30:
 * /* 801EFC50 001E44B0  93 CB FF F8 *\/	stw r30, -0x8(r11)
 * # .text:0x144 | 0x801EFC54 | size: 0x0
 * _savegpr_31:
 * /* 801EFC54 001E44B4  93 EB FF FC *\/	stw r31, -0x4(r11)
 * /* 801EFC58 001E44B8  4E 80 00 20 *\/	blr
 * .endfn __save_gpr
 * 
 * # .text:0x14C | 0x801EFC5C | size: 0x4C
 * .fn __restore_gpr, global
 * # .text:0x14C | 0x801EFC5C | size: 0x0
 * _restgpr_14:
 * /* 801EFC5C 001E44BC  81 CB FF B8 *\/	lwz r14, -0x48(r11)
 * # .text:0x150 | 0x801EFC60 | size: 0x0
 * _restgpr_15:
 * /* 801EFC60 001E44C0  81 EB FF BC *\/	lwz r15, -0x44(r11)
 * # .text:0x154 | 0x801EFC64 | size: 0x0
 * _restgpr_16:
 * /* 801EFC64 001E44C4  82 0B FF C0 *\/	lwz r16, -0x40(r11)
 * # .text:0x158 | 0x801EFC68 | size: 0x0
 * _restgpr_17:
 * /* 801EFC68 001E44C8  82 2B FF C4 *\/	lwz r17, -0x3c(r11)
 * # .text:0x15C | 0x801EFC6C | size: 0x0
 * _restgpr_18:
 * /* 801EFC6C 001E44CC  82 4B FF C8 *\/	lwz r18, -0x38(r11)
 * # .text:0x160 | 0x801EFC70 | size: 0x0
 * _restgpr_19:
 * /* 801EFC70 001E44D0  82 6B FF CC *\/	lwz r19, -0x34(r11)
 * # .text:0x164 | 0x801EFC74 | size: 0x0
 * _restgpr_20:
 * /* 801EFC74 001E44D4  82 8B FF D0 *\/	lwz r20, -0x30(r11)
 * # .text:0x168 | 0x801EFC78 | size: 0x0
 * _restgpr_21:
 * /* 801EFC78 001E44D8  82 AB FF D4 *\/	lwz r21, -0x2c(r11)
 * # .text:0x16C | 0x801EFC7C | size: 0x0
 * _restgpr_22:
 * /* 801EFC7C 001E44DC  82 CB FF D8 *\/	lwz r22, -0x28(r11)
 * # .text:0x170 | 0x801EFC80 | size: 0x0
 * _restgpr_23:
 * /* 801EFC80 001E44E0  82 EB FF DC *\/	lwz r23, -0x24(r11)
 * # .text:0x174 | 0x801EFC84 | size: 0x0
 * _restgpr_24:
 * /* 801EFC84 001E44E4  83 0B FF E0 *\/	lwz r24, -0x20(r11)
 * # .text:0x178 | 0x801EFC88 | size: 0x0
 * _restgpr_25:
 * /* 801EFC88 001E44E8  83 2B FF E4 *\/	lwz r25, -0x1c(r11)
 * # .text:0x17C | 0x801EFC8C | size: 0x0
 * _restgpr_26:
 * /* 801EFC8C 001E44EC  83 4B FF E8 *\/	lwz r26, -0x18(r11)
 * # .text:0x180 | 0x801EFC90 | size: 0x0
 * _restgpr_27:
 * /* 801EFC90 001E44F0  83 6B FF EC *\/	lwz r27, -0x14(r11)
 * # .text:0x184 | 0x801EFC94 | size: 0x0
 * _restgpr_28:
 * /* 801EFC94 001E44F4  83 8B FF F0 *\/	lwz r28, -0x10(r11)
 * # .text:0x188 | 0x801EFC98 | size: 0x0
 * _restgpr_29:
 * /* 801EFC98 001E44F8  83 AB FF F4 *\/	lwz r29, -0xc(r11)
 * # .text:0x18C | 0x801EFC9C | size: 0x0
 * _restgpr_30:
 * /* 801EFC9C 001E44FC  83 CB FF F8 *\/	lwz r30, -0x8(r11)
 * # .text:0x190 | 0x801EFCA0 | size: 0x0
 * _restgpr_31:
 * /* 801EFCA0 001E4500  83 EB FF FC *\/	lwz r31, -0x4(r11)
 * /* 801EFCA4 001E4504  4E 80 00 20 *\/	blr
 * .endfn __restore_gpr
 * 
 * # .text:0x198 | 0x801EFCA8 | size: 0xEC
 * .fn __div2u, global
 * /* 801EFCA8 001E4508  2C 03 00 00 *\/	cmpwi r3, 0x0
 * /* 801EFCAC 001E450C  7C 60 00 34 *\/	cntlzw r0, r3
 * /* 801EFCB0 001E4510  7C 89 00 34 *\/	cntlzw r9, r4
 * /* 801EFCB4 001E4514  40 82 00 08 *\/	bne .L_801EFCBC
 * /* 801EFCB8 001E4518  38 09 00 20 *\/	addi r0, r9, 0x20
 * .L_801EFCBC:
 * /* 801EFCBC 001E451C  2C 05 00 00 *\/	cmpwi r5, 0x0
 * /* 801EFCC0 001E4520  7C A9 00 34 *\/	cntlzw r9, r5
 * /* 801EFCC4 001E4524  7C CA 00 34 *\/	cntlzw r10, r6
 * /* 801EFCC8 001E4528  40 82 00 08 *\/	bne .L_801EFCD0
 * /* 801EFCCC 001E452C  39 2A 00 20 *\/	addi r9, r10, 0x20
 * .L_801EFCD0:
 * /* 801EFCD0 001E4530  7C 00 48 00 *\/	cmpw r0, r9
 * /* 801EFCD4 001E4534  21 40 00 40 *\/	subfic r10, r0, 0x40
 * /* 801EFCD8 001E4538  41 81 00 B0 *\/	bgt .L_801EFD88
 * /* 801EFCDC 001E453C  39 29 00 01 *\/	addi r9, r9, 0x1
 * /* 801EFCE0 001E4540  21 29 00 40 *\/	subfic r9, r9, 0x40
 * /* 801EFCE4 001E4544  7C 00 4A 14 *\/	add r0, r0, r9
 * /* 801EFCE8 001E4548  7D 29 50 50 *\/	subf r9, r9, r10
 * /* 801EFCEC 001E454C  7D 29 03 A6 *\/	mtctr r9
 * /* 801EFCF0 001E4550  2C 09 00 20 *\/	cmpwi r9, 0x20
 * /* 801EFCF4 001E4554  38 E9 FF E0 *\/	subi r7, r9, 0x20
 * /* 801EFCF8 001E4558  41 80 00 10 *\/	blt .L_801EFD08
 * /* 801EFCFC 001E455C  7C 68 3C 30 *\/	srw r8, r3, r7
 * /* 801EFD00 001E4560  38 E0 00 00 *\/	li r7, 0x0
 * /* 801EFD04 001E4564  48 00 00 18 *\/	b .L_801EFD1C
 * .L_801EFD08:
 * /* 801EFD08 001E4568  7C 88 4C 30 *\/	srw r8, r4, r9
 * /* 801EFD0C 001E456C  20 E9 00 20 *\/	subfic r7, r9, 0x20
 * /* 801EFD10 001E4570  7C 67 38 30 *\/	slw r7, r3, r7
 * /* 801EFD14 001E4574  7D 08 3B 78 *\/	or r8, r8, r7
 * /* 801EFD18 001E4578  7C 67 4C 30 *\/	srw r7, r3, r9
 * .L_801EFD1C:
 * /* 801EFD1C 001E457C  2C 00 00 20 *\/	cmpwi r0, 0x20
 * /* 801EFD20 001E4580  31 20 FF E0 *\/	subic r9, r0, 0x20
 * /* 801EFD24 001E4584  41 80 00 10 *\/	blt .L_801EFD34
 * /* 801EFD28 001E4588  7C 83 48 30 *\/	slw r3, r4, r9
 * /* 801EFD2C 001E458C  38 80 00 00 *\/	li r4, 0x0
 * /* 801EFD30 001E4590  48 00 00 18 *\/	b .L_801EFD48
 * .L_801EFD34:
 * /* 801EFD34 001E4594  7C 63 00 30 *\/	slw r3, r3, r0
 * /* 801EFD38 001E4598  21 20 00 20 *\/	subfic r9, r0, 0x20
 * /* 801EFD3C 001E459C  7C 89 4C 30 *\/	srw r9, r4, r9
 * /* 801EFD40 001E45A0  7C 63 4B 78 *\/	or r3, r3, r9
 * /* 801EFD44 001E45A4  7C 84 00 30 *\/	slw r4, r4, r0
 * .L_801EFD48:
 * /* 801EFD48 001E45A8  39 40 FF FF *\/	li r10, -0x1
 * /* 801EFD4C 001E45AC  30 E7 00 00 *\/	addic r7, r7, 0x0
 * .L_801EFD50:
 * /* 801EFD50 001E45B0  7C 84 21 14 *\/	adde r4, r4, r4
 * /* 801EFD54 001E45B4  7C 63 19 14 *\/	adde r3, r3, r3
 * /* 801EFD58 001E45B8  7D 08 41 14 *\/	adde r8, r8, r8
 * /* 801EFD5C 001E45BC  7C E7 39 14 *\/	adde r7, r7, r7
 * /* 801EFD60 001E45C0  7C 06 40 10 *\/	subfc r0, r6, r8
 * /* 801EFD64 001E45C4  7D 25 39 11 *\/	subfe. r9, r5, r7
 * /* 801EFD68 001E45C8  41 80 00 10 *\/	blt .L_801EFD78
 * /* 801EFD6C 001E45CC  7C 08 03 78 *\/	mr r8, r0
 * /* 801EFD70 001E45D0  7D 27 4B 78 *\/	mr r7, r9
 * /* 801EFD74 001E45D4  30 0A 00 01 *\/	addic r0, r10, 0x1
 * .L_801EFD78:
 * /* 801EFD78 001E45D8  42 00 FF D8 *\/	bdnz .L_801EFD50
 * /* 801EFD7C 001E45DC  7C 84 21 14 *\/	adde r4, r4, r4
 * /* 801EFD80 001E45E0  7C 63 19 14 *\/	adde r3, r3, r3
 * /* 801EFD84 001E45E4  4E 80 00 20 *\/	blr
 * .L_801EFD88:
 * /* 801EFD88 001E45E8  38 80 00 00 *\/	li r4, 0x0
 * /* 801EFD8C 001E45EC  38 60 00 00 *\/	li r3, 0x0
 * /* 801EFD90 001E45F0  4E 80 00 20 *\/	blr
 * .endfn __div2u
 * 
 * # .text:0x284 | 0x801EFD94 | size: 0x138
 * .fn __div2i, global
 * /* 801EFD94 001E45F4  94 21 FF F0 *\/	stwu r1, -0x10(r1)
 * /* 801EFD98 001E45F8  54 69 00 01 *\/	clrrwi. r9, r3, 31
 * /* 801EFD9C 001E45FC  41 82 00 0C *\/	beq .L_801EFDA8
 * /* 801EFDA0 001E4600  20 84 00 00 *\/	subfic r4, r4, 0x0
 * /* 801EFDA4 001E4604  7C 63 01 90 *\/	subfze r3, r3
 * .L_801EFDA8:
 * /* 801EFDA8 001E4608  91 21 00 08 *\/	stw r9, 0x8(r1)
 * /* 801EFDAC 001E460C  54 AA 00 01 *\/	clrrwi. r10, r5, 31
 * /* 801EFDB0 001E4610  41 82 00 0C *\/	beq .L_801EFDBC
 * /* 801EFDB4 001E4614  20 C6 00 00 *\/	subfic r6, r6, 0x0
 * /* 801EFDB8 001E4618  7C A5 01 90 *\/	subfze r5, r5
 * .L_801EFDBC:
 * /* 801EFDBC 001E461C  91 41 00 0C *\/	stw r10, 0xc(r1)
 * /* 801EFDC0 001E4620  2C 03 00 00 *\/	cmpwi r3, 0x0
 * /* 801EFDC4 001E4624  7C 60 00 34 *\/	cntlzw r0, r3
 * /* 801EFDC8 001E4628  7C 89 00 34 *\/	cntlzw r9, r4
 * /* 801EFDCC 001E462C  40 82 00 08 *\/	bne .L_801EFDD4
 * /* 801EFDD0 001E4630  38 09 00 20 *\/	addi r0, r9, 0x20
 * .L_801EFDD4:
 * /* 801EFDD4 001E4634  2C 05 00 00 *\/	cmpwi r5, 0x0
 * /* 801EFDD8 001E4638  7C A9 00 34 *\/	cntlzw r9, r5
 * /* 801EFDDC 001E463C  7C CA 00 34 *\/	cntlzw r10, r6
 * /* 801EFDE0 001E4640  40 82 00 08 *\/	bne .L_801EFDE8
 * /* 801EFDE4 001E4644  39 2A 00 20 *\/	addi r9, r10, 0x20
 * .L_801EFDE8:
 * /* 801EFDE8 001E4648  7C 00 48 00 *\/	cmpw r0, r9
 * /* 801EFDEC 001E464C  21 40 00 40 *\/	subfic r10, r0, 0x40
 * /* 801EFDF0 001E4650  41 81 00 CC *\/	bgt .L_801EFEBC
 * /* 801EFDF4 001E4654  39 29 00 01 *\/	addi r9, r9, 0x1
 * /* 801EFDF8 001E4658  21 29 00 40 *\/	subfic r9, r9, 0x40
 * /* 801EFDFC 001E465C  7C 00 4A 14 *\/	add r0, r0, r9
 * /* 801EFE00 001E4660  7D 29 50 50 *\/	subf r9, r9, r10
 * /* 801EFE04 001E4664  7D 29 03 A6 *\/	mtctr r9
 * /* 801EFE08 001E4668  2C 09 00 20 *\/	cmpwi r9, 0x20
 * /* 801EFE0C 001E466C  38 E9 FF E0 *\/	subi r7, r9, 0x20
 * /* 801EFE10 001E4670  41 80 00 10 *\/	blt .L_801EFE20
 * /* 801EFE14 001E4674  7C 68 3C 30 *\/	srw r8, r3, r7
 * /* 801EFE18 001E4678  38 E0 00 00 *\/	li r7, 0x0
 * /* 801EFE1C 001E467C  48 00 00 18 *\/	b .L_801EFE34
 * .L_801EFE20:
 * /* 801EFE20 001E4680  7C 88 4C 30 *\/	srw r8, r4, r9
 * /* 801EFE24 001E4684  20 E9 00 20 *\/	subfic r7, r9, 0x20
 * /* 801EFE28 001E4688  7C 67 38 30 *\/	slw r7, r3, r7
 * /* 801EFE2C 001E468C  7D 08 3B 78 *\/	or r8, r8, r7
 * /* 801EFE30 001E4690  7C 67 4C 30 *\/	srw r7, r3, r9
 * .L_801EFE34:
 * /* 801EFE34 001E4694  2C 00 00 20 *\/	cmpwi r0, 0x20
 * /* 801EFE38 001E4698  31 20 FF E0 *\/	subic r9, r0, 0x20
 * /* 801EFE3C 001E469C  41 80 00 10 *\/	blt .L_801EFE4C
 * /* 801EFE40 001E46A0  7C 83 48 30 *\/	slw r3, r4, r9
 * /* 801EFE44 001E46A4  38 80 00 00 *\/	li r4, 0x0
 * /* 801EFE48 001E46A8  48 00 00 18 *\/	b .L_801EFE60
 * .L_801EFE4C:
 * /* 801EFE4C 001E46AC  7C 63 00 30 *\/	slw r3, r3, r0
 * /* 801EFE50 001E46B0  21 20 00 20 *\/	subfic r9, r0, 0x20
 * /* 801EFE54 001E46B4  7C 89 4C 30 *\/	srw r9, r4, r9
 * /* 801EFE58 001E46B8  7C 63 4B 78 *\/	or r3, r3, r9
 * /* 801EFE5C 001E46BC  7C 84 00 30 *\/	slw r4, r4, r0
 * .L_801EFE60:
 * /* 801EFE60 001E46C0  39 40 FF FF *\/	li r10, -0x1
 * /* 801EFE64 001E46C4  30 E7 00 00 *\/	addic r7, r7, 0x0
 * .L_801EFE68:
 * /* 801EFE68 001E46C8  7C 84 21 14 *\/	adde r4, r4, r4
 * /* 801EFE6C 001E46CC  7C 63 19 14 *\/	adde r3, r3, r3
 * /* 801EFE70 001E46D0  7D 08 41 14 *\/	adde r8, r8, r8
 * /* 801EFE74 001E46D4  7C E7 39 14 *\/	adde r7, r7, r7
 * /* 801EFE78 001E46D8  7C 06 40 10 *\/	subfc r0, r6, r8
 * /* 801EFE7C 001E46DC  7D 25 39 11 *\/	subfe. r9, r5, r7
 * /* 801EFE80 001E46E0  41 80 00 10 *\/	blt .L_801EFE90
 * /* 801EFE84 001E46E4  7C 08 03 78 *\/	mr r8, r0
 * /* 801EFE88 001E46E8  7D 27 4B 78 *\/	mr r7, r9
 * /* 801EFE8C 001E46EC  30 0A 00 01 *\/	addic r0, r10, 0x1
 * .L_801EFE90:
 * /* 801EFE90 001E46F0  42 00 FF D8 *\/	bdnz .L_801EFE68
 * /* 801EFE94 001E46F4  7C 84 21 14 *\/	adde r4, r4, r4
 * /* 801EFE98 001E46F8  7C 63 19 14 *\/	adde r3, r3, r3
 * /* 801EFE9C 001E46FC  81 21 00 08 *\/	lwz r9, 0x8(r1)
 * /* 801EFEA0 001E4700  81 41 00 0C *\/	lwz r10, 0xc(r1)
 * /* 801EFEA4 001E4704  7D 27 52 79 *\/	xor. r7, r9, r10
 * /* 801EFEA8 001E4708  41 82 00 1C *\/	beq .L_801EFEC4
 * /* 801EFEAC 001E470C  2C 09 00 00 *\/	cmpwi r9, 0x0
 * /* 801EFEB0 001E4710  20 84 00 00 *\/	subfic r4, r4, 0x0
 * /* 801EFEB4 001E4714  7C 63 01 90 *\/	subfze r3, r3
 * /* 801EFEB8 001E4718  48 00 00 0C *\/	b .L_801EFEC4
 * .L_801EFEBC:
 * /* 801EFEBC 001E471C  38 80 00 00 *\/	li r4, 0x0
 * /* 801EFEC0 001E4720  38 60 00 00 *\/	li r3, 0x0
 * .L_801EFEC4:
 * /* 801EFEC4 001E4724  38 21 00 10 *\/	addi r1, r1, 0x10
 * /* 801EFEC8 001E4728  4E 80 00 20 *\/	blr
 * .endfn __div2i
 * 
 * # .text:0x3BC | 0x801EFECC | size: 0xE4
 * .fn __mod2u, global
 * /* 801EFECC 001E472C  2C 03 00 00 *\/	cmpwi r3, 0x0
 * /* 801EFED0 001E4730  7C 60 00 34 *\/	cntlzw r0, r3
 * /* 801EFED4 001E4734  7C 89 00 34 *\/	cntlzw r9, r4
 * /* 801EFED8 001E4738  40 82 00 08 *\/	bne .L_801EFEE0
 * /* 801EFEDC 001E473C  38 09 00 20 *\/	addi r0, r9, 0x20
 * .L_801EFEE0:
 * /* 801EFEE0 001E4740  2C 05 00 00 *\/	cmpwi r5, 0x0
 * /* 801EFEE4 001E4744  7C A9 00 34 *\/	cntlzw r9, r5
 * /* 801EFEE8 001E4748  7C CA 00 34 *\/	cntlzw r10, r6
 * /* 801EFEEC 001E474C  40 82 00 08 *\/	bne .L_801EFEF4
 * /* 801EFEF0 001E4750  39 2A 00 20 *\/	addi r9, r10, 0x20
 * .L_801EFEF4:
 * /* 801EFEF4 001E4754  7C 00 48 00 *\/	cmpw r0, r9
 * /* 801EFEF8 001E4758  21 40 00 40 *\/	subfic r10, r0, 0x40
 * /* 801EFEFC 001E475C  4D 81 00 20 *\/	bgtlr
 * /* 801EFF00 001E4760  39 29 00 01 *\/	addi r9, r9, 0x1
 * /* 801EFF04 001E4764  21 29 00 40 *\/	subfic r9, r9, 0x40
 * /* 801EFF08 001E4768  7C 00 4A 14 *\/	add r0, r0, r9
 * /* 801EFF0C 001E476C  7D 29 50 50 *\/	subf r9, r9, r10
 * /* 801EFF10 001E4770  7D 29 03 A6 *\/	mtctr r9
 * /* 801EFF14 001E4774  2C 09 00 20 *\/	cmpwi r9, 0x20
 * /* 801EFF18 001E4778  38 E9 FF E0 *\/	subi r7, r9, 0x20
 * /* 801EFF1C 001E477C  41 80 00 10 *\/	blt .L_801EFF2C
 * /* 801EFF20 001E4780  7C 68 3C 30 *\/	srw r8, r3, r7
 * /* 801EFF24 001E4784  38 E0 00 00 *\/	li r7, 0x0
 * /* 801EFF28 001E4788  48 00 00 18 *\/	b .L_801EFF40
 * .L_801EFF2C:
 * /* 801EFF2C 001E478C  7C 88 4C 30 *\/	srw r8, r4, r9
 * /* 801EFF30 001E4790  20 E9 00 20 *\/	subfic r7, r9, 0x20
 * /* 801EFF34 001E4794  7C 67 38 30 *\/	slw r7, r3, r7
 * /* 801EFF38 001E4798  7D 08 3B 78 *\/	or r8, r8, r7
 * /* 801EFF3C 001E479C  7C 67 4C 30 *\/	srw r7, r3, r9
 * .L_801EFF40:
 * /* 801EFF40 001E47A0  2C 00 00 20 *\/	cmpwi r0, 0x20
 * /* 801EFF44 001E47A4  31 20 FF E0 *\/	subic r9, r0, 0x20
 * /* 801EFF48 001E47A8  41 80 00 10 *\/	blt .L_801EFF58
 * /* 801EFF4C 001E47AC  7C 83 48 30 *\/	slw r3, r4, r9
 * /* 801EFF50 001E47B0  38 80 00 00 *\/	li r4, 0x0
 * /* 801EFF54 001E47B4  48 00 00 18 *\/	b .L_801EFF6C
 * .L_801EFF58:
 * /* 801EFF58 001E47B8  7C 63 00 30 *\/	slw r3, r3, r0
 * /* 801EFF5C 001E47BC  21 20 00 20 *\/	subfic r9, r0, 0x20
 * /* 801EFF60 001E47C0  7C 89 4C 30 *\/	srw r9, r4, r9
 * /* 801EFF64 001E47C4  7C 63 4B 78 *\/	or r3, r3, r9
 * /* 801EFF68 001E47C8  7C 84 00 30 *\/	slw r4, r4, r0
 * .L_801EFF6C:
 * /* 801EFF6C 001E47CC  39 40 FF FF *\/	li r10, -0x1
 * /* 801EFF70 001E47D0  30 E7 00 00 *\/	addic r7, r7, 0x0
 * .L_801EFF74:
 * /* 801EFF74 001E47D4  7C 84 21 14 *\/	adde r4, r4, r4
 * /* 801EFF78 001E47D8  7C 63 19 14 *\/	adde r3, r3, r3
 * /* 801EFF7C 001E47DC  7D 08 41 14 *\/	adde r8, r8, r8
 * /* 801EFF80 001E47E0  7C E7 39 14 *\/	adde r7, r7, r7
 * /* 801EFF84 001E47E4  7C 06 40 10 *\/	subfc r0, r6, r8
 * /* 801EFF88 001E47E8  7D 25 39 11 *\/	subfe. r9, r5, r7
 * /* 801EFF8C 001E47EC  41 80 00 10 *\/	blt .L_801EFF9C
 * /* 801EFF90 001E47F0  7C 08 03 78 *\/	mr r8, r0
 * /* 801EFF94 001E47F4  7D 27 4B 78 *\/	mr r7, r9
 * /* 801EFF98 001E47F8  30 0A 00 01 *\/	addic r0, r10, 0x1
 * .L_801EFF9C:
 * /* 801EFF9C 001E47FC  42 00 FF D8 *\/	bdnz .L_801EFF74
 * /* 801EFFA0 001E4800  7D 04 43 78 *\/	mr r4, r8
 * /* 801EFFA4 001E4804  7C E3 3B 78 *\/	mr r3, r7
 * /* 801EFFA8 001E4808  4E 80 00 20 *\/	blr
 * /* 801EFFAC 001E480C  4E 80 00 20 *\/	blr
 * .endfn __mod2u
 * 
 * # .text:0x4A0 | 0x801EFFB0 | size: 0x10C
 * .fn fn_801EFFB0, global
 * /* 801EFFB0 001E4810  2F 83 00 00 *\/	cmpwi cr7, r3, 0x0
 * /* 801EFFB4 001E4814  40 9C 00 0C *\/	bge cr7, .L_801EFFC0
 * /* 801EFFB8 001E4818  20 84 00 00 *\/	subfic r4, r4, 0x0
 * /* 801EFFBC 001E481C  7C 63 01 90 *\/	subfze r3, r3
 * .L_801EFFC0:
 * /* 801EFFC0 001E4820  2C 05 00 00 *\/	cmpwi r5, 0x0
 * /* 801EFFC4 001E4824  40 80 00 0C *\/	bge .L_801EFFD0
 * /* 801EFFC8 001E4828  20 C6 00 00 *\/	subfic r6, r6, 0x0
 * /* 801EFFCC 001E482C  7C A5 01 90 *\/	subfze r5, r5
 * .L_801EFFD0:
 * /* 801EFFD0 001E4830  2C 03 00 00 *\/	cmpwi r3, 0x0
 * /* 801EFFD4 001E4834  7C 60 00 34 *\/	cntlzw r0, r3
 * /* 801EFFD8 001E4838  7C 89 00 34 *\/	cntlzw r9, r4
 * /* 801EFFDC 001E483C  40 82 00 08 *\/	bne .L_801EFFE4
 * /* 801EFFE0 001E4840  38 09 00 20 *\/	addi r0, r9, 0x20
 * .L_801EFFE4:
 * /* 801EFFE4 001E4844  2C 05 00 00 *\/	cmpwi r5, 0x0
 * /* 801EFFE8 001E4848  7C A9 00 34 *\/	cntlzw r9, r5
 * /* 801EFFEC 001E484C  7C CA 00 34 *\/	cntlzw r10, r6
 * /* 801EFFF0 001E4850  40 82 00 08 *\/	bne .L_801EFFF8
 * /* 801EFFF4 001E4854  39 2A 00 20 *\/	addi r9, r10, 0x20
 * .L_801EFFF8:
 * /* 801EFFF8 001E4858  7C 00 48 00 *\/	cmpw r0, r9
 * /* 801EFFFC 001E485C  21 40 00 40 *\/	subfic r10, r0, 0x40
 * /* 801F0000 001E4860  41 81 00 AC *\/	bgt .L_801F00AC
 * /* 801F0004 001E4864  39 29 00 01 *\/	addi r9, r9, 0x1
 * /* 801F0008 001E4868  21 29 00 40 *\/	subfic r9, r9, 0x40
 * /* 801F000C 001E486C  7C 00 4A 14 *\/	add r0, r0, r9
 * /* 801F0010 001E4870  7D 29 50 50 *\/	subf r9, r9, r10
 * /* 801F0014 001E4874  7D 29 03 A6 *\/	mtctr r9
 * /* 801F0018 001E4878  2C 09 00 20 *\/	cmpwi r9, 0x20
 * /* 801F001C 001E487C  38 E9 FF E0 *\/	subi r7, r9, 0x20
 * /* 801F0020 001E4880  41 80 00 10 *\/	blt .L_801F0030
 * /* 801F0024 001E4884  7C 68 3C 30 *\/	srw r8, r3, r7
 * /* 801F0028 001E4888  38 E0 00 00 *\/	li r7, 0x0
 * /* 801F002C 001E488C  48 00 00 18 *\/	b .L_801F0044
 * .L_801F0030:
 * /* 801F0030 001E4890  7C 88 4C 30 *\/	srw r8, r4, r9
 * /* 801F0034 001E4894  20 E9 00 20 *\/	subfic r7, r9, 0x20
 * /* 801F0038 001E4898  7C 67 38 30 *\/	slw r7, r3, r7
 * /* 801F003C 001E489C  7D 08 3B 78 *\/	or r8, r8, r7
 * /* 801F0040 001E48A0  7C 67 4C 30 *\/	srw r7, r3, r9
 * .L_801F0044:
 * /* 801F0044 001E48A4  2C 00 00 20 *\/	cmpwi r0, 0x20
 * /* 801F0048 001E48A8  31 20 FF E0 *\/	subic r9, r0, 0x20
 * /* 801F004C 001E48AC  41 80 00 10 *\/	blt .L_801F005C
 * /* 801F0050 001E48B0  7C 83 48 30 *\/	slw r3, r4, r9
 * /* 801F0054 001E48B4  38 80 00 00 *\/	li r4, 0x0
 * /* 801F0058 001E48B8  48 00 00 18 *\/	b .L_801F0070
 * .L_801F005C:
 * /* 801F005C 001E48BC  7C 63 00 30 *\/	slw r3, r3, r0
 * /* 801F0060 001E48C0  21 20 00 20 *\/	subfic r9, r0, 0x20
 * /* 801F0064 001E48C4  7C 89 4C 30 *\/	srw r9, r4, r9
 * /* 801F0068 001E48C8  7C 63 4B 78 *\/	or r3, r3, r9
 * /* 801F006C 001E48CC  7C 84 00 30 *\/	slw r4, r4, r0
 * .L_801F0070:
 * /* 801F0070 001E48D0  39 40 FF FF *\/	li r10, -0x1
 * /* 801F0074 001E48D4  30 E7 00 00 *\/	addic r7, r7, 0x0
 * .L_801F0078:
 * /* 801F0078 001E48D8  7C 84 21 14 *\/	adde r4, r4, r4
 * /* 801F007C 001E48DC  7C 63 19 14 *\/	adde r3, r3, r3
 * /* 801F0080 001E48E0  7D 08 41 14 *\/	adde r8, r8, r8
 * /* 801F0084 001E48E4  7C E7 39 14 *\/	adde r7, r7, r7
 * /* 801F0088 001E48E8  7C 06 40 10 *\/	subfc r0, r6, r8
 * /* 801F008C 001E48EC  7D 25 39 11 *\/	subfe. r9, r5, r7
 * /* 801F0090 001E48F0  41 80 00 10 *\/	blt .L_801F00A0
 * /* 801F0094 001E48F4  7C 08 03 78 *\/	mr r8, r0
 * /* 801F0098 001E48F8  7D 27 4B 78 *\/	mr r7, r9
 * /* 801F009C 001E48FC  30 0A 00 01 *\/	addic r0, r10, 0x1
 * .L_801F00A0:
 * /* 801F00A0 001E4900  42 00 FF D8 *\/	bdnz .L_801F0078
 * /* 801F00A4 001E4904  7D 04 43 78 *\/	mr r4, r8
 * /* 801F00A8 001E4908  7C E3 3B 78 *\/	mr r3, r7
 * .L_801F00AC:
 * /* 801F00AC 001E490C  4C 9C 00 20 *\/	bgelr cr7
 * /* 801F00B0 001E4910  20 84 00 00 *\/	subfic r4, r4, 0x0
 * /* 801F00B4 001E4914  7C 63 01 90 *\/	subfze r3, r3
 * /* 801F00B8 001E4918  4E 80 00 20 *\/	blr
 * .endfn fn_801EFFB0
 * 
 * # .text:0x5AC | 0x801F00BC | size: 0x24
 * .fn __shl2i, global
 * /* 801F00BC 001E491C  21 05 00 20 *\/	subfic r8, r5, 0x20
 * /* 801F00C0 001E4920  31 25 FF E0 *\/	subic r9, r5, 0x20
 * /* 801F00C4 001E4924  7C 63 28 30 *\/	slw r3, r3, r5
 * /* 801F00C8 001E4928  7C 8A 44 30 *\/	srw r10, r4, r8
 * /* 801F00CC 001E492C  7C 63 53 78 *\/	or r3, r3, r10
 * /* 801F00D0 001E4930  7C 8A 48 30 *\/	slw r10, r4, r9
 * /* 801F00D4 001E4934  7C 63 53 78 *\/	or r3, r3, r10
 * /* 801F00D8 001E4938  7C 84 28 30 *\/	slw r4, r4, r5
 * /* 801F00DC 001E493C  4E 80 00 20 *\/	blr
 * .endfn __shl2i
 * 
 * # .text:0x5D0 | 0x801F00E0 | size: 0x24
 * .fn __shr2u, global
 * /* 801F00E0 001E4940  21 05 00 20 *\/	subfic r8, r5, 0x20
 * /* 801F00E4 001E4944  31 25 FF E0 *\/	subic r9, r5, 0x20
 * /* 801F00E8 001E4948  7C 84 2C 30 *\/	srw r4, r4, r5
 * /* 801F00EC 001E494C  7C 6A 40 30 *\/	slw r10, r3, r8
 * /* 801F00F0 001E4950  7C 84 53 78 *\/	or r4, r4, r10
 * /* 801F00F4 001E4954  7C 6A 4C 30 *\/	srw r10, r3, r9
 * /* 801F00F8 001E4958  7C 84 53 78 *\/	or r4, r4, r10
 * /* 801F00FC 001E495C  7C 63 2C 30 *\/	srw r3, r3, r5
 * /* 801F0100 001E4960  4E 80 00 20 *\/	blr
 * .endfn __shr2u
 * 
 * # .text:0x5F4 | 0x801F0104 | size: 0x28
 * .fn __shr2i, global
 * /* 801F0104 001E4964  21 05 00 20 *\/	subfic r8, r5, 0x20
 * /* 801F0108 001E4968  35 25 FF E0 *\/	subic. r9, r5, 0x20
 * /* 801F010C 001E496C  7C 84 2C 30 *\/	srw r4, r4, r5
 * /* 801F0110 001E4970  7C 6A 40 30 *\/	slw r10, r3, r8
 * /* 801F0114 001E4974  7C 84 53 78 *\/	or r4, r4, r10
 * /* 801F0118 001E4978  7C 6A 4E 30 *\/	sraw r10, r3, r9
 * /* 801F011C 001E497C  40 81 00 08 *\/	ble .L_801F0124
 * /* 801F0120 001E4980  7C 84 53 78 *\/	or r4, r4, r10
 * .L_801F0124:
 * /* 801F0124 001E4984  7C 63 2E 30 *\/	sraw r3, r3, r5
 * /* 801F0128 001E4988  4E 80 00 20 *\/	blr
 * .endfn __shr2i
 * 
 * # .text:0x61C | 0x801F012C | size: 0xB4
 * .fn fn_801F012C, global
 * /* 801F012C 001E498C  94 21 FF F0 *\/	stwu r1, -0x10(r1)
 * /* 801F0130 001E4990  54 65 00 01 *\/	clrrwi. r5, r3, 31
 * /* 801F0134 001E4994  41 82 00 0C *\/	beq .L_801F0140
 * /* 801F0138 001E4998  20 84 00 00 *\/	subfic r4, r4, 0x0
 * /* 801F013C 001E499C  7C 63 01 90 *\/	subfze r3, r3
 * .L_801F0140:
 * /* 801F0140 001E49A0  7C 67 23 79 *\/	or. r7, r3, r4
 * /* 801F0144 001E49A4  38 C0 00 00 *\/	li r6, 0x0
 * /* 801F0148 001E49A8  41 82 00 80 *\/	beq .L_801F01C8
 * /* 801F014C 001E49AC  7C 67 00 34 *\/	cntlzw r7, r3
 * /* 801F0150 001E49B0  7C 88 00 34 *\/	cntlzw r8, r4
 * /* 801F0154 001E49B4  54 E9 D0 08 *\/	extlwi r9, r7, 5, 26
 * /* 801F0158 001E49B8  7D 29 FE 70 *\/	srawi r9, r9, 31
 * /* 801F015C 001E49BC  7D 29 40 38 *\/	and r9, r9, r8
 * /* 801F0160 001E49C0  7C E7 4A 14 *\/	add r7, r7, r9
 * /* 801F0164 001E49C4  21 07 00 20 *\/	subfic r8, r7, 0x20
 * /* 801F0168 001E49C8  31 27 FF E0 *\/	subic r9, r7, 0x20
 * /* 801F016C 001E49CC  7C 63 38 30 *\/	slw r3, r3, r7
 * /* 801F0170 001E49D0  7C 8A 44 30 *\/	srw r10, r4, r8
 * /* 801F0174 001E49D4  7C 63 53 78 *\/	or r3, r3, r10
 * /* 801F0178 001E49D8  7C 8A 48 30 *\/	slw r10, r4, r9
 * /* 801F017C 001E49DC  7C 63 53 78 *\/	or r3, r3, r10
 * /* 801F0180 001E49E0  7C 84 38 30 *\/	slw r4, r4, r7
 * /* 801F0184 001E49E4  7C C7 30 50 *\/	subf r6, r7, r6
 * /* 801F0188 001E49E8  54 87 05 7E *\/	clrlwi r7, r4, 21
 * /* 801F018C 001E49EC  2C 07 04 00 *\/	cmpwi r7, 0x400
 * /* 801F0190 001E49F0  38 C6 04 3E *\/	addi r6, r6, 0x43e
 * /* 801F0194 001E49F4  41 80 00 1C *\/	blt .L_801F01B0
 * /* 801F0198 001E49F8  41 81 00 0C *\/	bgt .L_801F01A4
 * /* 801F019C 001E49FC  54 87 05 29 *\/	rlwinm. r7, r4, 0, 20, 20
 * /* 801F01A0 001E4A00  41 82 00 10 *\/	beq .L_801F01B0
 * .L_801F01A4:
 * /* 801F01A4 001E4A04  30 84 08 00 *\/	addic r4, r4, 0x800
 * /* 801F01A8 001E4A08  7C 63 01 94 *\/	addze r3, r3
 * /* 801F01AC 001E4A0C  7C C6 01 94 *\/	addze r6, r6
 * .L_801F01B0:
 * /* 801F01B0 001E4A10  54 84 A8 3E *\/	rotrwi r4, r4, 11
 * /* 801F01B4 001E4A14  50 64 A8 14 *\/	rlwimi r4, r3, 21, 0, 10
 * /* 801F01B8 001E4A18  54 63 AB 3E *\/	extrwi r3, r3, 20, 1
 * /* 801F01BC 001E4A1C  54 C6 A0 16 *\/	slwi r6, r6, 20
 * /* 801F01C0 001E4A20  7C C3 1B 78 *\/	or r3, r6, r3
 * /* 801F01C4 001E4A24  7C A3 1B 78 *\/	or r3, r5, r3
 * .L_801F01C8:
 * /* 801F01C8 001E4A28  90 61 00 08 *\/	stw r3, 0x8(r1)
 * /* 801F01CC 001E4A2C  90 81 00 0C *\/	stw r4, 0xc(r1)
 * /* 801F01D0 001E4A30  C8 21 00 08 *\/	lfd f1, 0x8(r1)
 * /* 801F01D4 001E4A34  FC 20 08 18 *\/	frsp f1, f1
 * /* 801F01D8 001E4A38  38 21 00 10 *\/	addi r1, r1, 0x10
 * /* 801F01DC 001E4A3C  4E 80 00 20 *\/	blr
 * .endfn fn_801F012C
 * 
 * # .text:0x6D0 | 0x801F01E0 | size: 0xCC
 * .fn fn_801F01E0, global
 * /* 801F01E0 001E4A40  94 21 FF F0 *\/	stwu r1, -0x10(r1)
 * /* 801F01E4 001E4A44  D8 21 00 08 *\/	stfd f1, 0x8(r1)
 * /* 801F01E8 001E4A48  80 61 00 08 *\/	lwz r3, 0x8(r1)
 * /* 801F01EC 001E4A4C  80 81 00 0C *\/	lwz r4, 0xc(r1)
 * /* 801F01F0 001E4A50  54 65 65 7E *\/	extrwi r5, r3, 11, 1
 * /* 801F01F4 001E4A54  28 05 03 FF *\/	cmplwi r5, 0x3ff
 * /* 801F01F8 001E4A58  40 80 00 10 *\/	bge .L_801F0208
 * /* 801F01FC 001E4A5C  38 60 00 00 *\/	li r3, 0x0
 * /* 801F0200 001E4A60  38 80 00 00 *\/	li r4, 0x0
 * /* 801F0204 001E4A64  48 00 00 A0 *\/	b .L_801F02A4
 * .L_801F0208:
 * /* 801F0208 001E4A68  7C 66 1B 78 *\/	mr r6, r3
 * /* 801F020C 001E4A6C  54 63 03 3E *\/	clrlwi r3, r3, 12
 * /* 801F0210 001E4A70  64 63 00 10 *\/	oris r3, r3, 0x10
 * /* 801F0214 001E4A74  38 A5 FB CD *\/	subi r5, r5, 0x433
 * /* 801F0218 001E4A78  2C 05 00 00 *\/	cmpwi r5, 0x0
 * /* 801F021C 001E4A7C  40 80 00 2C *\/	bge .L_801F0248
 * /* 801F0220 001E4A80  7C A5 00 D0 *\/	neg r5, r5
 * /* 801F0224 001E4A84  21 05 00 20 *\/	subfic r8, r5, 0x20
 * /* 801F0228 001E4A88  31 25 FF E0 *\/	subic r9, r5, 0x20
 * /* 801F022C 001E4A8C  7C 84 2C 30 *\/	srw r4, r4, r5
 * /* 801F0230 001E4A90  7C 6A 40 30 *\/	slw r10, r3, r8
 * /* 801F0234 001E4A94  7C 84 53 78 *\/	or r4, r4, r10
 * /* 801F0238 001E4A98  7C 6A 4C 30 *\/	srw r10, r3, r9
 * /* 801F023C 001E4A9C  7C 84 53 78 *\/	or r4, r4, r10
 * /* 801F0240 001E4AA0  7C 63 2C 30 *\/	srw r3, r3, r5
 * /* 801F0244 001E4AA4  48 00 00 50 *\/	b .L_801F0294
 * .L_801F0248:
 * /* 801F0248 001E4AA8  2C 05 00 0A *\/	cmpwi r5, 0xa
 * /* 801F024C 001E4AAC  40 A1 00 28 *\/	ble+ .L_801F0274
 * /* 801F0250 001E4AB0  54 C6 00 01 *\/	clrrwi. r6, r6, 31
 * /* 801F0254 001E4AB4  41 82 00 10 *\/	beq .L_801F0264
 * /* 801F0258 001E4AB8  3C 60 80 00 *\/	lis r3, 0x8000
 * /* 801F025C 001E4ABC  38 80 00 00 *\/	li r4, 0x0
 * /* 801F0260 001E4AC0  48 00 00 44 *\/	b .L_801F02A4
 * .L_801F0264:
 * /* 801F0264 001E4AC4  3C 60 7F FF *\/	lis r3, 0x7fff
 * /* 801F0268 001E4AC8  60 63 FF FF *\/	ori r3, r3, 0xffff
 * /* 801F026C 001E4ACC  38 80 FF FF *\/	li r4, -0x1
 * /* 801F0270 001E4AD0  48 00 00 34 *\/	b .L_801F02A4
 * .L_801F0274:
 * /* 801F0274 001E4AD4  21 05 00 20 *\/	subfic r8, r5, 0x20
 * /* 801F0278 001E4AD8  31 25 FF E0 *\/	subic r9, r5, 0x20
 * /* 801F027C 001E4ADC  7C 63 28 30 *\/	slw r3, r3, r5
 * /* 801F0280 001E4AE0  7C 8A 44 30 *\/	srw r10, r4, r8
 * /* 801F0284 001E4AE4  7C 63 53 78 *\/	or r3, r3, r10
 * /* 801F0288 001E4AE8  7C 8A 48 30 *\/	slw r10, r4, r9
 * /* 801F028C 001E4AEC  7C 63 53 78 *\/	or r3, r3, r10
 * /* 801F0290 001E4AF0  7C 84 28 30 *\/	slw r4, r4, r5
 * .L_801F0294:
 * /* 801F0294 001E4AF4  54 C6 00 01 *\/	clrrwi. r6, r6, 31
 * /* 801F0298 001E4AF8  41 82 00 0C *\/	beq .L_801F02A4
 * /* 801F029C 001E4AFC  20 84 00 00 *\/	subfic r4, r4, 0x0
 * /* 801F02A0 001E4B00  7C 63 01 90 *\/	subfze r3, r3
 * .L_801F02A4:
 * /* 801F02A4 001E4B04  38 21 00 10 *\/	addi r1, r1, 0x10
 * /* 801F02A8 001E4B08  4E 80 00 20 *\/	blr
 * .endfn fn_801F01E0
 * 
 * # .text:0x79C | 0x801F02AC | size: 0x8
 * # GetR2()
 * .fn GetR2__Fv_801F02AC, global
 * /* 801F02AC 001E4B0C  7C 43 13 78 *\/	mr r3, r2
 * /* 801F02B0 001E4B10  4E 80 00 20 *\/	blr
 * .endfn GetR2__Fv_801F02AC
 */
M2C_UNK fn_801EFB10(void) {
    return 0;
}
