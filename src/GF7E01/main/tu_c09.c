#include "types.h"

/* GF7E01 0x80186B70-0x8018983C: the display-list emitter bank.
 *
 * Every routine in this unit writes GX command bytes into the global
 * write-gather stream lbl_80386AF0, a record whose last two words are the
 * write cursor and the buffer end:
 *
 *     struct { u32 pad0; u32 pad4; u8 *cur; u8 *end; }
 *
 * Two writer idioms appear in the shipped code and both are reproduced here
 * literally rather than through a helper, because they are inlined at every
 * call site:
 *
 *   - the bounded writer (fn_80186B70 .. fn_801884DC) tests cur + n against
 *     end and, when the write would overrun, calls fn_8018199C, which invokes
 *     the drain callback stored at lbl_80386AF4; the test happens once per
 *     command group, and command words are emitted byte by byte;
 *   - the unchecked writer (fn_8018898C .. fn_8018964C) commits the cursor
 *     first and then stores the value as a byte, halfword, word or float.
 *
 * The instruction scheduling of these routines (the bit assembly interleaved
 * with the stream stores, plus the -use_lmw_stmw frames) is what the shipped
 * object contains, so each function below is transcribed 1:1 from the retail
 * instructions.  That is byte-exact and reproduces the retail relocation set
 * (R_PPC_EMB_SDA21 on every lbl_80386AF0 / lbl_8038AF8x operand, R_PPC_REL24
 * on the drain callback, R_PPC_ADDR16_HA/LO on jumptable_80295E08), so the
 * object links at its original address.  C forms were tried for the smallest
 * writers; mwcc re-associates the constant folds and re-homes the cursor
 * register, so they do not reach the retail bytes at any installed compiler.
 *
 * Two details of the transcription:
 *   - small-data operands are written `sym@hiword(r0)`: for a symbol declared
 *     <= 8 bytes that is the CodeWarrior inline-assembler spelling which emits
 *     R_PPC_EMB_SDA21 with addend 0, exactly what the retail operands carry;
 *   - the two `li rN, lbl@sda21` instructions materialise an SDA address
 *     rather than load through it, so they are written `la rN, lbl`: that is
 *     the one spelling which leaves a bare R_PPC_EMB_SDA21 on an addi, with the
 *     register field clear for the linker to complete against r13, which is
 *     exactly the retail object bytes (fn_80188CD8 at 0x80188CDC/0x80188CEC).
 */

extern u32 lbl_80386AF0;
extern u64 lbl_80385A38;
extern u64 lbl_80385A40;
extern u64 lbl_80386AF8;
extern u8 jumptable_80295E08[];
extern const u32 lbl_8038AF80;
extern const u32 lbl_8038AF84;
extern const u32 lbl_8038AF88;
extern void fn_8018199C(void);

extern void fn_80186B70(void);
extern void fn_80186E00(void);
extern void fn_80187260(void);
extern void fn_80187990(void);
extern void fn_80188110(void);
extern void fn_801884DC(void);
extern void fn_8018898C(void);
extern void fn_80188B60(void);
extern void fn_80188CD8(void);
extern void fn_80188D50(void);
extern void fn_80188D88(void);
extern void fn_8018916C(void);
extern void fn_801891D4(void);
extern void fn_80189314(void);
extern void fn_8018939C(void);
extern void fn_8018964C(void);

asm void fn_80186B70(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr r25, r3
    mr r31, r4
    mr r26, r5
    mr r27, r6
    mr r28, r7
    mr r29, r8
    mr r30, r9
    lwz r10, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r10)
    lwz r0, 0xc(r10)
    addi r3, r3, 0x1
    cmplw r3, r0
    ble L_80186BB8
    bl fn_8018199C
L_80186BB8:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x61
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80186BEC
    bl fn_8018199C
L_80186BEC:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r7, 0xfe
    li r6, 0x3
    li r5, 0xff
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x1
    cmplw r3, r0
    ble L_80186C64
    bl fn_8018199C
L_80186C64:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x61
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80186C98
    bl fn_8018199C
L_80186C98:
    lwz r4, lbl_80386AF0@hiword(r0)
    clrlwi r3, r31, 16
    slwi r31, r25, 1
    clrlslwi r0, r26, 24, 16
    subi r6, r3, 0x1
    lwz r3, 0x8(r4)
    addi r5, r31, 0x30
    clrlslwi r7, r27, 24, 17
    or r6, r6, r0
    addi r0, r3, 0x1
    or r6, r7, r6
    slwi r5, r5, 24
    or r7, r6, r5
    stw r0, 0x8(r4)
    srwi r0, r7, 24
    stb r0, 0x0(r3)
    extrwi r6, r7, 8, 8
    extrwi r5, r7, 8, 16
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x1
    cmplw r3, r0
    ble L_80186D38
    bl fn_8018199C
L_80186D38:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x61
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80186D6C
    bl fn_8018199C
L_80186D6C:
    lwz r4, lbl_80386AF0@hiword(r0)
    clrlwi r3, r28, 16
    subi r7, r3, 0x1
    clrlslwi r6, r29, 24, 16
    lwz r3, 0x8(r4)
    addi r0, r31, 0x31
    clrlslwi r8, r30, 24, 17
    or r6, r7, r6
    slwi r5, r0, 24
    addi r0, r3, 0x1
    or r6, r8, r6
    stw r0, 0x8(r4)
    or r7, r6, r5
    srwi r0, r7, 24
    stb r0, 0x0(r3)
    extrwi r6, r7, 8, 8
    extrwi r5, r7, 8, 16
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r7, 0x0(r3)
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80186E00(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r6, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r6)
    lwz r0, 0xc(r6)
    addi r3, r3, 0x1
    cmplw r3, r0
    ble L_80186E40
    bl fn_8018199C
L_80186E40:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x61
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80186E74
    bl fn_8018199C
L_80186E74:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r7, 0xfe
    li r6, 0xff
    li r5, 0x0
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x1
    cmplw r3, r0
    ble L_80186EEC
    bl fn_8018199C
L_80186EEC:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x61
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80186F20
    bl fn_8018199C
L_80186F20:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r6, 0xf
    li r5, 0x0
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x1
    cmplw r3, r0
    ble L_80186F94
    bl fn_8018199C
L_80186F94:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x61
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80186FC8
    bl fn_8018199C
L_80186FC8:
    lwz r4, lbl_80386AF0@hiword(r0)
    addis r0, r29, 0x8000
    srwi r0, r0, 5
    lwz r3, 0x8(r4)
    oris r8, r0, 0x6400
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x1
    cmplw r3, r0
    ble L_8018704C
    bl fn_8018199C
L_8018704C:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x61
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187080
    bl fn_8018199C
L_80187080:
    lwz r4, lbl_80386AF0@hiword(r0)
    subis r0, r30, 0x8
    srwi r5, r0, 9
    slwi r0, r31, 10
    lwz r3, 0x8(r4)
    or r0, r5, r0
    oris r7, r0, 0x6500
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    srwi r0, r7, 24
    extrwi r6, r7, 8, 8
    extrwi r5, r7, 8, 16
    stb r0, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x1
    cmplw r3, r0
    ble L_8018710C
    bl fn_8018199C
L_8018710C:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x61
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187140
    bl fn_8018199C
L_80187140:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r7, 0xfe
    li r6, 0xff
    li r5, 0x0
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x1
    cmplw r3, r0
    ble L_801871B8
    bl fn_8018199C
L_801871B8:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x61
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_801871EC
    bl fn_8018199C
L_801871EC:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r6, 0xf
    li r5, 0x0
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80187260(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r4
    stw r30, 0x38(r1)
    mr r30, r3
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r5)
    lwz r0, 0xc(r5)
    addi r3, r3, 0x1
    cmplw r3, r0
    ble L_80187298
    bl fn_8018199C
L_80187298:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x10
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x2
    cmplw r3, r0
    ble L_801872CC
    bl fn_8018199C
L_801872CC:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r6, 0x0
    li r5, 0xb
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x2
    cmplw r3, r0
    ble L_80187318
    bl fn_8018199C
L_80187318:
    lwz r4, lbl_80386AF0@hiword(r0)
    clrlslwi r6, r31, 18, 2
    lfs f0, 0x0(r30)
    srawi r5, r6, 8
    lwz r3, 0x8(r4)
    stfs f0, 0x34(r1)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_8018736C
    bl fn_8018199C
L_8018736C:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x34(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x4(r30)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x30(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_801873F0
    bl fn_8018199C
L_801873F0:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x30(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x8(r30)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x2c(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187474
    bl fn_8018199C
L_80187474:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x2c(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0xc(r30)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x28(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_801874F8
    bl fn_8018199C
L_801874F8:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x28(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x10(r30)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x24(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_8018757C
    bl fn_8018199C
L_8018757C:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x24(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x14(r30)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x20(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187600
    bl fn_8018199C
L_80187600:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x20(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x18(r30)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x1c(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187684
    bl fn_8018199C
L_80187684:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x1c(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x1c(r30)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x18(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187708
    bl fn_8018199C
L_80187708:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x18(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x20(r30)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x14(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_8018778C
    bl fn_8018199C
L_8018778C:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x14(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x24(r30)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x10(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187810
    bl fn_8018199C
L_80187810:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x10(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x28(r30)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0xc(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187894
    bl fn_8018199C
L_80187894:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0xc(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x2c(r30)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x8(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187918
    bl fn_8018199C
L_80187918:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x8(r1)
    lwz r3, 0x8(r4)
    srwi r7, r8, 24
    extrwi r6, r8, 8, 8
    addi r0, r3, 0x1
    extrwi r5, r8, 8, 16
    stw r0, 0x8(r4)
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80187990(void) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    cmplwi r4, 0x40
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    stw r29, 0x44(r1)
    mr r29, r5
    stw r28, 0x40(r1)
    mr r28, r3
    blt L_801879D4
    subi r0, r4, 0x40
    li r30, 0xc
    slwi r3, r0, 2
    addi r0, r3, 0x500
    clrlwi r31, r0, 16
    b L_801879EC
L_801879D4:
    cmpwi r29, 0x1
    clrlslwi r31, r4, 18, 2
    li r0, 0xc
    bne L_801879E8
    li r0, 0x8
L_801879E8:
    clrlwi r30, r0, 24
L_801879EC:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x1
    cmplw r3, r0
    ble L_80187A08
    bl fn_8018199C
L_80187A08:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x10
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x2
    cmplw r3, r0
    ble L_80187A3C
    bl fn_8018199C
L_80187A3C:
    lwz r4, lbl_80386AF0@hiword(r0)
    clrlwi r3, r30, 24
    subi r6, r3, 0x1
    lwz r3, 0x8(r4)
    extrwi r5, r6, 8, 16
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x2
    cmplw r3, r0
    ble L_80187A8C
    bl fn_8018199C
L_80187A8C:
    lwz r4, lbl_80386AF0@hiword(r0)
    extrwi r5, r31, 8, 16
    lfs f0, 0x0(r28)
    lwz r3, 0x8(r4)
    stfs f0, 0x34(r1)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r31, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187ADC
    bl fn_8018199C
L_80187ADC:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x34(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x4(r28)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x30(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187B60
    bl fn_8018199C
L_80187B60:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x30(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x8(r28)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x2c(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187BE4
    bl fn_8018199C
L_80187BE4:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x2c(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0xc(r28)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x28(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187C68
    bl fn_8018199C
L_80187C68:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x28(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x10(r28)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x24(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187CEC
    bl fn_8018199C
L_80187CEC:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x24(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x14(r28)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x20(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187D70
    bl fn_8018199C
L_80187D70:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x20(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x18(r28)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x1c(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187DF4
    bl fn_8018199C
L_80187DF4:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x1c(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x1c(r28)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x18(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187E78
    bl fn_8018199C
L_80187E78:
    lwz r4, lbl_80386AF0@hiword(r0)
    cmpwi r29, 0x0
    lwz r8, 0x18(r1)
    lwz r3, 0x8(r4)
    srwi r7, r8, 24
    extrwi r6, r8, 8, 8
    addi r0, r3, 0x1
    extrwi r5, r8, 8, 16
    stw r0, 0x8(r4)
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    bne L_801880F0
    lwz r4, lbl_80386AF0@hiword(r0)
    lfs f0, 0x20(r28)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    stfs f0, 0x14(r1)
    cmplw r3, r0
    ble L_80187F04
    bl fn_8018199C
L_80187F04:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x14(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x24(r28)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x10(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80187F88
    bl fn_8018199C
L_80187F88:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x10(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x28(r28)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0xc(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_8018800C
    bl fn_8018199C
L_8018800C:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0xc(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x2c(r28)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x8(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80188090
    bl fn_8018199C
L_80188090:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x8(r1)
    lwz r3, 0x8(r4)
    srwi r7, r8, 24
    extrwi r6, r8, 8, 8
    addi r0, r3, 0x1
    extrwi r5, r8, 8, 16
    stw r0, 0x8(r4)
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
L_801880F0:
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    lwz r28, 0x40(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80188110(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    slwi r11, r4, 6
    slwi r12, r5, 12
    stw r0, 0x34(r1)
    or r5, r3, r11
    slwi r11, r6, 18
    slwi r9, r9, 6
    stmw r23, 0xc(r1)
    or r6, r12, r5
    lwz r24, 0x38(r1)
    slwi r5, r10, 12
    slwi r7, r7, 24
    or r6, r11, r6
    lwz r23, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r23)
    lwz r0, 0xc(r23)
    addi r3, r4, 0x1
    or r4, r8, r9
    cmplw r3, r0
    slwi r3, r24, 18
    or r0, r5, r4
    or r24, r7, r6
    or r23, r3, r0
    ble L_80188178
    bl fn_8018199C
L_80188178:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x8
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x1
    cmplw r3, r0
    ble L_801881AC
    bl fn_8018199C
L_801881AC:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x30
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_801881E0
    bl fn_8018199C
L_801881E0:
    lwz r4, lbl_80386AF0@hiword(r0)
    srwi r31, r24, 24
    extrwi r30, r24, 8, 8
    extrwi r29, r24, 8, 16
    lwz r3, 0x8(r4)
    clrlwi r28, r24, 24
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r31, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r30, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r29, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r24, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x1
    cmplw r3, r0
    ble L_8018825C
    bl fn_8018199C
L_8018825C:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x8
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x1
    cmplw r3, r0
    ble L_80188290
    bl fn_8018199C
L_80188290:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x40
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_801882C4
    bl fn_8018199C
L_801882C4:
    lwz r4, lbl_80386AF0@hiword(r0)
    srwi r27, r23, 24
    extrwi r26, r23, 8, 8
    extrwi r25, r23, 8, 16
    lwz r3, 0x8(r4)
    clrlwi r24, r23, 24
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r27, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r26, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r25, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r23, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x1
    cmplw r3, r0
    ble L_80188340
    bl fn_8018199C
L_80188340:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x10
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x2
    cmplw r3, r0
    ble L_80188374
    bl fn_8018199C
L_80188374:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r6, 0x0
    li r5, 0x1
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x2
    cmplw r3, r0
    ble L_801883C0
    bl fn_8018199C
L_801883C0:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r6, 0x10
    li r5, 0x18
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_8018840C
    bl fn_8018199C
L_8018840C:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r31, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r30, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r29, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r28, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80188478
    bl fn_8018199C
L_80188478:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r27, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r26, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r25, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r24, 0x0(r3)
    lmw r23, 0xc(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_801884DC(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r30, r4
    subfic r0, r30, 0x1
    stw r29, 0x24(r1)
    cntlzw r4, r0
    srwi r4, r4, 5
    mr r29, r3
    lwz r5, lbl_80386AF0@hiword(r0)
    addi r31, r4, 0x2
    lwz r3, 0x8(r5)
    lwz r0, 0xc(r5)
    addi r3, r3, 0x1
    cmplw r3, r0
    ble L_80188528
    bl fn_8018199C
L_80188528:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x10
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x2
    cmplw r3, r0
    ble L_8018855C
    bl fn_8018199C
L_8018855C:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r6, 0x0
    li r5, 0x6
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x2
    cmplw r3, r0
    ble L_801885A8
    bl fn_8018199C
L_801885A8:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r6, 0x10
    lfs f0, 0x0(r29)
    li r5, 0x20
    lwz r3, 0x8(r4)
    stfs f0, 0x1c(r1)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_801885FC
    bl fn_8018199C
L_801885FC:
    lwz r4, lbl_80386AF0@hiword(r0)
    slwi r31, r31, 2
    lwz r8, 0x1c(r1)
    lwz r3, 0x8(r4)
    lfsx f0, r29, r31
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x18(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80188684
    bl fn_8018199C
L_80188684:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x18(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x14(r29)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x14(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80188708
    bl fn_8018199C
L_80188708:
    lwz r5, lbl_80386AF0@hiword(r0)
    add r3, r29, r31
    lwz r7, 0x14(r1)
    lwz r4, 0x8(r5)
    lfs f0, 0x10(r3)
    srwi r3, r7, 24
    addi r0, r4, 0x1
    extrwi r6, r7, 8, 8
    stw r0, 0x8(r5)
    extrwi r5, r7, 8, 16
    stb r3, 0x0(r4)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x10(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80188790
    bl fn_8018199C
L_80188790:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x10(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x28(r29)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0xc(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80188814
    bl fn_8018199C
L_80188814:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0xc(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0x2c(r29)
    srwi r7, r8, 24
    addi r0, r3, 0x1
    extrwi r6, r8, 8, 8
    stw r0, 0x8(r4)
    extrwi r5, r8, 8, 16
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x8(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80188898
    bl fn_8018199C
L_80188898:
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r8, 0x8(r1)
    lwz r3, 0x8(r4)
    srwi r7, r8, 24
    extrwi r6, r8, 8, 8
    addi r0, r3, 0x1
    extrwi r5, r8, 8, 16
    stw r0, 0x8(r4)
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    addi r3, r3, 0x4
    cmplw r3, r0
    ble L_80188914
    bl fn_8018199C
L_80188914:
    lwz r4, lbl_80386AF0@hiword(r0)
    srwi r7, r30, 24
    extrwi r6, r30, 8, 8
    extrwi r5, r30, 8, 16
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r30, 0x0(r3)
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8018898C(void) {
    nofralloc
    stwu r1, -0x40(r1)
    clrlslwi r6, r4, 18, 2
    li r8, 0x10
    li r7, 0xb
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r0, r4, 0x1
    stw r0, 0x8(r5)
    stb r8, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r0, r4, 0x2
    stw r0, 0x8(r5)
    sth r7, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r0, r4, 0x2
    stw r0, 0x8(r5)
    sth r6, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x0(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x34(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x34(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x10(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x30(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x30(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x20(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x2c(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x2c(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x30(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x28(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x28(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x4(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x24(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x24(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x14(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x20(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x20(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x24(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x1c(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x1c(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x34(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x18(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x18(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x8(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x14(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x14(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x18(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x10(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x10(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x28(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0xc(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0xc(r1)
    stw r0, 0x0(r4)
    lwz r4, lbl_80386AF0@hiword(r0)
    lfs f0, 0x38(r3)
    lwz r3, 0x8(r4)
    stfs f0, 0x8(r1)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    lwz r0, 0x8(r1)
    stw r0, 0x0(r3)
    addi r1, r1, 0x40
    blr
}

asm void fn_80188B60(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mulli r4, r4, 0x3
    li r9, 0x10
    lwz r8, lbl_80386AF0@hiword(r0)
    li r7, 0x8
    addi r6, r4, 0x400
    lwz r5, 0x8(r8)
    addi r0, r5, 0x1
    stw r0, 0x8(r8)
    stb r9, 0x0(r5)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r0, r4, 0x2
    stw r0, 0x8(r5)
    sth r7, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r0, r4, 0x2
    stw r0, 0x8(r5)
    sth r6, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x0(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x28(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x28(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x10(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x24(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x24(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x20(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x20(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x20(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x4(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x1c(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x1c(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x14(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x18(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x18(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x24(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x14(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x14(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x8(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x10(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x10(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x18(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0xc(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0xc(r1)
    stw r0, 0x0(r4)
    lfs f0, 0x28(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0x8(r1)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    lwz r0, 0x8(r1)
    stw r0, 0x0(r3)
    addi r1, r1, 0x30
    blr
}

asm void fn_80188CD8(void) {
    nofralloc
    lwz r8, lbl_80386AF0@hiword(r0)
    la r6, lbl_80385A38
    lbzx r0, r6, r3
    li r9, 0x61
    lwz r7, 0x8(r8)
    la r6, lbl_80385A40
    slwi r10, r0, 24
    addi r0, r7, 0x1
    stw r0, 0x8(r8)
    or r8, r10, r4
    stb r9, 0x0(r7)
    lwz r7, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r7)
    addi r0, r4, 0x4
    stw r0, 0x8(r7)
    stw r8, 0x0(r4)
    lwz r4, lbl_80386AF0@hiword(r0)
    lbzx r0, r6, r3
    lwz r3, 0x8(r4)
    slwi r6, r0, 24
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    or r5, r6, r5
    stb r9, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r5, 0x0(r3)
    blr
}

asm void fn_80188D50(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    li r0, 0x0
    lbz r11, 0x2b(r1)
    stw r11, 0x8(r1)
    stw r0, 0xc(r1)
    stw r0, 0x10(r1)
    stw r0, 0x14(r1)
    bl fn_80188D88
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80188D88(void) {
    nofralloc
    stwu r1, -0x20(r1)
    subi r0, r7, 0x1
    slwi r7, r5, 10
    cmpwi r10, 0x13
    stmw r26, 0x8(r1)
    slwi r5, r0, 10
    oris r7, r7, 0x4900
    subi r0, r6, 0x1
    oris r5, r5, 0x4a00
    lbz r12, 0x2b(r1)
    lbz r26, 0x2f(r1)
    or r4, r7, r4
    lbz r27, 0x33(r1)
    or r5, r5, r0
    lbz r9, 0x37(r1)
    clrlwi r6, r10, 28
    bne L_80188DD0
    li r6, 0xb
L_80188DD0:
    cmpwi r10, 0x26
    beq L_80188DF0
    bge L_80188DFC
    cmpwi r10, 0x4
    bge L_80188DFC
    cmpwi r10, 0x0
    bge L_80188DF0
    b L_80188DFC
L_80188DF0:
    lis r7, 0x2
    addi r11, r7, -0x8000
    b L_80188E00
L_80188DFC:
    lis r11, 0x1
L_80188E00:
    cmplwi r26, 0x0
    li r0, 0x0
    bne L_80188E1C
    cmplwi r27, 0x0
    bne L_80188E1C
    cmplwi r9, 0x0
    beq L_80188E20
L_80188E1C:
    li r0, 0x1
L_80188E20:
    clrlwi. r0, r0, 24
    beq L_80188E98
    lwz r28, lbl_80386AF0@hiword(r0)
    clrlslwi r7, r9, 24, 4
    oris r29, r7, 0x4000
    li r31, 0x61
    lwz r30, 0x8(r28)
    ori r29, r29, 0xf
    clrlslwi r9, r26, 24, 3
    clrlslwi r7, r27, 24, 4
    addi r27, r30, 0x1
    stw r27, 0x8(r28)
    or r7, r9, r7
    oris r28, r7, 0x4100
    stb r31, 0x0(r30)
    lwz r27, lbl_80386AF0@hiword(r0)
    lwz r9, 0x8(r27)
    addi r7, r9, 0x4
    stw r7, 0x8(r27)
    stw r29, 0x0(r9)
    lwz r27, lbl_80386AF0@hiword(r0)
    lwz r9, 0x8(r27)
    addi r7, r9, 0x1
    stw r7, 0x8(r27)
    stb r31, 0x0(r9)
    lwz r27, lbl_80386AF0@hiword(r0)
    lwz r9, 0x8(r27)
    addi r7, r9, 0x4
    stw r7, 0x8(r27)
    stw r28, 0x0(r9)
L_80188E98:
    rlwinm r27, r10, 0, 27, 27
    li r9, 0x0
    cmpwi r27, 0x10
    bne L_80188EC4
    lwz r7, lbl_80386AF8@hiword(r0)
    cmplwi r7, 0x3
    beq L_80188EC4
    lis r7, 0x4300
    li r9, 0x1
    addi r31, r7, 0x3
    b L_80188ECC
L_80188EC4:
    lwz r7, lbl_80386AF8@hiword(r0)
    oris r31, r7, 0x4300
L_80188ECC:
    cmplwi r0, 0x0
    bne L_80188EDC
    cmpwi r27, 0x10
    bne L_80188F38
L_80188EDC:
    lwz r28, lbl_80386AF0@hiword(r0)
    lis r7, 0xfe00
    li r30, 0x61
    lwz r27, 0x8(r28)
    addi r29, r7, 0x47
    addi r7, r27, 0x1
    stw r7, 0x8(r28)
    stb r30, 0x0(r27)
    lwz r28, lbl_80386AF0@hiword(r0)
    lwz r27, 0x8(r28)
    addi r7, r27, 0x4
    stw r7, 0x8(r28)
    stw r29, 0x0(r27)
    lwz r28, lbl_80386AF0@hiword(r0)
    lwz r27, 0x8(r28)
    addi r7, r27, 0x1
    stw r7, 0x8(r28)
    stb r30, 0x0(r27)
    lwz r28, lbl_80386AF0@hiword(r0)
    lwz r27, 0x8(r28)
    addi r7, r27, 0x4
    stw r7, 0x8(r28)
    stw r31, 0x0(r27)
L_80188F38:
    cmplwi r10, 0x3c
    extrwi r7, r6, 1, 28
    clrlwi r28, r8, 16
    bgt L_80188F78
    lis r27, jumptable_80295E08@ha
    slwi r8, r10, 2
    addi r27, r27, jumptable_80295E08@l
    lwzx r8, r27, r8
    mtctr r8
    bctr
    li r29, 0x3
    b L_80188F7C
    li r29, 0x3
    b L_80188F7C
    li r29, 0x2
    b L_80188F7C
L_80188F78:
    li r29, 0x0
L_80188F7C:
    cmplwi r28, 0x0
    bne L_80188F88
    li r28, 0x1
L_80188F88:
    li r8, 0x1
    cmpwi r10, 0x6
    slw r8, r8, r29
    clrlwi r28, r28, 16
    subi r8, r8, 0x1
    li r27, 0x0
    add r8, r28, r8
    sraw r31, r8, r29
    beq L_80188FB4
    cmpwi r10, 0x16
    bne L_80188FB8
L_80188FB4:
    li r27, 0x1
L_80188FB8:
    lwz r8, lbl_80386AF0@hiword(r0)
    clrlslwi r28, r0, 24, 11
    neg r10, r27
    li r0, 0x61
    or r10, r10, r27
    lwz r29, 0x8(r8)
    extrwi r27, r3, 25, 2
    oris r28, r28, 0x5200
    srwi r3, r10, 31
    lis r10, 0xfe02
    addi r30, r3, 0x1
    slwi r7, r7, 3
    addi r3, r29, 0x1
    stw r3, 0x8(r8)
    clrlwi. r8, r9, 24
    mullw r31, r31, r30
    subi r9, r10, 0x3588
    stb r0, 0x0(r29)
    oris r3, r27, 0x4b00
    clrlslwi r27, r6, 29, 4
    lwz r29, lbl_80386AF0@hiword(r0)
    oris r10, r31, 0x4d00
    clrlslwi r31, r12, 24, 9
    lwz r30, 0x8(r29)
    or r6, r28, r31
    addi r12, r30, 0x4
    stw r12, 0x8(r29)
    stw r4, 0x0(r30)
    or r4, r27, r6
    or r4, r7, r4
    lwz r7, lbl_80386AF0@hiword(r0)
    or r11, r11, r4
    lwz r6, 0x8(r7)
    addi r4, r6, 0x1
    stw r4, 0x8(r7)
    stb r0, 0x0(r6)
    lwz r7, lbl_80386AF0@hiword(r0)
    lwz r6, 0x8(r7)
    addi r4, r6, 0x4
    stw r4, 0x8(r7)
    stw r5, 0x0(r6)
    lwz r6, lbl_80386AF0@hiword(r0)
    lwz r5, 0x8(r6)
    addi r4, r5, 0x1
    stw r4, 0x8(r6)
    stb r0, 0x0(r5)
    lwz r6, lbl_80386AF0@hiword(r0)
    lwz r5, 0x8(r6)
    addi r4, r5, 0x4
    stw r4, 0x8(r6)
    stw r10, 0x0(r5)
    lwz r6, lbl_80386AF0@hiword(r0)
    lwz r5, 0x8(r6)
    addi r4, r5, 0x1
    stw r4, 0x8(r6)
    stb r0, 0x0(r5)
    lwz r6, lbl_80386AF0@hiword(r0)
    lwz r5, 0x8(r6)
    addi r4, r5, 0x4
    stw r4, 0x8(r6)
    stw r3, 0x0(r5)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r3, r4, 0x1
    stw r3, 0x8(r5)
    stb r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r3, r4, 0x4
    stw r3, 0x8(r5)
    stw r9, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r3, r4, 0x1
    stw r3, 0x8(r5)
    stb r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r3, r4, 0x4
    stw r3, 0x8(r5)
    stw r11, 0x0(r4)
    beq L_80189160
    lwz r5, lbl_80386AF0@hiword(r0)
    lis r3, 0xfe00
    lwz r7, lbl_80386AF8@hiword(r0)
    addi r6, r3, 0x47
    lwz r4, 0x8(r5)
    oris r7, r7, 0x4300
    addi r3, r4, 0x1
    stw r3, 0x8(r5)
    stb r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r3, r4, 0x4
    stw r3, 0x8(r5)
    stw r6, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r3, r4, 0x1
    stw r3, 0x8(r5)
    stb r0, 0x0(r4)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r7, 0x0(r3)
L_80189160:
    lmw r26, 0x8(r1)
    addi r1, r1, 0x20
    blr
}

asm void fn_8018916C(void) {
    nofralloc
    lwz r7, lbl_80386AF0@hiword(r0)
    clrlslwi r0, r3, 24, 6
    lis r4, 0xfe00
    li r8, 0x61
    lwz r3, 0x8(r7)
    oris r5, r0, 0x4300
    addi r6, r4, 0x40
    addi r0, r3, 0x1
    stw r0, 0x8(r7)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r5, 0x0(r3)
    blr
}

asm void fn_801891D4(void) {
    nofralloc
    cmplwi r3, 0x0
    stwu r1, -0x20(r1)
    bne L_801891E8
    lfs f0, lbl_8038AF80@hiword(r0)
    fsubs f2, f2, f0
L_801891E8:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x10
    lfs f8, lbl_8038AF80@hiword(r0)
    fneg f0, f4
    lwz r3, 0x8(r4)
    li r6, 0x5
    fmuls f9, f3, f8
    lfs f3, lbl_8038AF84@hiword(r0)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    fmuls f7, f0, f8
    fmuls f6, f3, f6
    stb r5, 0x0(r3)
    fmuls f0, f3, f5
    li r5, 0x101a
    fadds f1, f1, f9
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f9, 0x1c(r1)
    fsubs f3, f6, f0
    lwz r3, 0x8(r4)
    fmadds f0, f4, f8, f2
    lfs f2, lbl_8038AF88@hiword(r0)
    addi r0, r3, 0x2
    stfs f7, 0x18(r1)
    fadds f1, f2, f1
    lwz r10, 0x1c(r1)
    stw r0, 0x8(r4)
    fadds f0, f2, f0
    lwz r9, 0x18(r1)
    sth r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f3, 0x14(r1)
    lwz r3, 0x8(r4)
    stfs f1, 0x10(r1)
    addi r0, r3, 0x2
    lwz r8, 0x14(r1)
    stw r0, 0x8(r4)
    lwz r7, 0x10(r1)
    sth r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    stfs f0, 0xc(r1)
    lwz r3, 0x8(r4)
    stfs f6, 0x8(r1)
    addi r0, r3, 0x4
    lwz r6, 0xc(r1)
    stw r0, 0x8(r4)
    lwz r5, 0x8(r1)
    stw r10, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r9, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r8, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r7, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r5, 0x0(r3)
    addi r1, r1, 0x20
    blr
}

asm void fn_80189314(void) {
    nofralloc
    lwz r8, lbl_80386AF0@hiword(r0)
    addi r3, r3, 0x156
    slwi r7, r3, 12
    subi r0, r5, 0x1
    lwz r5, 0x8(r8)
    add r0, r3, r0
    slwi r3, r0, 12
    li r9, 0x61
    addi r0, r5, 0x1
    addi r10, r4, 0x156
    stw r0, 0x8(r8)
    oris r4, r7, 0x2000
    subi r0, r6, 0x1
    oris r3, r3, 0x2100
    stb r9, 0x0(r5)
    add r0, r10, r0
    or r6, r4, r10
    lwz r4, lbl_80386AF0@hiword(r0)
    or r5, r3, r0
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r9, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r5, 0x0(r3)
    blr
}

asm void fn_8018939C(void) {
    nofralloc
    stwu r1, -0x30(r1)
    clrlwi. r0, r3, 24
    stmw r22, 0x8(r1)
    beq L_801894C0
    lbz r3, 0x0(r4)
    lbz r0, 0x1(r4)
    lbz r7, 0x6(r4)
    oris r24, r3, 0x100
    lbz r3, 0x7(r4)
    slwi r23, r0, 4
    lbz r0, 0xc(r4)
    oris r26, r7, 0x200
    lbz r7, 0xd(r4)
    slwi r12, r3, 4
    lbz r3, 0x12(r4)
    oris r10, r0, 0x300
    lbz r0, 0x13(r4)
    slwi r7, r7, 4
    lbz r9, 0x2(r4)
    oris r8, r3, 0x400
    lbz r27, 0x8(r4)
    slwi r3, r0, 4
    lbz r11, 0xe(r4)
    slwi r0, r9, 8
    lbz r9, 0x14(r4)
    or r23, r24, r23
    lbz r22, 0x3(r4)
    slwi r27, r27, 8
    lbz r25, 0x9(r4)
    or r26, r26, r12
    lbz r29, 0xf(r4)
    slwi r31, r11, 8
    lbz r11, 0x15(r4)
    or r30, r10, r7
    lbz r7, 0x4(r4)
    slwi r10, r9, 8
    or r9, r8, r3
    lbz r24, 0xa(r4)
    lbz r28, 0x10(r4)
    slwi r3, r22, 12
    lbz r12, 0x16(r4)
    or r23, r0, r23
    lbz r8, 0x5(r4)
    slwi r25, r25, 12
    or r26, r27, r26
    lbz r0, 0xb(r4)
    lbz r27, 0x11(r4)
    slwi r29, r29, 12
    or r30, r31, r30
    lbz r31, 0x17(r4)
    slwi r11, r11, 12
    or r4, r10, r9
    slwi r22, r7, 16
    or r23, r3, r23
    slwi r24, r24, 16
    or r26, r25, r26
    slwi r10, r28, 16
    or r9, r29, r30
    slwi r7, r12, 16
    or r3, r11, r4
    slwi r29, r8, 20
    or r28, r22, r23
    slwi r25, r0, 20
    or r12, r24, r26
    slwi r11, r27, 20
    or r8, r10, r9
    slwi r4, r31, 20
    or r0, r7, r3
    or r9, r29, r28
    or r10, r25, r12
    or r11, r11, r8
    or r0, r4, r0
    b L_801894E0
L_801894C0:
    lis r8, 0x166
    lis r7, 0x266
    lis r4, 0x366
    lis r3, 0x466
    addi r9, r8, 0x6666
    addi r10, r7, 0x6666
    addi r11, r4, 0x6666
    addi r0, r3, 0x6666
L_801894E0:
    lwz r7, lbl_80386AF0@hiword(r0)
    clrlwi. r3, r5, 24
    li r8, 0x61
    lwz r4, 0x8(r7)
    addi r3, r4, 0x1
    stw r3, 0x8(r7)
    stb r8, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r3, r4, 0x4
    stw r3, 0x8(r5)
    stw r9, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r3, r4, 0x1
    stw r3, 0x8(r5)
    stb r8, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r3, r4, 0x4
    stw r3, 0x8(r5)
    stw r10, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r3, r4, 0x1
    stw r3, 0x8(r5)
    stb r8, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r3, r4, 0x4
    stw r3, 0x8(r5)
    stw r11, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r3, r4, 0x1
    stw r3, 0x8(r5)
    stb r8, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r3, r4, 0x4
    stw r3, 0x8(r5)
    stw r0, 0x0(r4)
    beq L_801895DC
    lbz r3, 0x0(r6)
    lbz r0, 0x1(r6)
    lbz r7, 0x2(r6)
    oris r5, r3, 0x5300
    lbz r3, 0x4(r6)
    slwi r4, r0, 6
    lbz r0, 0x5(r6)
    slwi r7, r7, 12
    lbz r8, 0x3(r6)
    or r5, r5, r4
    lbz r4, 0x6(r6)
    oris r3, r3, 0x5400
    slwi r0, r0, 6
    slwi r6, r8, 18
    or r5, r7, r5
    slwi r4, r4, 12
    or r0, r3, r0
    or r6, r6, r5
    or r7, r4, r0
    b L_801895EC
L_801895DC:
    lis r4, 0x5359
    lis r3, 0x5400
    addi r6, r4, 0x5000
    addi r7, r3, 0x15
L_801895EC:
    lwz r4, lbl_80386AF0@hiword(r0)
    li r5, 0x61
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r6, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80386AF0@hiword(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r7, 0x0(r3)
    lmw r22, 0x8(r1)
    addi r1, r1, 0x30
    blr
}

asm void fn_8018964C(void) {
    nofralloc
    cmpwi r5, 0x1
    stwu r1, -0x40(r1)
    clrlslwi r9, r4, 18, 2
    li r0, 0xc
    bne L_80189664
    li r0, 0x8
L_80189664:
    lwz r7, lbl_80386AF0@hiword(r0)
    clrlwi r4, r0, 24
    subi r6, r4, 0x1
    li r8, 0x10
    lwz r4, 0x8(r7)
    cmpwi r5, 0x0
    addi r0, r4, 0x1
    stw r0, 0x8(r7)
    stb r8, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r0, r4, 0x2
    stw r0, 0x8(r5)
    sth r6, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lwz r4, 0x8(r5)
    addi r0, r4, 0x2
    stw r0, 0x8(r5)
    sth r9, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x0(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x34(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x34(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x10(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x30(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x30(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x20(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x2c(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x2c(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x30(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x28(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x28(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x4(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x24(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x24(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x14(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x20(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x20(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x24(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x1c(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x1c(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x34(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x18(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x18(r1)
    stw r0, 0x0(r4)
    bne L_80189834
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x8(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x14(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x14(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x18(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0x10(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0x10(r1)
    stw r0, 0x0(r4)
    lwz r5, lbl_80386AF0@hiword(r0)
    lfs f0, 0x28(r3)
    lwz r4, 0x8(r5)
    stfs f0, 0xc(r1)
    addi r0, r4, 0x4
    stw r0, 0x8(r5)
    lwz r0, 0xc(r1)
    stw r0, 0x0(r4)
    lwz r4, lbl_80386AF0@hiword(r0)
    lfs f0, 0x38(r3)
    lwz r3, 0x8(r4)
    stfs f0, 0x8(r1)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    lwz r0, 0x8(r1)
    stw r0, 0x0(r3)
L_80189834:
    addi r1, r1, 0x40
    blr
}

