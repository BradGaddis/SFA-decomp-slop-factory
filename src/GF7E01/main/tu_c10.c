/* GF7E01 tu_c10: retail .text 0x801DC930-0x801DF278 (0x2948 bytes, 33 funcs).
 *
 * ADXT / SofdecStream statistics interface.
 *
 * The unit is one interface object plus its stat accessors.  The object is
 *
 *   0x000  s32  kind    the accepted command kinds are -1, 0 and 1
 *   0x004  void *state  the driver state block the accessors read
 *   0x008  u32  chk
 *   0x00c  s32  type    the accepted classes are 0x6b, 0x6e.., 0xbd, 0xc0, 0xe0
 *
 * and the driver state block carries the stream name at 0x60, the byte-swapped
 * timing/level words at 0x80..0xc0, and 26 0x40-byte stat entries at 0x180
 * whose key byte is at +0x18.  lbl_8021A7C0 is the 0x112-byte list of stat
 * names ("tst, help_time_sec, help_time_msec, ... adxt_stat") that
 * fn_801DC930 installs, and the 0x6b/0x6e boundary is the ADXT command range.
 *
 * Reconstruction status: all 33 functions are verbatim `asm void`
 * transcriptions of the retail instructions and reproduce the retail .text
 * bytes and all 24 relocation records exactly (see results.json).  The single
 * guard idiom every accessor opens with -
 *
 *     ok = (kind >= 2 || kind < -1) && (type == 0x6b || type >= 0x6e);
 *
 * - is emitted by retail as a value-context `&&` whose second operand is
 * normalised twice, a shape no installed compiler produces from any spelling
 * tried (20 mwcceppc versions x 10 flag sets, plus the `? 1 : 0`, `!!`, inline
 * predicate and bool variants), so the accessors stay in assembly rather than
 * being replaced with C that does not reproduce the bytes.
 */

#include "types.h"

/* libc and game routines the unit calls, plus the data ranges it references.
   Sizes are the retail symbol sizes: a symbol larger than 8 bytes gets far
   (lis/addi) addressing, never an SDA21 operand. */
void *memset(void *, int, u32);
void *memcpy(void *, const void *, u32);
u32 strlen(const char *);

extern void fn_801FA8E4(void);
extern void fn_801FA628(void);
extern void fn_801F6ED0(void);

extern u8 lbl_8037EEF0[0x18];        /* .bss    0x8037EEF0 */
extern u8 lbl_8021A7C0[0x114];       /* .rodata 0x8021A7C0 */
extern u8 lbl_8021A994[0x5];         /* .rodata 0x8021A994 "Ver." */
extern u8 lbl_8021A99C[0x19];        /* .rodata 0x8021A99C "SofdecStream            " */
extern u8 jumptable_80298158[0x24];  /* .data   0x80298158 */


/* fn_801DC930: Reset/constructor.  Clears 0x1c0 bytes of `this`, installs the field
 * defaults, copies the 0x112-byte stat-name template lbl_8021A7C0 into a
 * stack buffer, and then, when the global debug buffer lbl_8037EEF0 has
 * storage, clears it, formats the template into it (fn_801FA8E4) and records
 * the write cursor (0x0c) and total length (0x08).
 */
asm void fn_801DC930(void) {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    lis r4, lbl_8037EEF0@ha
    li r5, 0x1c0
    stw r0, 0x134(r1)
    stw r31, 0x12c(r1)
    addi r31, r4, lbl_8037EEF0@l
    li r4, 0x0
    stw r30, 0x128(r1)
    mr r30, r3
    bl memset
    li r7, 0x1
    li r6, 0x0
    stw r7, 0x0(r30)
    li r0, 0xa
    addi r3, r30, 0x18
    li r4, 0x0
    stw r6, 0x4(r30)
    li r5, 0xf0
    stw r6, 0x8(r30)
    stw r7, 0xc(r30)
    stw r0, 0x10(r30)
    bl memset
    li r12, 0x0
    lis r5, 0xf
    stw r12, 0x14(r30)
    lis r4, 0x3
    lis r3, lbl_8021A7C0@ha
    li r11, 0x1
    lwz r6, 0x19c(r30)
    addi r3, r3, lbl_8021A7C0@l
    li r10, 0x412b
    addi r9, r5, 0x4240
    addi r0, r6, 0x1
    addi r8, r4, 0xd40
    stw r0, 0x19c(r30)
    li r7, -0x412b
    li r6, -0x1
    li r0, 0x22
    stw r12, 0x10c(r30)
    addi r5, r1, 0x4
    subi r4, r3, 0x4
    stw r12, 0x108(r30)
    stw r11, 0x114(r30)
    stw r12, 0x110(r30)
    stw r12, 0x11c(r30)
    stw r12, 0x118(r30)
    stw r11, 0x124(r30)
    stw r12, 0x120(r30)
    stw r12, 0x12c(r30)
    stw r12, 0x128(r30)
    stw r11, 0x134(r30)
    stw r12, 0x130(r30)
    stw r10, 0x13c(r30)
    stw r12, 0x138(r30)
    stw r9, 0x144(r30)
    stw r12, 0x140(r30)
    stw r8, 0x14c(r30)
    stw r12, 0x148(r30)
    stw r9, 0x154(r30)
    stw r12, 0x150(r30)
    stw r7, 0x15c(r30)
    stw r6, 0x158(r30)
    stw r9, 0x164(r30)
    stw r12, 0x160(r30)
    stw r7, 0x16c(r30)
    stw r6, 0x168(r30)
    stw r9, 0x174(r30)
    stw r12, 0x170(r30)
    stw r6, 0x17c(r30)
    stw r6, 0x178(r30)
    stw r12, 0x184(r30)
    stw r12, 0x180(r30)
    stw r12, 0x18c(r30)
    stw r12, 0x188(r30)
    stw r12, 0x190(r30)
    stw r12, 0x194(r30)
    stw r12, 0x198(r30)
    stw r12, 0x19c(r30)
    stw r12, 0x1a0(r30)
    stw r12, 0x1a4(r30)
    stw r12, 0x1a8(r30)
    stw r12, 0x1ac(r30)
    stw r12, 0x1b0(r30)
    stw r12, 0x1b4(r30)
    stw r12, 0x1b8(r30)
    mtctr r0
L_801DCA8C:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz L_801DCA8C
    lhz r0, 0x4(r4)
    sth r0, 0x4(r5)
    lwz r3, 0x4(r31)
    cmplwi r3, 0x0
    beq L_801DCAE8
    lwz r5, 0x0(r31)
    li r4, 0x0
    bl memset
    lwz r3, 0x4(r31)
    addi r4, r1, 0x8
    stw r3, 0xc(r31)
    bl fn_801FA8E4
    addi r3, r1, 0x8
    bl strlen
    lwz r0, 0xc(r31)
    add r0, r0, r3
    stw r0, 0xc(r31)
    stw r0, 0x8(r31)
L_801DCAE8:
    lwz r0, 0x134(r1)
    lwz r31, 0x12c(r1)
    lwz r30, 0x128(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}

/* fn_801DCB00: Stat accessor: copies entry->0x27 to *out (default -1).
 */
asm void fn_801DCB00(void) {
    nofralloc
    li r0, -0x1
    stw r0, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r9, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DCB2C
    cmpwi r0, -0x1
    bge L_801DCB24
    b L_801DCB2C
L_801DCB24:
    li r0, 0x0
    b L_801DCB30
L_801DCB2C:
    li r0, 0x1
L_801DCB30:
    cmpwi r0, 0x0
    bne L_801DCB40
    li r0, 0x0
    b L_801DCB70
L_801DCB40:
    lwz r6, 0xc(r3)
    li r0, 0x0
    cmpwi r6, 0x6b
    beq L_801DCB58
    cmpwi r6, 0x6e
    blt L_801DCB5C
L_801DCB58:
    li r0, 0x1
L_801DCB5C:
    cmpwi r0, 0x0
    bne L_801DCB6C
    li r0, 0x0
    b L_801DCB70
L_801DCB6C:
    li r0, 0x1
L_801DCB70:
    cmpwi r0, 0x0
    bne L_801DCB80
    li r6, 0x0
    b L_801DCBD0
L_801DCB80:
    li r6, 0x0
    li r0, 0xd
    mr r8, r6
    clrlwi r10, r4, 24
    mtctr r0
L_801DCB94:
    addi r7, r9, 0x180
    lbz r0, 0x198(r9)
    cmplw r0, r10
    bne L_801DCBAC
    mr r6, r7
    b L_801DCBD0
L_801DCBAC:
    addi r7, r9, 0x1c0
    lbz r0, 0x1d8(r9)
    cmplw r0, r10
    bne L_801DCBC4
    mr r6, r7
    b L_801DCBD0
L_801DCBC4:
    addi r9, r9, 0x80
    addi r8, r8, 0x1
    bdnz L_801DCB94
L_801DCBD0:
    cmplwi r6, 0x0
    bne L_801DCBE0
    li r3, 0x0
    blr
L_801DCBE0:
    clrlwi r0, r4, 24
    cmplwi r0, 0xc0
    blt L_801DCBFC
    cmplwi r0, 0xdf
    bgt L_801DCBFC
    li r0, 0xc0
    b L_801DCC30
L_801DCBFC:
    cmplwi r0, 0xe0
    blt L_801DCC14
    cmplwi r0, 0xef
    bgt L_801DCC14
    li r0, 0xe0
    b L_801DCC30
L_801DCC14:
    cmplwi r0, 0xbd
    beq L_801DCC24
    cmplwi r0, 0xbf
    bne L_801DCC2C
L_801DCC24:
    li r0, 0xbd
    b L_801DCC30
L_801DCC2C:
    li r0, 0x0
L_801DCC30:
    cmplwi r0, 0xe0
    beq L_801DCC40
    li r0, 0x0
    b L_801DCC68
L_801DCC40:
    lbz r0, 0x20(r6)
    cmplwi r0, 0x1
    ble L_801DCC54
    li r0, 0x0
    b L_801DCC68
L_801DCC54:
    cmplwi r0, 0x0
    bne L_801DCC64
    li r0, 0x0
    b L_801DCC68
L_801DCC64:
    li r0, 0x1
L_801DCC68:
    cmpwi r0, 0x0
    bne L_801DCC78
    li r3, 0x0
    blr
L_801DCC78:
    lwz r0, 0xc(r3)
    cmpwi r0, 0xd2
    bge L_801DCC8C
    li r3, 0x0
    blr
L_801DCC8C:
    lbz r0, 0x27(r6)
    li r3, 0x1
    stw r0, 0x0(r5)
    blr
}

/* fn_801DCC9C: Stat accessor: entry->0x26; a value above 0x3f is reported as -1.
 */
asm void fn_801DCC9C(void) {
    nofralloc
    li r0, -0x1
    stw r0, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r8, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DCCC8
    cmpwi r0, -0x1
    bge L_801DCCC0
    b L_801DCCC8
L_801DCCC0:
    li r0, 0x0
    b L_801DCCCC
L_801DCCC8:
    li r0, 0x1
L_801DCCCC:
    cmpwi r0, 0x0
    bne L_801DCCDC
    li r0, 0x0
    b L_801DCD0C
L_801DCCDC:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DCCF4
    cmpwi r3, 0x6e
    blt L_801DCCF8
L_801DCCF4:
    li r0, 0x1
L_801DCCF8:
    cmpwi r0, 0x0
    bne L_801DCD08
    li r0, 0x0
    b L_801DCD0C
L_801DCD08:
    li r0, 0x1
L_801DCD0C:
    cmpwi r0, 0x0
    bne L_801DCD1C
    li r3, 0x0
    b L_801DCD6C
L_801DCD1C:
    li r3, 0x0
    li r0, 0xd
    mr r7, r3
    clrlwi r9, r4, 24
    mtctr r0
L_801DCD30:
    addi r6, r8, 0x180
    lbz r0, 0x198(r8)
    cmplw r0, r9
    bne L_801DCD48
    mr r3, r6
    b L_801DCD6C
L_801DCD48:
    addi r6, r8, 0x1c0
    lbz r0, 0x1d8(r8)
    cmplw r0, r9
    bne L_801DCD60
    mr r3, r6
    b L_801DCD6C
L_801DCD60:
    addi r8, r8, 0x80
    addi r7, r7, 0x1
    bdnz L_801DCD30
L_801DCD6C:
    cmplwi r3, 0x0
    bne L_801DCD7C
    li r3, 0x0
    blr
L_801DCD7C:
    clrlwi r0, r4, 24
    cmplwi r0, 0xc0
    blt L_801DCD98
    cmplwi r0, 0xdf
    bgt L_801DCD98
    li r0, 0xc0
    b L_801DCDCC
L_801DCD98:
    cmplwi r0, 0xe0
    blt L_801DCDB0
    cmplwi r0, 0xef
    bgt L_801DCDB0
    li r0, 0xe0
    b L_801DCDCC
L_801DCDB0:
    cmplwi r0, 0xbd
    beq L_801DCDC0
    cmplwi r0, 0xbf
    bne L_801DCDC8
L_801DCDC0:
    li r0, 0xbd
    b L_801DCDCC
L_801DCDC8:
    li r0, 0x0
L_801DCDCC:
    cmplwi r0, 0xe0
    beq L_801DCDDC
    li r0, 0x0
    b L_801DCE04
L_801DCDDC:
    lbz r0, 0x20(r3)
    cmplwi r0, 0x1
    ble L_801DCDF0
    li r0, 0x0
    b L_801DCE04
L_801DCDF0:
    cmplwi r0, 0x0
    bne L_801DCE00
    li r0, 0x0
    b L_801DCE04
L_801DCE00:
    li r0, 0x1
L_801DCE04:
    cmpwi r0, 0x0
    bne L_801DCE14
    li r3, 0x0
    blr
L_801DCE14:
    lbz r0, 0x26(r3)
    stw r0, 0x0(r5)
    lwz r0, 0x0(r5)
    cmpwi r0, 0x3f
    ble L_801DCE30
    li r0, -0x1
    stw r0, 0x0(r5)
L_801DCE30:
    li r3, 0x1
    blr
}

/* fn_801DCE38: Stat accessor: entry->0x25; a value above 0x3f is reported as -1.
 */
asm void fn_801DCE38(void) {
    nofralloc
    li r0, -0x1
    stw r0, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r8, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DCE64
    cmpwi r0, -0x1
    bge L_801DCE5C
    b L_801DCE64
L_801DCE5C:
    li r0, 0x0
    b L_801DCE68
L_801DCE64:
    li r0, 0x1
L_801DCE68:
    cmpwi r0, 0x0
    bne L_801DCE78
    li r0, 0x0
    b L_801DCEA8
L_801DCE78:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DCE90
    cmpwi r3, 0x6e
    blt L_801DCE94
L_801DCE90:
    li r0, 0x1
L_801DCE94:
    cmpwi r0, 0x0
    bne L_801DCEA4
    li r0, 0x0
    b L_801DCEA8
L_801DCEA4:
    li r0, 0x1
L_801DCEA8:
    cmpwi r0, 0x0
    bne L_801DCEB8
    li r3, 0x0
    b L_801DCF08
L_801DCEB8:
    li r3, 0x0
    li r0, 0xd
    mr r7, r3
    clrlwi r9, r4, 24
    mtctr r0
L_801DCECC:
    addi r6, r8, 0x180
    lbz r0, 0x198(r8)
    cmplw r0, r9
    bne L_801DCEE4
    mr r3, r6
    b L_801DCF08
L_801DCEE4:
    addi r6, r8, 0x1c0
    lbz r0, 0x1d8(r8)
    cmplw r0, r9
    bne L_801DCEFC
    mr r3, r6
    b L_801DCF08
L_801DCEFC:
    addi r8, r8, 0x80
    addi r7, r7, 0x1
    bdnz L_801DCECC
L_801DCF08:
    cmplwi r3, 0x0
    bne L_801DCF18
    li r3, 0x0
    blr
L_801DCF18:
    clrlwi r0, r4, 24
    cmplwi r0, 0xc0
    blt L_801DCF34
    cmplwi r0, 0xdf
    bgt L_801DCF34
    li r0, 0xc0
    b L_801DCF68
L_801DCF34:
    cmplwi r0, 0xe0
    blt L_801DCF4C
    cmplwi r0, 0xef
    bgt L_801DCF4C
    li r0, 0xe0
    b L_801DCF68
L_801DCF4C:
    cmplwi r0, 0xbd
    beq L_801DCF5C
    cmplwi r0, 0xbf
    bne L_801DCF64
L_801DCF5C:
    li r0, 0xbd
    b L_801DCF68
L_801DCF64:
    li r0, 0x0
L_801DCF68:
    cmplwi r0, 0xe0
    beq L_801DCF78
    li r0, 0x0
    b L_801DCFA0
L_801DCF78:
    lbz r0, 0x20(r3)
    cmplwi r0, 0x1
    ble L_801DCF8C
    li r0, 0x0
    b L_801DCFA0
L_801DCF8C:
    cmplwi r0, 0x0
    bne L_801DCF9C
    li r0, 0x0
    b L_801DCFA0
L_801DCF9C:
    li r0, 0x1
L_801DCFA0:
    cmpwi r0, 0x0
    bne L_801DCFB0
    li r3, 0x0
    blr
L_801DCFB0:
    lbz r0, 0x25(r3)
    stw r0, 0x0(r5)
    lwz r0, 0x0(r5)
    cmpwi r0, 0x3f
    ble L_801DCFCC
    li r0, -0x1
    stw r0, 0x0(r5)
L_801DCFCC:
    li r3, 0x1
    blr
}

/* fn_801DCFD4: Stat accessor: entry->0x24 (default 0).
 */
asm void fn_801DCFD4(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r8, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DCFFC
    cmpwi r0, -0x1
    bge L_801DD000
    b L_801DCFFC
    b L_801DD000
L_801DCFFC:
    li r6, 0x1
L_801DD000:
    cmpwi r6, 0x0
    bne L_801DD010
    li r0, 0x0
    b L_801DD040
L_801DD010:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DD028
    cmpwi r3, 0x6e
    blt L_801DD02C
L_801DD028:
    li r0, 0x1
L_801DD02C:
    cmpwi r0, 0x0
    bne L_801DD03C
    li r0, 0x0
    b L_801DD040
L_801DD03C:
    li r0, 0x1
L_801DD040:
    cmpwi r0, 0x0
    bne L_801DD050
    li r3, 0x0
    b L_801DD0A0
L_801DD050:
    li r3, 0x0
    li r0, 0xd
    mr r7, r3
    clrlwi r9, r4, 24
    mtctr r0
L_801DD064:
    addi r6, r8, 0x180
    lbz r0, 0x198(r8)
    cmplw r0, r9
    bne L_801DD07C
    mr r3, r6
    b L_801DD0A0
L_801DD07C:
    addi r6, r8, 0x1c0
    lbz r0, 0x1d8(r8)
    cmplw r0, r9
    bne L_801DD094
    mr r3, r6
    b L_801DD0A0
L_801DD094:
    addi r8, r8, 0x80
    addi r7, r7, 0x1
    bdnz L_801DD064
L_801DD0A0:
    cmplwi r3, 0x0
    bne L_801DD0B0
    li r3, 0x0
    blr
L_801DD0B0:
    clrlwi r0, r4, 24
    cmplwi r0, 0xc0
    blt L_801DD0CC
    cmplwi r0, 0xdf
    bgt L_801DD0CC
    li r0, 0xc0
    b L_801DD100
L_801DD0CC:
    cmplwi r0, 0xe0
    blt L_801DD0E4
    cmplwi r0, 0xef
    bgt L_801DD0E4
    li r0, 0xe0
    b L_801DD100
L_801DD0E4:
    cmplwi r0, 0xbd
    beq L_801DD0F4
    cmplwi r0, 0xbf
    bne L_801DD0FC
L_801DD0F4:
    li r0, 0xbd
    b L_801DD100
L_801DD0FC:
    li r0, 0x0
L_801DD100:
    cmplwi r0, 0xe0
    beq L_801DD110
    li r0, 0x0
    b L_801DD138
L_801DD110:
    lbz r0, 0x20(r3)
    cmplwi r0, 0x1
    ble L_801DD124
    li r0, 0x0
    b L_801DD138
L_801DD124:
    cmplwi r0, 0x0
    bne L_801DD134
    li r0, 0x0
    b L_801DD138
L_801DD134:
    li r0, 0x1
L_801DD138:
    cmpwi r0, 0x0
    bne L_801DD148
    li r3, 0x0
    blr
L_801DD148:
    lbz r0, 0x24(r3)
    li r3, 0x1
    stw r0, 0x0(r5)
    blr
}

/* fn_801DD158: Stat accessor: bit 4 of entry->0x23 (extrwi 1,27).
 */
asm void fn_801DD158(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r8, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DD180
    cmpwi r0, -0x1
    bge L_801DD184
    b L_801DD180
    b L_801DD184
L_801DD180:
    li r6, 0x1
L_801DD184:
    cmpwi r6, 0x0
    bne L_801DD194
    li r0, 0x0
    b L_801DD1C4
L_801DD194:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DD1AC
    cmpwi r3, 0x6e
    blt L_801DD1B0
L_801DD1AC:
    li r0, 0x1
L_801DD1B0:
    cmpwi r0, 0x0
    bne L_801DD1C0
    li r0, 0x0
    b L_801DD1C4
L_801DD1C0:
    li r0, 0x1
L_801DD1C4:
    cmpwi r0, 0x0
    bne L_801DD1D4
    li r3, 0x0
    b L_801DD224
L_801DD1D4:
    li r3, 0x0
    li r0, 0xd
    mr r7, r3
    clrlwi r9, r4, 24
    mtctr r0
L_801DD1E8:
    addi r6, r8, 0x180
    lbz r0, 0x198(r8)
    cmplw r0, r9
    bne L_801DD200
    mr r3, r6
    b L_801DD224
L_801DD200:
    addi r6, r8, 0x1c0
    lbz r0, 0x1d8(r8)
    cmplw r0, r9
    bne L_801DD218
    mr r3, r6
    b L_801DD224
L_801DD218:
    addi r8, r8, 0x80
    addi r7, r7, 0x1
    bdnz L_801DD1E8
L_801DD224:
    cmplwi r3, 0x0
    bne L_801DD234
    li r3, 0x0
    blr
L_801DD234:
    clrlwi r0, r4, 24
    cmplwi r0, 0xc0
    blt L_801DD250
    cmplwi r0, 0xdf
    bgt L_801DD250
    li r0, 0xc0
    b L_801DD284
L_801DD250:
    cmplwi r0, 0xe0
    blt L_801DD268
    cmplwi r0, 0xef
    bgt L_801DD268
    li r0, 0xe0
    b L_801DD284
L_801DD268:
    cmplwi r0, 0xbd
    beq L_801DD278
    cmplwi r0, 0xbf
    bne L_801DD280
L_801DD278:
    li r0, 0xbd
    b L_801DD284
L_801DD280:
    li r0, 0x0
L_801DD284:
    cmplwi r0, 0xe0
    beq L_801DD294
    li r0, 0x0
    b L_801DD2BC
L_801DD294:
    lbz r0, 0x20(r3)
    cmplwi r0, 0x1
    ble L_801DD2A8
    li r0, 0x0
    b L_801DD2BC
L_801DD2A8:
    cmplwi r0, 0x0
    bne L_801DD2B8
    li r0, 0x0
    b L_801DD2BC
L_801DD2B8:
    li r0, 0x1
L_801DD2BC:
    cmpwi r0, 0x0
    bne L_801DD2CC
    li r3, 0x0
    blr
L_801DD2CC:
    lbz r0, 0x23(r3)
    li r3, 0x1
    extrwi r0, r0, 1, 27
    stw r0, 0x0(r5)
    blr
}

/* fn_801DD2E0: Stat accessor: bit 0 of entry->0x23 (clrlwi 31).
 */
asm void fn_801DD2E0(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r8, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DD308
    cmpwi r0, -0x1
    bge L_801DD30C
    b L_801DD308
    b L_801DD30C
L_801DD308:
    li r6, 0x1
L_801DD30C:
    cmpwi r6, 0x0
    bne L_801DD31C
    li r0, 0x0
    b L_801DD34C
L_801DD31C:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DD334
    cmpwi r3, 0x6e
    blt L_801DD338
L_801DD334:
    li r0, 0x1
L_801DD338:
    cmpwi r0, 0x0
    bne L_801DD348
    li r0, 0x0
    b L_801DD34C
L_801DD348:
    li r0, 0x1
L_801DD34C:
    cmpwi r0, 0x0
    bne L_801DD35C
    li r3, 0x0
    b L_801DD3AC
L_801DD35C:
    li r3, 0x0
    li r0, 0xd
    mr r7, r3
    clrlwi r9, r4, 24
    mtctr r0
L_801DD370:
    addi r6, r8, 0x180
    lbz r0, 0x198(r8)
    cmplw r0, r9
    bne L_801DD388
    mr r3, r6
    b L_801DD3AC
L_801DD388:
    addi r6, r8, 0x1c0
    lbz r0, 0x1d8(r8)
    cmplw r0, r9
    bne L_801DD3A0
    mr r3, r6
    b L_801DD3AC
L_801DD3A0:
    addi r8, r8, 0x80
    addi r7, r7, 0x1
    bdnz L_801DD370
L_801DD3AC:
    cmplwi r3, 0x0
    bne L_801DD3BC
    li r3, 0x0
    blr
L_801DD3BC:
    clrlwi r0, r4, 24
    cmplwi r0, 0xc0
    blt L_801DD3D8
    cmplwi r0, 0xdf
    bgt L_801DD3D8
    li r0, 0xc0
    b L_801DD40C
L_801DD3D8:
    cmplwi r0, 0xe0
    blt L_801DD3F0
    cmplwi r0, 0xef
    bgt L_801DD3F0
    li r0, 0xe0
    b L_801DD40C
L_801DD3F0:
    cmplwi r0, 0xbd
    beq L_801DD400
    cmplwi r0, 0xbf
    bne L_801DD408
L_801DD400:
    li r0, 0xbd
    b L_801DD40C
L_801DD408:
    li r0, 0x0
L_801DD40C:
    cmplwi r0, 0xe0
    beq L_801DD41C
    li r0, 0x0
    b L_801DD444
L_801DD41C:
    lbz r0, 0x20(r3)
    cmplwi r0, 0x1
    ble L_801DD430
    li r0, 0x0
    b L_801DD444
L_801DD430:
    cmplwi r0, 0x0
    bne L_801DD440
    li r0, 0x0
    b L_801DD444
L_801DD440:
    li r0, 0x1
L_801DD444:
    cmpwi r0, 0x0
    bne L_801DD454
    li r3, 0x0
    blr
L_801DD454:
    lbz r0, 0x23(r3)
    li r3, 0x1
    clrlwi r0, r0, 31
    stw r0, 0x0(r5)
    blr
}

/* fn_801DD468: Stat accessor: entry->0x22.
 */
asm void fn_801DD468(void) {
    nofralloc
    li r0, -0x1
    stw r0, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r8, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DD494
    cmpwi r0, -0x1
    bge L_801DD48C
    b L_801DD494
L_801DD48C:
    li r0, 0x0
    b L_801DD498
L_801DD494:
    li r0, 0x1
L_801DD498:
    cmpwi r0, 0x0
    bne L_801DD4A8
    li r0, 0x0
    b L_801DD4D8
L_801DD4A8:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DD4C0
    cmpwi r3, 0x6e
    blt L_801DD4C4
L_801DD4C0:
    li r0, 0x1
L_801DD4C4:
    cmpwi r0, 0x0
    bne L_801DD4D4
    li r0, 0x0
    b L_801DD4D8
L_801DD4D4:
    li r0, 0x1
L_801DD4D8:
    cmpwi r0, 0x0
    bne L_801DD4E8
    li r3, 0x0
    b L_801DD538
L_801DD4E8:
    li r3, 0x0
    li r0, 0xd
    mr r7, r3
    clrlwi r9, r4, 24
    mtctr r0
L_801DD4FC:
    addi r6, r8, 0x180
    lbz r0, 0x198(r8)
    cmplw r0, r9
    bne L_801DD514
    mr r3, r6
    b L_801DD538
L_801DD514:
    addi r6, r8, 0x1c0
    lbz r0, 0x1d8(r8)
    cmplw r0, r9
    bne L_801DD52C
    mr r3, r6
    b L_801DD538
L_801DD52C:
    addi r8, r8, 0x80
    addi r7, r7, 0x1
    bdnz L_801DD4FC
L_801DD538:
    cmplwi r3, 0x0
    bne L_801DD548
    li r3, 0x0
    blr
L_801DD548:
    clrlwi r0, r4, 24
    cmplwi r0, 0xc0
    blt L_801DD564
    cmplwi r0, 0xdf
    bgt L_801DD564
    li r0, 0xc0
    b L_801DD598
L_801DD564:
    cmplwi r0, 0xe0
    blt L_801DD57C
    cmplwi r0, 0xef
    bgt L_801DD57C
    li r0, 0xe0
    b L_801DD598
L_801DD57C:
    cmplwi r0, 0xbd
    beq L_801DD58C
    cmplwi r0, 0xbf
    bne L_801DD594
L_801DD58C:
    li r0, 0xbd
    b L_801DD598
L_801DD594:
    li r0, 0x0
L_801DD598:
    cmplwi r0, 0xe0
    beq L_801DD5A8
    li r0, 0x0
    b L_801DD5D0
L_801DD5A8:
    lbz r0, 0x20(r3)
    cmplwi r0, 0x1
    ble L_801DD5BC
    li r0, 0x0
    b L_801DD5D0
L_801DD5BC:
    cmplwi r0, 0x0
    bne L_801DD5CC
    li r0, 0x0
    b L_801DD5D0
L_801DD5CC:
    li r0, 0x1
L_801DD5D0:
    cmpwi r0, 0x0
    bne L_801DD5E0
    li r3, 0x0
    blr
L_801DD5E0:
    lbz r0, 0x22(r3)
    li r3, 0x1
    stw r0, 0x0(r5)
    blr
}

/* fn_801DD5F0: Stat accessor: entry->0x21.
 */
asm void fn_801DD5F0(void) {
    nofralloc
    li r0, -0x1
    stw r0, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r8, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DD61C
    cmpwi r0, -0x1
    bge L_801DD614
    b L_801DD61C
L_801DD614:
    li r0, 0x0
    b L_801DD620
L_801DD61C:
    li r0, 0x1
L_801DD620:
    cmpwi r0, 0x0
    bne L_801DD630
    li r0, 0x0
    b L_801DD660
L_801DD630:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DD648
    cmpwi r3, 0x6e
    blt L_801DD64C
L_801DD648:
    li r0, 0x1
L_801DD64C:
    cmpwi r0, 0x0
    bne L_801DD65C
    li r0, 0x0
    b L_801DD660
L_801DD65C:
    li r0, 0x1
L_801DD660:
    cmpwi r0, 0x0
    bne L_801DD670
    li r3, 0x0
    b L_801DD6C0
L_801DD670:
    li r3, 0x0
    li r0, 0xd
    mr r7, r3
    clrlwi r9, r4, 24
    mtctr r0
L_801DD684:
    addi r6, r8, 0x180
    lbz r0, 0x198(r8)
    cmplw r0, r9
    bne L_801DD69C
    mr r3, r6
    b L_801DD6C0
L_801DD69C:
    addi r6, r8, 0x1c0
    lbz r0, 0x1d8(r8)
    cmplw r0, r9
    bne L_801DD6B4
    mr r3, r6
    b L_801DD6C0
L_801DD6B4:
    addi r8, r8, 0x80
    addi r7, r7, 0x1
    bdnz L_801DD684
L_801DD6C0:
    cmplwi r3, 0x0
    bne L_801DD6D0
    li r3, 0x0
    blr
L_801DD6D0:
    clrlwi r0, r4, 24
    cmplwi r0, 0xc0
    blt L_801DD6EC
    cmplwi r0, 0xdf
    bgt L_801DD6EC
    li r0, 0xc0
    b L_801DD720
L_801DD6EC:
    cmplwi r0, 0xe0
    blt L_801DD704
    cmplwi r0, 0xef
    bgt L_801DD704
    li r0, 0xe0
    b L_801DD720
L_801DD704:
    cmplwi r0, 0xbd
    beq L_801DD714
    cmplwi r0, 0xbf
    bne L_801DD71C
L_801DD714:
    li r0, 0xbd
    b L_801DD720
L_801DD71C:
    li r0, 0x0
L_801DD720:
    cmplwi r0, 0xe0
    beq L_801DD730
    li r0, 0x0
    b L_801DD758
L_801DD730:
    lbz r0, 0x20(r3)
    cmplwi r0, 0x1
    ble L_801DD744
    li r0, 0x0
    b L_801DD758
L_801DD744:
    cmplwi r0, 0x0
    bne L_801DD754
    li r0, 0x0
    b L_801DD758
L_801DD754:
    li r0, 0x1
L_801DD758:
    cmpwi r0, 0x0
    bne L_801DD768
    li r3, 0x0
    blr
L_801DD768:
    lbz r0, 0x21(r3)
    li r3, 0x1
    stw r0, 0x0(r5)
    blr
}

/* fn_801DD778: Stat accessor: switch on the sampling-rate index entry->0x1f.  The nine
 * bodies are the ADX rates 24000/24000/25000/29970/30000/50000/59940/60000
 * and 60000 Hz, read through jumptable_80298158; anything else yields 0.
 */
asm void fn_801DD778(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r8, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DD7A0
    cmpwi r0, -0x1
    bge L_801DD7A4
    b L_801DD7A0
    b L_801DD7A4
L_801DD7A0:
    li r6, 0x1
L_801DD7A4:
    cmpwi r6, 0x0
    bne L_801DD7B4
    li r0, 0x0
    b L_801DD7E4
L_801DD7B4:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DD7CC
    cmpwi r3, 0x6e
    blt L_801DD7D0
L_801DD7CC:
    li r0, 0x1
L_801DD7D0:
    cmpwi r0, 0x0
    bne L_801DD7E0
    li r0, 0x0
    b L_801DD7E4
L_801DD7E0:
    li r0, 0x1
L_801DD7E4:
    cmpwi r0, 0x0
    bne L_801DD7F4
    li r3, 0x0
    b L_801DD844
L_801DD7F4:
    li r3, 0x0
    li r0, 0xd
    mr r7, r3
    clrlwi r9, r4, 24
    mtctr r0
L_801DD808:
    addi r6, r8, 0x180
    lbz r0, 0x198(r8)
    cmplw r0, r9
    bne L_801DD820
    mr r3, r6
    b L_801DD844
L_801DD820:
    addi r6, r8, 0x1c0
    lbz r0, 0x1d8(r8)
    cmplw r0, r9
    bne L_801DD838
    mr r3, r6
    b L_801DD844
L_801DD838:
    addi r8, r8, 0x80
    addi r7, r7, 0x1
    bdnz L_801DD808
L_801DD844:
    cmplwi r3, 0x0
    bne L_801DD854
    li r3, 0x0
    blr
L_801DD854:
    clrlwi r0, r4, 24
    cmplwi r0, 0xc0
    blt L_801DD870
    cmplwi r0, 0xdf
    bgt L_801DD870
    li r0, 0xc0
    b L_801DD8A4
L_801DD870:
    cmplwi r0, 0xe0
    blt L_801DD888
    cmplwi r0, 0xef
    bgt L_801DD888
    li r0, 0xe0
    b L_801DD8A4
L_801DD888:
    cmplwi r0, 0xbd
    beq L_801DD898
    cmplwi r0, 0xbf
    bne L_801DD8A0
L_801DD898:
    li r0, 0xbd
    b L_801DD8A4
L_801DD8A0:
    li r0, 0x0
L_801DD8A4:
    cmplwi r0, 0xe0
    beq L_801DD8B4
    li r3, 0x0
    blr
L_801DD8B4:
    lbz r0, 0x1f(r3)
    cmplwi r0, 0x8
    bgt L_801DD924
    lis r3, jumptable_80298158@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80298158@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r0, 0x5da8
    b L_801DD928
    li r0, 0x5dc0
    b L_801DD928
    li r0, 0x61a8
    b L_801DD928
    li r0, 0x7512
    b L_801DD928
    li r0, 0x7530
    b L_801DD928
    lis r3, 0x1
    subi r0, r3, 0x3cb0
    b L_801DD928
    lis r3, 0x1
    subi r0, r3, 0x15dc
    b L_801DD928
    lis r3, 0x1
    subi r0, r3, 0x15a0
    b L_801DD928
L_801DD924:
    li r0, 0x0
L_801DD928:
    stw r0, 0x0(r5)
    li r3, 0x1
    blr
}

/* fn_801DD934: Stat accessor with two outputs: two 12-bit packed windows spanning
 * entry->0x1c..0x1e.
 */
asm void fn_801DD934(void) {
    nofralloc
    li r7, 0x0
    stw r7, 0x0(r5)
    stw r7, 0x0(r6)
    lwz r0, 0x0(r3)
    lwz r9, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DD960
    cmpwi r0, -0x1
    bge L_801DD964
    b L_801DD960
    b L_801DD964
L_801DD960:
    li r7, 0x1
L_801DD964:
    cmpwi r7, 0x0
    bne L_801DD974
    li r0, 0x0
    b L_801DD9A4
L_801DD974:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DD98C
    cmpwi r3, 0x6e
    blt L_801DD990
L_801DD98C:
    li r0, 0x1
L_801DD990:
    cmpwi r0, 0x0
    bne L_801DD9A0
    li r0, 0x0
    b L_801DD9A4
L_801DD9A0:
    li r0, 0x1
L_801DD9A4:
    cmpwi r0, 0x0
    bne L_801DD9B4
    li r7, 0x0
    b L_801DDA04
L_801DD9B4:
    li r7, 0x0
    li r0, 0xd
    mr r8, r7
    clrlwi r10, r4, 24
    mtctr r0
L_801DD9C8:
    addi r3, r9, 0x180
    lbz r0, 0x198(r9)
    cmplw r0, r10
    bne L_801DD9E0
    mr r7, r3
    b L_801DDA04
L_801DD9E0:
    addi r3, r9, 0x1c0
    lbz r0, 0x1d8(r9)
    cmplw r0, r10
    bne L_801DD9F8
    mr r7, r3
    b L_801DDA04
L_801DD9F8:
    addi r9, r9, 0x80
    addi r8, r8, 0x1
    bdnz L_801DD9C8
L_801DDA04:
    cmplwi r7, 0x0
    bne L_801DDA14
    li r3, 0x0
    blr
L_801DDA14:
    clrlwi r0, r4, 24
    cmplwi r0, 0xc0
    blt L_801DDA30
    cmplwi r0, 0xdf
    bgt L_801DDA30
    li r0, 0xc0
    b L_801DDA64
L_801DDA30:
    cmplwi r0, 0xe0
    blt L_801DDA48
    cmplwi r0, 0xef
    bgt L_801DDA48
    li r0, 0xe0
    b L_801DDA64
L_801DDA48:
    cmplwi r0, 0xbd
    beq L_801DDA58
    cmplwi r0, 0xbf
    bne L_801DDA60
L_801DDA58:
    li r0, 0xbd
    b L_801DDA64
L_801DDA60:
    li r0, 0x0
L_801DDA64:
    cmplwi r0, 0xe0
    beq L_801DDA74
    li r3, 0x0
    blr
L_801DDA74:
    lbz r0, 0x1c(r7)
    li r3, 0x1
    stw r0, 0x0(r5)
    lbz r0, 0x1d(r7)
    lwz r4, 0x0(r5)
    extrwi r0, r0, 4, 24
    rlwimi r0, r4, 4, 0, 27
    stw r0, 0x0(r5)
    lwz r0, 0x0(r5)
    clrlwi r0, r0, 20
    stw r0, 0x0(r5)
    lbz r0, 0x1d(r7)
    stw r0, 0x0(r6)
    lwz r4, 0x0(r6)
    lbz r0, 0x1e(r7)
    rlwimi r0, r4, 8, 0, 23
    stw r0, 0x0(r6)
    lwz r0, 0x0(r6)
    clrlwi r0, r0, 20
    stw r0, 0x0(r6)
    blr
}

/* fn_801DDAC8: Stat accessor: entry->0x1a byte-swapped; 0xffff becomes 0.
 */
asm void fn_801DDAC8(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r8, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DDAF0
    cmpwi r0, -0x1
    bge L_801DDAF4
    b L_801DDAF0
    b L_801DDAF4
L_801DDAF0:
    li r6, 0x1
L_801DDAF4:
    cmpwi r6, 0x0
    bne L_801DDB04
    li r0, 0x0
    b L_801DDB34
L_801DDB04:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DDB1C
    cmpwi r3, 0x6e
    blt L_801DDB20
L_801DDB1C:
    li r0, 0x1
L_801DDB20:
    cmpwi r0, 0x0
    bne L_801DDB30
    li r0, 0x0
    b L_801DDB34
L_801DDB30:
    li r0, 0x1
L_801DDB34:
    cmpwi r0, 0x0
    bne L_801DDB44
    li r3, 0x0
    b L_801DDB94
L_801DDB44:
    li r3, 0x0
    li r0, 0xd
    mr r7, r3
    clrlwi r9, r4, 24
    mtctr r0
L_801DDB58:
    addi r6, r8, 0x180
    lbz r0, 0x198(r8)
    cmplw r0, r9
    bne L_801DDB70
    mr r3, r6
    b L_801DDB94
L_801DDB70:
    addi r6, r8, 0x1c0
    lbz r0, 0x1d8(r8)
    cmplw r0, r9
    bne L_801DDB88
    mr r3, r6
    b L_801DDB94
L_801DDB88:
    addi r8, r8, 0x80
    addi r7, r7, 0x1
    bdnz L_801DDB58
L_801DDB94:
    cmplwi r3, 0x0
    bne L_801DDBA4
    li r3, 0x0
    blr
L_801DDBA4:
    clrlwi r0, r4, 24
    cmplwi r0, 0xc0
    blt L_801DDBC0
    cmplwi r0, 0xdf
    bgt L_801DDBC0
    li r0, 0xc0
    b L_801DDBF4
L_801DDBC0:
    cmplwi r0, 0xe0
    blt L_801DDBD8
    cmplwi r0, 0xef
    bgt L_801DDBD8
    li r0, 0xe0
    b L_801DDBF4
L_801DDBD8:
    cmplwi r0, 0xbd
    beq L_801DDBE8
    cmplwi r0, 0xbf
    bne L_801DDBF0
L_801DDBE8:
    li r0, 0xbd
    b L_801DDBF4
L_801DDBF0:
    li r0, 0x0
L_801DDBF4:
    cmplwi r0, 0xe0
    beq L_801DDC04
    li r3, 0x0
    blr
L_801DDC04:
    lhz r3, 0x1a(r3)
    srawi r0, r3, 8
    clrlwi r0, r0, 24
    rlwimi r0, r3, 8, 16, 23
    clrlwi r0, r0, 16
    extsh r3, r0
    addis r0, r3, 0x0
    cmplwi r0, 0xffff
    mr r0, r3
    bne L_801DDC30
    li r0, 0x0
L_801DDC30:
    stw r0, 0x0(r5)
    li r3, 0x1
    blr
}

asm void fn_801DDC3C(void) {
    nofralloc
    li r0, -0x1
    stw r0, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r8, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DDC68
    cmpwi r0, -0x1
    bge L_801DDC60
    b L_801DDC68
L_801DDC60:
    li r0, 0x0
    b L_801DDC6C
L_801DDC68:
    li r0, 0x1
L_801DDC6C:
    cmpwi r0, 0x0
    bne L_801DDC7C
    li r0, 0x0
    b L_801DDCAC
L_801DDC7C:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DDC94
    cmpwi r3, 0x6e
    blt L_801DDC98
L_801DDC94:
    li r0, 0x1
L_801DDC98:
    cmpwi r0, 0x0
    bne L_801DDCA8
    li r0, 0x0
    b L_801DDCAC
L_801DDCA8:
    li r0, 0x1
L_801DDCAC:
    cmpwi r0, 0x0
    bne L_801DDCBC
    li r3, 0x0
    b L_801DDD0C
L_801DDCBC:
    li r3, 0x0
    li r0, 0xd
    mr r7, r3
    clrlwi r9, r4, 24
    mtctr r0
L_801DDCD0:
    addi r6, r8, 0x180
    lbz r0, 0x198(r8)
    cmplw r0, r9
    bne L_801DDCE8
    mr r3, r6
    b L_801DDD0C
L_801DDCE8:
    addi r6, r8, 0x1c0
    lbz r0, 0x1d8(r8)
    cmplw r0, r9
    bne L_801DDD00
    mr r3, r6
    b L_801DDD0C
L_801DDD00:
    addi r8, r8, 0x80
    addi r7, r7, 0x1
    bdnz L_801DDCD0
L_801DDD0C:
    cmplwi r3, 0x0
    bne L_801DDD1C
    li r3, 0x0
    blr
L_801DDD1C:
    clrlwi r0, r4, 24
    cmplwi r0, 0xc0
    blt L_801DDD38
    cmplwi r0, 0xdf
    bgt L_801DDD38
    li r0, 0xc0
    b L_801DDD6C
L_801DDD38:
    cmplwi r0, 0xe0
    blt L_801DDD50
    cmplwi r0, 0xef
    bgt L_801DDD50
    li r0, 0xe0
    b L_801DDD6C
L_801DDD50:
    cmplwi r0, 0xbd
    beq L_801DDD60
    cmplwi r0, 0xbf
    bne L_801DDD68
L_801DDD60:
    li r0, 0xbd
    b L_801DDD6C
L_801DDD68:
    li r0, 0x0
L_801DDD6C:
    cmplwi r0, 0xe0
    beq L_801DDD7C
    li r3, 0x0
    blr
L_801DDD7C:
    lbz r0, 0x19(r3)
    li r3, 0x1
    stw r0, 0x0(r5)
    blr
}

/* fn_801DDD8C: Stat accessor: entry->0x1c byte-swapped.
 */
asm void fn_801DDD8C(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r8, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DDDB4
    cmpwi r0, -0x1
    bge L_801DDDB8
    b L_801DDDB4
    b L_801DDDB8
L_801DDDB4:
    li r6, 0x1
L_801DDDB8:
    cmpwi r6, 0x0
    bne L_801DDDC8
    li r0, 0x0
    b L_801DDDF8
L_801DDDC8:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DDDE0
    cmpwi r3, 0x6e
    blt L_801DDDE4
L_801DDDE0:
    li r0, 0x1
L_801DDDE4:
    cmpwi r0, 0x0
    bne L_801DDDF4
    li r0, 0x0
    b L_801DDDF8
L_801DDDF4:
    li r0, 0x1
L_801DDDF8:
    cmpwi r0, 0x0
    bne L_801DDE08
    li r3, 0x0
    b L_801DDE58
L_801DDE08:
    li r3, 0x0
    li r0, 0xd
    mr r7, r3
    clrlwi r9, r4, 24
    mtctr r0
L_801DDE1C:
    addi r6, r8, 0x180
    lbz r0, 0x198(r8)
    cmplw r0, r9
    bne L_801DDE34
    mr r3, r6
    b L_801DDE58
L_801DDE34:
    addi r6, r8, 0x1c0
    lbz r0, 0x1d8(r8)
    cmplw r0, r9
    bne L_801DDE4C
    mr r3, r6
    b L_801DDE58
L_801DDE4C:
    addi r8, r8, 0x80
    addi r7, r7, 0x1
    bdnz L_801DDE1C
L_801DDE58:
    cmplwi r3, 0x0
    bne L_801DDE68
    li r3, 0x0
    blr
L_801DDE68:
    clrlwi r0, r4, 24
    cmplwi r0, 0xc0
    blt L_801DDE84
    cmplwi r0, 0xdf
    bgt L_801DDE84
    li r0, 0xc0
    b L_801DDEB8
L_801DDE84:
    cmplwi r0, 0xe0
    blt L_801DDE9C
    cmplwi r0, 0xef
    bgt L_801DDE9C
    li r0, 0xe0
    b L_801DDEB8
L_801DDE9C:
    cmplwi r0, 0xbd
    beq L_801DDEAC
    cmplwi r0, 0xbf
    bne L_801DDEB4
L_801DDEAC:
    li r0, 0xbd
    b L_801DDEB8
L_801DDEB4:
    li r0, 0x0
L_801DDEB8:
    cmplwi r0, 0xc0
    beq L_801DDEC8
    li r3, 0x0
    blr
L_801DDEC8:
    lwz r6, 0x1c(r3)
    li r3, 0x1
    rlwinm r0, r6, 8, 8, 15
    rlwimi r0, r6, 24, 0, 7
    rlwimi r0, r6, 24, 16, 23
    rlwimi r0, r6, 8, 24, 31
    stw r0, 0x0(r5)
    blr
}

/* fn_801DDEE8: Stat accessor: entry->0x1b (only for type class 0xc0).
 */
asm void fn_801DDEE8(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r8, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DDF10
    cmpwi r0, -0x1
    bge L_801DDF14
    b L_801DDF10
    b L_801DDF14
L_801DDF10:
    li r6, 0x1
L_801DDF14:
    cmpwi r6, 0x0
    bne L_801DDF24
    li r0, 0x0
    b L_801DDF54
L_801DDF24:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DDF3C
    cmpwi r3, 0x6e
    blt L_801DDF40
L_801DDF3C:
    li r0, 0x1
L_801DDF40:
    cmpwi r0, 0x0
    bne L_801DDF50
    li r0, 0x0
    b L_801DDF54
L_801DDF50:
    li r0, 0x1
L_801DDF54:
    cmpwi r0, 0x0
    bne L_801DDF64
    li r3, 0x0
    b L_801DDFB4
L_801DDF64:
    li r3, 0x0
    li r0, 0xd
    mr r7, r3
    clrlwi r9, r4, 24
    mtctr r0
L_801DDF78:
    addi r6, r8, 0x180
    lbz r0, 0x198(r8)
    cmplw r0, r9
    bne L_801DDF90
    mr r3, r6
    b L_801DDFB4
L_801DDF90:
    addi r6, r8, 0x1c0
    lbz r0, 0x1d8(r8)
    cmplw r0, r9
    bne L_801DDFA8
    mr r3, r6
    b L_801DDFB4
L_801DDFA8:
    addi r8, r8, 0x80
    addi r7, r7, 0x1
    bdnz L_801DDF78
L_801DDFB4:
    cmplwi r3, 0x0
    bne L_801DDFC4
    li r3, 0x0
    blr
L_801DDFC4:
    clrlwi r0, r4, 24
    cmplwi r0, 0xc0
    blt L_801DDFE0
    cmplwi r0, 0xdf
    bgt L_801DDFE0
    li r0, 0xc0
    b L_801DE014
L_801DDFE0:
    cmplwi r0, 0xe0
    blt L_801DDFF8
    cmplwi r0, 0xef
    bgt L_801DDFF8
    li r0, 0xe0
    b L_801DE014
L_801DDFF8:
    cmplwi r0, 0xbd
    beq L_801DE008
    cmplwi r0, 0xbf
    bne L_801DE010
L_801DE008:
    li r0, 0xbd
    b L_801DE014
L_801DE010:
    li r0, 0x0
L_801DE014:
    cmplwi r0, 0xc0
    beq L_801DE024
    li r3, 0x0
    blr
L_801DE024:
    lbz r0, 0x1b(r3)
    li r3, 0x1
    stw r0, 0x0(r5)
    blr
}

/* fn_801DE034: Stat accessor: entry->0x1a, but only when entry->0x19 == 1.
 */
asm void fn_801DE034(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r8, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DE05C
    cmpwi r0, -0x1
    bge L_801DE060
    b L_801DE05C
    b L_801DE060
L_801DE05C:
    li r6, 0x1
L_801DE060:
    cmpwi r6, 0x0
    bne L_801DE070
    li r0, 0x0
    b L_801DE0A0
L_801DE070:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DE088
    cmpwi r3, 0x6e
    blt L_801DE08C
L_801DE088:
    li r0, 0x1
L_801DE08C:
    cmpwi r0, 0x0
    bne L_801DE09C
    li r0, 0x0
    b L_801DE0A0
L_801DE09C:
    li r0, 0x1
L_801DE0A0:
    cmpwi r0, 0x0
    bne L_801DE0B0
    li r3, 0x0
    b L_801DE100
L_801DE0B0:
    li r3, 0x0
    li r0, 0xd
    mr r7, r3
    clrlwi r9, r4, 24
    mtctr r0
L_801DE0C4:
    addi r6, r8, 0x180
    lbz r0, 0x198(r8)
    cmplw r0, r9
    bne L_801DE0DC
    mr r3, r6
    b L_801DE100
L_801DE0DC:
    addi r6, r8, 0x1c0
    lbz r0, 0x1d8(r8)
    cmplw r0, r9
    bne L_801DE0F4
    mr r3, r6
    b L_801DE100
L_801DE0F4:
    addi r8, r8, 0x80
    addi r7, r7, 0x1
    bdnz L_801DE0C4
L_801DE100:
    cmplwi r3, 0x0
    bne L_801DE110
    li r3, 0x0
    blr
L_801DE110:
    clrlwi r0, r4, 24
    cmplwi r0, 0xc0
    blt L_801DE12C
    cmplwi r0, 0xdf
    bgt L_801DE12C
    li r0, 0xc0
    b L_801DE160
L_801DE12C:
    cmplwi r0, 0xe0
    blt L_801DE144
    cmplwi r0, 0xef
    bgt L_801DE144
    li r0, 0xe0
    b L_801DE160
L_801DE144:
    cmplwi r0, 0xbd
    beq L_801DE154
    cmplwi r0, 0xbf
    bne L_801DE15C
L_801DE154:
    li r0, 0xbd
    b L_801DE160
L_801DE15C:
    li r0, 0x0
L_801DE160:
    cmplwi r0, 0xc0
    beq L_801DE170
    li r3, 0x0
    blr
L_801DE170:
    lbz r0, 0x19(r3)
    cmplwi r0, 0x1
    beq L_801DE184
    li r3, 0x0
    blr
L_801DE184:
    lbz r0, 0x1a(r3)
    li r3, 0x1
    stw r0, 0x0(r5)
    blr
}

/* fn_801DE194: Stat accessor: entry->0x19.
 */
asm void fn_801DE194(void) {
    nofralloc
    li r0, -0x1
    stw r0, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r8, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DE1C0
    cmpwi r0, -0x1
    bge L_801DE1B8
    b L_801DE1C0
L_801DE1B8:
    li r0, 0x0
    b L_801DE1C4
L_801DE1C0:
    li r0, 0x1
L_801DE1C4:
    cmpwi r0, 0x0
    bne L_801DE1D4
    li r0, 0x0
    b L_801DE204
L_801DE1D4:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DE1EC
    cmpwi r3, 0x6e
    blt L_801DE1F0
L_801DE1EC:
    li r0, 0x1
L_801DE1F0:
    cmpwi r0, 0x0
    bne L_801DE200
    li r0, 0x0
    b L_801DE204
L_801DE200:
    li r0, 0x1
L_801DE204:
    cmpwi r0, 0x0
    bne L_801DE214
    li r3, 0x0
    b L_801DE264
L_801DE214:
    li r3, 0x0
    li r0, 0xd
    mr r7, r3
    clrlwi r9, r4, 24
    mtctr r0
L_801DE228:
    addi r6, r8, 0x180
    lbz r0, 0x198(r8)
    cmplw r0, r9
    bne L_801DE240
    mr r3, r6
    b L_801DE264
L_801DE240:
    addi r6, r8, 0x1c0
    lbz r0, 0x1d8(r8)
    cmplw r0, r9
    bne L_801DE258
    mr r3, r6
    b L_801DE264
L_801DE258:
    addi r8, r8, 0x80
    addi r7, r7, 0x1
    bdnz L_801DE228
L_801DE264:
    cmplwi r3, 0x0
    bne L_801DE274
    li r3, 0x0
    blr
L_801DE274:
    clrlwi r0, r4, 24
    cmplwi r0, 0xc0
    blt L_801DE290
    cmplwi r0, 0xdf
    bgt L_801DE290
    li r0, 0xc0
    b L_801DE2C4
L_801DE290:
    cmplwi r0, 0xe0
    blt L_801DE2A8
    cmplwi r0, 0xef
    bgt L_801DE2A8
    li r0, 0xe0
    b L_801DE2C4
L_801DE2A8:
    cmplwi r0, 0xbd
    beq L_801DE2B8
    cmplwi r0, 0xbf
    bne L_801DE2C0
L_801DE2B8:
    li r0, 0xbd
    b L_801DE2C4
L_801DE2C0:
    li r0, 0x0
L_801DE2C4:
    cmplwi r0, 0xc0
    beq L_801DE2D4
    li r3, 0x0
    blr
L_801DE2D4:
    lbz r0, 0x19(r3)
    li r3, 0x1
    stw r0, 0x0(r5)
    blr
}

/* fn_801DE2E4: Stat accessor: state->0xc0 byte-swapped.
 */
asm void fn_801DE2E4(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r4)
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DE30C
    cmpwi r0, -0x1
    bge L_801DE310
    b L_801DE30C
    b L_801DE310
L_801DE30C:
    li r6, 0x1
L_801DE310:
    cmpwi r6, 0x0
    bne L_801DE320
    li r0, 0x0
    b L_801DE350
L_801DE320:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DE338
    cmpwi r3, 0x6e
    blt L_801DE33C
L_801DE338:
    li r0, 0x1
L_801DE33C:
    cmpwi r0, 0x0
    bne L_801DE34C
    li r0, 0x0
    b L_801DE350
L_801DE34C:
    li r0, 0x1
L_801DE350:
    cmpwi r0, 0x0
    bne L_801DE360
    li r3, 0x0
    blr
L_801DE360:
    lwz r6, 0xc0(r5)
    li r3, 0x1
    rlwinm r0, r6, 8, 8, 15
    rlwimi r0, r6, 24, 0, 7
    rlwimi r0, r6, 24, 16, 23
    rlwimi r0, r6, 8, 24, 31
    stw r0, 0x0(r4)
    blr
}

/* fn_801DE380: Stat accessor: state->0xbc byte-swapped.
 */
asm void fn_801DE380(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r4)
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DE3A8
    cmpwi r0, -0x1
    bge L_801DE3AC
    b L_801DE3A8
    b L_801DE3AC
L_801DE3A8:
    li r6, 0x1
L_801DE3AC:
    cmpwi r6, 0x0
    bne L_801DE3BC
    li r0, 0x0
    b L_801DE3EC
L_801DE3BC:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DE3D4
    cmpwi r3, 0x6e
    blt L_801DE3D8
L_801DE3D4:
    li r0, 0x1
L_801DE3D8:
    cmpwi r0, 0x0
    bne L_801DE3E8
    li r0, 0x0
    b L_801DE3EC
L_801DE3E8:
    li r0, 0x1
L_801DE3EC:
    cmpwi r0, 0x0
    bne L_801DE3FC
    li r3, 0x0
    blr
L_801DE3FC:
    lwz r6, 0xbc(r5)
    li r3, 0x1
    rlwinm r0, r6, 8, 8, 15
    rlwimi r0, r6, 24, 0, 7
    rlwimi r0, r6, 24, 16, 23
    rlwimi r0, r6, 8, 24, 31
    stw r0, 0x0(r4)
    blr
}

/* fn_801DE41C: Stat accessor: state->0xb8 byte-swapped.
 */
asm void fn_801DE41C(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r4)
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DE444
    cmpwi r0, -0x1
    bge L_801DE448
    b L_801DE444
    b L_801DE448
L_801DE444:
    li r6, 0x1
L_801DE448:
    cmpwi r6, 0x0
    bne L_801DE458
    li r0, 0x0
    b L_801DE488
L_801DE458:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DE470
    cmpwi r3, 0x6e
    blt L_801DE474
L_801DE470:
    li r0, 0x1
L_801DE474:
    cmpwi r0, 0x0
    bne L_801DE484
    li r0, 0x0
    b L_801DE488
L_801DE484:
    li r0, 0x1
L_801DE488:
    cmpwi r0, 0x0
    bne L_801DE498
    li r3, 0x0
    blr
L_801DE498:
    lwz r6, 0xb8(r5)
    li r3, 0x1
    rlwinm r0, r6, 8, 8, 15
    rlwimi r0, r6, 24, 0, 7
    rlwimi r0, r6, 24, 16, 23
    rlwimi r0, r6, 8, 24, 31
    stw r0, 0x0(r4)
    blr
}

/* fn_801DE4B8: Stat accessor: state->0xb4 byte-swapped (needs type >= 0x6e).
 */
asm void fn_801DE4B8(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r4)
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DE4E0
    cmpwi r0, -0x1
    bge L_801DE4E4
    b L_801DE4E0
    b L_801DE4E4
L_801DE4E0:
    li r6, 0x1
L_801DE4E4:
    cmpwi r6, 0x0
    bne L_801DE4F4
    li r0, 0x0
    b L_801DE524
L_801DE4F4:
    lwz r6, 0xc(r3)
    li r0, 0x0
    cmpwi r6, 0x6b
    beq L_801DE50C
    cmpwi r6, 0x6e
    blt L_801DE510
L_801DE50C:
    li r0, 0x1
L_801DE510:
    cmpwi r0, 0x0
    bne L_801DE520
    li r0, 0x0
    b L_801DE524
L_801DE520:
    li r0, 0x1
L_801DE524:
    cmpwi r0, 0x0
    bne L_801DE534
    li r3, 0x0
    blr
L_801DE534:
    lwz r0, 0xc(r3)
    cmpwi r0, 0x6e
    bge L_801DE548
    li r3, 0x0
    blr
L_801DE548:
    lwz r6, 0xb4(r5)
    li r3, 0x1
    rlwinm r0, r6, 8, 8, 15
    rlwimi r0, r6, 24, 0, 7
    rlwimi r0, r6, 24, 16, 23
    rlwimi r0, r6, 8, 24, 31
    stw r0, 0x0(r4)
    blr
}

/* fn_801DE568: Stat accessor: state->0xb3.
 */
asm void fn_801DE568(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r4)
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DE590
    cmpwi r0, -0x1
    bge L_801DE594
    b L_801DE590
    b L_801DE594
L_801DE590:
    li r6, 0x1
L_801DE594:
    cmpwi r6, 0x0
    bne L_801DE5A4
    li r0, 0x0
    b L_801DE5D4
L_801DE5A4:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DE5BC
    cmpwi r3, 0x6e
    blt L_801DE5C0
L_801DE5BC:
    li r0, 0x1
L_801DE5C0:
    cmpwi r0, 0x0
    bne L_801DE5D0
    li r0, 0x0
    b L_801DE5D4
L_801DE5D0:
    li r0, 0x1
L_801DE5D4:
    cmpwi r0, 0x0
    bne L_801DE5E4
    li r3, 0x0
    blr
L_801DE5E4:
    lbz r0, 0xb3(r5)
    li r3, 0x1
    stw r0, 0x0(r4)
    blr
}

/* fn_801DE5F4: Stat accessor: state->0xb2.
 */
asm void fn_801DE5F4(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r4)
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DE61C
    cmpwi r0, -0x1
    bge L_801DE620
    b L_801DE61C
    b L_801DE620
L_801DE61C:
    li r6, 0x1
L_801DE620:
    cmpwi r6, 0x0
    bne L_801DE630
    li r0, 0x0
    b L_801DE660
L_801DE630:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DE648
    cmpwi r3, 0x6e
    blt L_801DE64C
L_801DE648:
    li r0, 0x1
L_801DE64C:
    cmpwi r0, 0x0
    bne L_801DE65C
    li r0, 0x0
    b L_801DE660
L_801DE65C:
    li r0, 0x1
L_801DE660:
    cmpwi r0, 0x0
    bne L_801DE670
    li r3, 0x0
    blr
L_801DE670:
    lbz r0, 0xb2(r5)
    li r3, 0x1
    stw r0, 0x0(r4)
    blr
}

/* fn_801DE680: Stat accessor: state->0xb1.
 */
asm void fn_801DE680(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r4)
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DE6A8
    cmpwi r0, -0x1
    bge L_801DE6AC
    b L_801DE6A8
    b L_801DE6AC
L_801DE6A8:
    li r6, 0x1
L_801DE6AC:
    cmpwi r6, 0x0
    bne L_801DE6BC
    li r0, 0x0
    b L_801DE6EC
L_801DE6BC:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DE6D4
    cmpwi r3, 0x6e
    blt L_801DE6D8
L_801DE6D4:
    li r0, 0x1
L_801DE6D8:
    cmpwi r0, 0x0
    bne L_801DE6E8
    li r0, 0x0
    b L_801DE6EC
L_801DE6E8:
    li r0, 0x1
L_801DE6EC:
    cmpwi r0, 0x0
    bne L_801DE6FC
    li r3, 0x0
    blr
L_801DE6FC:
    lbz r0, 0xb1(r5)
    li r3, 0x1
    stw r0, 0x0(r4)
    blr
}

/* fn_801DE70C: Stat accessor: state->0xb0.
 */
asm void fn_801DE70C(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r4)
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DE734
    cmpwi r0, -0x1
    bge L_801DE738
    b L_801DE734
    b L_801DE738
L_801DE734:
    li r6, 0x1
L_801DE738:
    cmpwi r6, 0x0
    bne L_801DE748
    li r0, 0x0
    b L_801DE778
L_801DE748:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DE760
    cmpwi r3, 0x6e
    blt L_801DE764
L_801DE760:
    li r0, 0x1
L_801DE764:
    cmpwi r0, 0x0
    bne L_801DE774
    li r0, 0x0
    b L_801DE778
L_801DE774:
    li r0, 0x1
L_801DE778:
    cmpwi r0, 0x0
    bne L_801DE788
    li r3, 0x0
    blr
L_801DE788:
    lbz r0, 0xb0(r5)
    li r3, 0x1
    stw r0, 0x0(r4)
    blr
}

/* fn_801DE798: Stat accessor: state->0x8c byte-swapped.
 */
asm void fn_801DE798(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r4)
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DE7C0
    cmpwi r0, -0x1
    bge L_801DE7C4
    b L_801DE7C0
    b L_801DE7C4
L_801DE7C0:
    li r6, 0x1
L_801DE7C4:
    cmpwi r6, 0x0
    bne L_801DE7D4
    li r0, 0x0
    b L_801DE804
L_801DE7D4:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DE7EC
    cmpwi r3, 0x6e
    blt L_801DE7F0
L_801DE7EC:
    li r0, 0x1
L_801DE7F0:
    cmpwi r0, 0x0
    bne L_801DE800
    li r0, 0x0
    b L_801DE804
L_801DE800:
    li r0, 0x1
L_801DE804:
    cmpwi r0, 0x0
    bne L_801DE814
    li r3, 0x0
    blr
L_801DE814:
    lwz r6, 0x8c(r5)
    li r3, 0x1
    rlwinm r0, r6, 8, 8, 15
    rlwimi r0, r6, 24, 0, 7
    rlwimi r0, r6, 24, 16, 23
    rlwimi r0, r6, 8, 24, 31
    stw r0, 0x0(r4)
    blr
}

/* fn_801DE834: Stat accessor: state->0x88, a byte-swapped s16.
 */
asm void fn_801DE834(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r4)
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DE85C
    cmpwi r0, -0x1
    bge L_801DE860
    b L_801DE85C
    b L_801DE860
L_801DE85C:
    li r6, 0x1
L_801DE860:
    cmpwi r6, 0x0
    bne L_801DE870
    li r0, 0x0
    b L_801DE8A0
L_801DE870:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DE888
    cmpwi r3, 0x6e
    blt L_801DE88C
L_801DE888:
    li r0, 0x1
L_801DE88C:
    cmpwi r0, 0x0
    bne L_801DE89C
    li r0, 0x0
    b L_801DE8A0
L_801DE89C:
    li r0, 0x1
L_801DE8A0:
    cmpwi r0, 0x0
    bne L_801DE8B0
    li r3, 0x0
    blr
L_801DE8B0:
    lha r5, 0x88(r5)
    li r3, 0x1
    extrwi r0, r5, 8, 16
    rlwimi r0, r5, 8, 16, 23
    clrlwi r0, r0, 16
    extsh r0, r0
    stw r0, 0x0(r4)
    blr
}

/* fn_801DE8D0: Stat accessor: state->0x84.
 */
asm void fn_801DE8D0(void) {
    nofralloc
    li r0, -0x1
    stw r0, 0x0(r4)
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DE8FC
    cmpwi r0, -0x1
    bge L_801DE8F4
    b L_801DE8FC
L_801DE8F4:
    li r0, 0x0
    b L_801DE900
L_801DE8FC:
    li r0, 0x1
L_801DE900:
    cmpwi r0, 0x0
    bne L_801DE910
    li r0, 0x0
    b L_801DE940
L_801DE910:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DE928
    cmpwi r3, 0x6e
    blt L_801DE92C
L_801DE928:
    li r0, 0x1
L_801DE92C:
    cmpwi r0, 0x0
    bne L_801DE93C
    li r0, 0x0
    b L_801DE940
L_801DE93C:
    li r0, 0x1
L_801DE940:
    cmpwi r0, 0x0
    bne L_801DE950
    li r3, 0x0
    blr
L_801DE950:
    lbz r0, 0x84(r5)
    li r3, 0x1
    stw r0, 0x0(r4)
    blr
}

/* fn_801DE960: Stat accessor: state->0x80 byte-swapped.
 */
asm void fn_801DE960(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r4)
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DE988
    cmpwi r0, -0x1
    bge L_801DE98C
    b L_801DE988
    b L_801DE98C
L_801DE988:
    li r6, 0x1
L_801DE98C:
    cmpwi r6, 0x0
    bne L_801DE99C
    li r0, 0x0
    b L_801DE9CC
L_801DE99C:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DE9B4
    cmpwi r3, 0x6e
    blt L_801DE9B8
L_801DE9B4:
    li r0, 0x1
L_801DE9B8:
    cmpwi r0, 0x0
    bne L_801DE9C8
    li r0, 0x0
    b L_801DE9CC
L_801DE9C8:
    li r0, 0x1
L_801DE9CC:
    cmpwi r0, 0x0
    bne L_801DE9DC
    li r3, 0x0
    blr
L_801DE9DC:
    lwz r6, 0x80(r5)
    li r3, 0x1
    rlwinm r0, r6, 8, 8, 15
    rlwimi r0, r6, 24, 0, 7
    rlwimi r0, r6, 24, 16, 23
    rlwimi r0, r6, 8, 24, 31
    stw r0, 0x0(r4)
    blr
}

/* fn_801DE9FC: Version readout.  Copies 0x20 bytes of state->0x60 into a stack buffer,
 * looks the buffer up against 'Ver.' with fn_801FA628, parses two 'N.M'
 * version fields and returns the one with the larger N*100+M.
 */
asm void fn_801DE9FC(void) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r26, 0x38(r1)
    mr r26, r4
    li r4, 0x0
    mr r27, r5
    stw r4, 0x0(r26)
    stw r4, 0x0(r5)
    lwz r28, 0x4(r3)
    stb r4, 0x8(r1)
    addi r29, r28, 0x60
    lwz r0, 0x0(r3)
    cmpwi r0, 0x2
    bge L_801DEA48
    cmpwi r0, -0x1
    bge L_801DEA4C
    b L_801DEA48
    b L_801DEA4C
L_801DEA48:
    li r4, 0x1
L_801DEA4C:
    cmpwi r4, 0x0
    bne L_801DEA5C
    li r0, 0x0
    b L_801DEA80
L_801DEA5C:
    addi r3, r1, 0x8
    li r4, 0x0
    li r5, 0x21
    bl memset
    mr r4, r29
    addi r3, r1, 0x8
    li r5, 0x20
    bl memcpy
    li r0, 0x1
L_801DEA80:
    cmpwi r0, 0x0
    bne L_801DEA90
    li r3, 0x0
    b L_801DEBBC
L_801DEA90:
    lis r3, lbl_8021A994@ha
    lbz r29, 0x38(r28)
    addi r4, r3, lbl_8021A994@l
    lbz r28, 0x39(r28)
    addi r3, r1, 0x8
    bl fn_801FA628
    cmplwi r3, 0x0
    bne L_801DEAB8
    li r0, 0x0
    b L_801DEB7C
L_801DEAB8:
    addi r5, r3, 0x4
    li r3, 0x0
L_801DEAC0:
    lbz r4, 0x0(r5)
    extsb r4, r4
    cmpwi r4, 0x2e
    beq L_801DEB14
    cmpwi r4, 0x20
    beq L_801DEB14
    cmpwi r4, 0x0
    beq L_801DEB14
    cmpwi r4, 0x30
    li r0, 0x0
    blt L_801DEAF8
    cmpwi r4, 0x39
    bgt L_801DEAF8
    li r0, 0x1
L_801DEAF8:
    cmpwi r0, 0x0
    beq L_801DEB14
    mulli r0, r3, 0xa
    addi r5, r5, 0x1
    add r3, r4, r0
    subi r3, r3, 0x30
    b L_801DEAC0
L_801DEB14:
    mr r31, r3
    addi r5, r5, 0x1
    li r3, 0x0
L_801DEB20:
    lbz r4, 0x0(r5)
    extsb r4, r4
    cmpwi r4, 0x2e
    beq L_801DEB74
    cmpwi r4, 0x20
    beq L_801DEB74
    cmpwi r4, 0x0
    beq L_801DEB74
    cmpwi r4, 0x30
    li r0, 0x0
    blt L_801DEB58
    cmpwi r4, 0x39
    bgt L_801DEB58
    li r0, 0x1
L_801DEB58:
    cmpwi r0, 0x0
    beq L_801DEB74
    mulli r0, r3, 0xa
    addi r5, r5, 0x1
    add r3, r4, r0
    subi r3, r3, 0x30
    b L_801DEB20
L_801DEB74:
    mr r30, r3
    li r0, 0x1
L_801DEB7C:
    cmpwi r0, 0x0
    bne L_801DEB8C
    li r3, 0x0
    b L_801DEBBC
L_801DEB8C:
    mulli r3, r29, 0x64
    mulli r0, r31, 0x64
    add r3, r28, r3
    add r0, r30, r0
    cmpw r3, r0
    blt L_801DEBB0
    stw r29, 0x0(r26)
    stw r28, 0x0(r27)
    b L_801DEBB8
L_801DEBB0:
    stw r31, 0x0(r26)
    stw r30, 0x0(r27)
L_801DEBB8:
    li r3, 0x1
L_801DEBBC:
    lmw r26, 0x38(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

/* fn_801DEBD0: Stat accessor, two bodies.  The id is normalised to the 0xc0/0xbd/0xe0
 * class first; for the 0xc0 and 0xe0 classes the entry with that key is
 * looked up and *out receives entry->0x20 reduced to 0/1.
 */
asm void fn_801DEBD0(void) {
    nofralloc
    lwz r0, 0xc(r3)
    cmpwi r0, 0x6e
    bge L_801DEBE4
    li r3, 0x0
    blr
L_801DEBE4:
    clrlwi r0, r4, 24
    cmplwi r0, 0xc0
    blt L_801DEC00
    cmplwi r0, 0xdf
    bgt L_801DEC00
    li r4, 0xc0
    b L_801DEC34
L_801DEC00:
    cmplwi r0, 0xe0
    blt L_801DEC18
    cmplwi r0, 0xef
    bgt L_801DEC18
    li r4, 0xe0
    b L_801DEC34
L_801DEC18:
    cmplwi r0, 0xbd
    beq L_801DEC28
    cmplwi r0, 0xbf
    bne L_801DEC30
L_801DEC28:
    li r4, 0xbd
    b L_801DEC34
L_801DEC30:
    li r4, 0x0
L_801DEC34:
    cmpwi r4, 0xe0
    beq L_801DEDAC
    bge L_801DEF0C
    cmpwi r4, 0xc0
    beq L_801DEC4C
    b L_801DEF0C
L_801DEC4C:
    lwz r4, 0x0(r3)
    lwz r8, 0x4(r3)
    cmpwi r4, 0x2
    bge L_801DEC70
    cmpwi r4, -0x1
    bge L_801DEC68
    b L_801DEC70
L_801DEC68:
    li r4, 0x0
    b L_801DEC74
L_801DEC70:
    li r4, 0x1
L_801DEC74:
    cmpwi r4, 0x0
    bne L_801DEC84
    li r3, 0x0
    b L_801DECB4
L_801DEC84:
    lwz r4, 0xc(r3)
    li r3, 0x0
    cmpwi r4, 0x6b
    beq L_801DEC9C
    cmpwi r4, 0x6e
    blt L_801DECA0
L_801DEC9C:
    li r3, 0x1
L_801DECA0:
    cmpwi r3, 0x0
    bne L_801DECB0
    li r3, 0x0
    b L_801DECB4
L_801DECB0:
    li r3, 0x1
L_801DECB4:
    cmpwi r3, 0x0
    bne L_801DECC4
    li r4, 0x0
    b L_801DED10
L_801DECC4:
    li r4, 0x0
    li r3, 0xd
    mr r7, r4
    mtctr r3
L_801DECD4:
    addi r6, r8, 0x180
    lbz r3, 0x198(r8)
    cmplw r3, r0
    bne L_801DECEC
    mr r4, r6
    b L_801DED10
L_801DECEC:
    addi r6, r8, 0x1c0
    lbz r3, 0x1d8(r8)
    cmplw r3, r0
    bne L_801DED04
    mr r4, r6
    b L_801DED10
L_801DED04:
    addi r8, r8, 0x80
    addi r7, r7, 0x1
    bdnz L_801DECD4
L_801DED10:
    cmplwi r4, 0x0
    bne L_801DED20
    li r3, 0x0
    blr
L_801DED20:
    cmplwi r0, 0xc0
    blt L_801DED38
    cmplwi r0, 0xdf
    bgt L_801DED38
    li r0, 0xc0
    b L_801DED6C
L_801DED38:
    cmplwi r0, 0xe0
    blt L_801DED50
    cmplwi r0, 0xef
    bgt L_801DED50
    li r0, 0xe0
    b L_801DED6C
L_801DED50:
    cmplwi r0, 0xbd
    beq L_801DED60
    cmplwi r0, 0xbf
    bne L_801DED68
L_801DED60:
    li r0, 0xbd
    b L_801DED6C
L_801DED68:
    li r0, 0x0
L_801DED6C:
    cmplwi r0, 0xc0
    beq L_801DED7C
    li r0, 0x0
    b L_801DEDA4
L_801DED7C:
    lbz r0, 0x20(r4)
    cmplwi r0, 0x1
    ble L_801DED90
    li r0, 0x0
    b L_801DEDA4
L_801DED90:
    cmplwi r0, 0x0
    bne L_801DEDA0
    li r0, 0x0
    b L_801DEDA4
L_801DEDA0:
    li r0, 0x1
L_801DEDA4:
    stw r0, 0x0(r5)
    b L_801DEF14
L_801DEDAC:
    lwz r4, 0x0(r3)
    lwz r8, 0x4(r3)
    cmpwi r4, 0x2
    bge L_801DEDD0
    cmpwi r4, -0x1
    bge L_801DEDC8
    b L_801DEDD0
L_801DEDC8:
    li r4, 0x0
    b L_801DEDD4
L_801DEDD0:
    li r4, 0x1
L_801DEDD4:
    cmpwi r4, 0x0
    bne L_801DEDE4
    li r3, 0x0
    b L_801DEE14
L_801DEDE4:
    lwz r4, 0xc(r3)
    li r3, 0x0
    cmpwi r4, 0x6b
    beq L_801DEDFC
    cmpwi r4, 0x6e
    blt L_801DEE00
L_801DEDFC:
    li r3, 0x1
L_801DEE00:
    cmpwi r3, 0x0
    bne L_801DEE10
    li r3, 0x0
    b L_801DEE14
L_801DEE10:
    li r3, 0x1
L_801DEE14:
    cmpwi r3, 0x0
    bne L_801DEE24
    li r4, 0x0
    b L_801DEE70
L_801DEE24:
    li r4, 0x0
    li r3, 0xd
    mr r7, r4
    mtctr r3
L_801DEE34:
    addi r6, r8, 0x180
    lbz r3, 0x198(r8)
    cmplw r3, r0
    bne L_801DEE4C
    mr r4, r6
    b L_801DEE70
L_801DEE4C:
    addi r6, r8, 0x1c0
    lbz r3, 0x1d8(r8)
    cmplw r3, r0
    bne L_801DEE64
    mr r4, r6
    b L_801DEE70
L_801DEE64:
    addi r8, r8, 0x80
    addi r7, r7, 0x1
    bdnz L_801DEE34
L_801DEE70:
    cmplwi r4, 0x0
    bne L_801DEE80
    li r3, 0x0
    blr
L_801DEE80:
    cmplwi r0, 0xc0
    blt L_801DEE98
    cmplwi r0, 0xdf
    bgt L_801DEE98
    li r0, 0xc0
    b L_801DEECC
L_801DEE98:
    cmplwi r0, 0xe0
    blt L_801DEEB0
    cmplwi r0, 0xef
    bgt L_801DEEB0
    li r0, 0xe0
    b L_801DEECC
L_801DEEB0:
    cmplwi r0, 0xbd
    beq L_801DEEC0
    cmplwi r0, 0xbf
    bne L_801DEEC8
L_801DEEC0:
    li r0, 0xbd
    b L_801DEECC
L_801DEEC8:
    li r0, 0x0
L_801DEECC:
    cmplwi r0, 0xe0
    beq L_801DEEDC
    li r0, 0x0
    b L_801DEF04
L_801DEEDC:
    lbz r0, 0x20(r4)
    cmplwi r0, 0x1
    ble L_801DEEF0
    li r0, 0x0
    b L_801DEF04
L_801DEEF0:
    cmplwi r0, 0x0
    bne L_801DEF00
    li r0, 0x0
    b L_801DEF04
L_801DEF00:
    li r0, 0x1
L_801DEF04:
    stw r0, 0x0(r5)
    b L_801DEF14
L_801DEF0C:
    li r3, 0x0
    blr
L_801DEF14:
    li r3, 0x1
    blr
}

/* fn_801DEF1C: Stat accessor: *out receives 1 when the entry was found, else 0.
 */
asm void fn_801DEF1C(void) {
    nofralloc
    li r6, 0x0
    stw r6, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r7, 0x4(r3)
    cmpwi r0, 0x2
    bge L_801DEF44
    cmpwi r0, -0x1
    bge L_801DEF48
    b L_801DEF44
    b L_801DEF48
L_801DEF44:
    li r6, 0x1
L_801DEF48:
    cmpwi r6, 0x0
    bne L_801DEF58
    li r0, 0x0
    b L_801DEF88
L_801DEF58:
    lwz r3, 0xc(r3)
    li r0, 0x0
    cmpwi r3, 0x6b
    beq L_801DEF70
    cmpwi r3, 0x6e
    blt L_801DEF74
L_801DEF70:
    li r0, 0x1
L_801DEF74:
    cmpwi r0, 0x0
    bne L_801DEF84
    li r0, 0x0
    b L_801DEF88
L_801DEF84:
    li r0, 0x1
L_801DEF88:
    cmpwi r0, 0x0
    bne L_801DEF98
    li r3, 0x0
    blr
L_801DEF98:
    li r3, 0x0
    li r0, 0xd
    mr r6, r3
    clrlwi r8, r4, 24
    mtctr r0
L_801DEFAC:
    addi r4, r7, 0x180
    lbz r0, 0x198(r7)
    cmplw r0, r8
    bne L_801DEFC4
    mr r3, r4
    b L_801DEFE8
L_801DEFC4:
    addi r4, r7, 0x1c0
    lbz r0, 0x1d8(r7)
    cmplw r0, r8
    bne L_801DEFDC
    mr r3, r4
    b L_801DEFE8
L_801DEFDC:
    addi r7, r7, 0x80
    addi r6, r6, 0x1
    bdnz L_801DEFAC
L_801DEFE8:
    cmplwi r3, 0x0
    beq L_801DEFFC
    li r0, 0x1
    stw r0, 0x0(r5)
    b L_801DF004
L_801DEFFC:
    li r0, 0x0
    stw r0, 0x0(r5)
L_801DF004:
    li r3, 0x1
    blr
}

/* fn_801DF00C: SofdecStream version registration.  Parses the 'N.M' version string in
 * state->0x60, stores N*100+M into state->0x0c and writes 1 to *out.
 */
asm void fn_801DF00C(void) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    li r0, 0x0
    stmw r24, 0x30(r1)
    mr r24, r3
    mr r25, r4
    stw r0, 0x0(r4)
    lwz r0, 0x0(r3)
    lwz r3, 0x4(r3)
    cntlzw r0, r0
    srwi r0, r0, 5
    addi r3, r3, 0x20
    cmpwi r0, 0x1
    bne L_801DF050
    li r3, 0x0
    b L_801DF264
L_801DF050:
    lwz r0, 0x8(r24)
    cmplwi r0, 0x800
    bge L_801DF06C
    li r0, -0x1
    li r3, 0x0
    stw r0, 0x0(r24)
    b L_801DF264
L_801DF06C:
    lis r4, lbl_8021A99C@ha
    li r5, 0x18
    addi r4, r4, lbl_8021A99C@l
    bl fn_801F6ED0
    cmpwi r3, 0x0
    beq L_801DF094
    li r0, -0x1
    li r3, 0x0
    stw r0, 0x0(r24)
    b L_801DF264
L_801DF094:
    li r0, 0x2
    li r3, 0x0
    stw r0, 0x0(r24)
    li r27, 0x0
    li r26, 0x0
    lwz r31, 0x4(r24)
    stb r3, 0x8(r1)
    addi r30, r31, 0x60
    lwz r0, 0x0(r24)
    cmpwi r0, 0x2
    bge L_801DF0D0
    cmpwi r0, -0x1
    bge L_801DF0D4
    b L_801DF0D0
    b L_801DF0D4
L_801DF0D0:
    li r3, 0x1
L_801DF0D4:
    cmpwi r3, 0x0
    bne L_801DF0E4
    li r0, 0x0
    b L_801DF108
L_801DF0E4:
    addi r3, r1, 0x8
    li r4, 0x0
    li r5, 0x21
    bl memset
    mr r4, r30
    addi r3, r1, 0x8
    li r5, 0x20
    bl memcpy
    li r0, 0x1
L_801DF108:
    cmpwi r0, 0x0
    bne L_801DF118
    li r0, 0x0
    b L_801DF23C
L_801DF118:
    lis r3, lbl_8021A994@ha
    lbz r30, 0x38(r31)
    addi r4, r3, lbl_8021A994@l
    lbz r31, 0x39(r31)
    addi r3, r1, 0x8
    bl fn_801FA628
    cmplwi r3, 0x0
    bne L_801DF140
    li r0, 0x0
    b L_801DF1FC
L_801DF140:
    addi r4, r3, 0x4
    li r29, 0x0
L_801DF148:
    lbz r3, 0x0(r4)
    extsb r3, r3
    cmpwi r3, 0x2e
    beq L_801DF19C
    cmpwi r3, 0x20
    beq L_801DF19C
    cmpwi r3, 0x0
    beq L_801DF19C
    cmpwi r3, 0x30
    li r0, 0x0
    blt L_801DF180
    cmpwi r3, 0x39
    bgt L_801DF180
    li r0, 0x1
L_801DF180:
    cmpwi r0, 0x0
    beq L_801DF19C
    mulli r0, r29, 0xa
    addi r4, r4, 0x1
    add r29, r3, r0
    subi r29, r29, 0x30
    b L_801DF148
L_801DF19C:
    addi r4, r4, 0x1
    li r28, 0x0
L_801DF1A4:
    lbz r3, 0x0(r4)
    extsb r3, r3
    cmpwi r3, 0x2e
    beq L_801DF1F8
    cmpwi r3, 0x20
    beq L_801DF1F8
    cmpwi r3, 0x0
    beq L_801DF1F8
    cmpwi r3, 0x30
    li r0, 0x0
    blt L_801DF1DC
    cmpwi r3, 0x39
    bgt L_801DF1DC
    li r0, 0x1
L_801DF1DC:
    cmpwi r0, 0x0
    beq L_801DF1F8
    mulli r0, r28, 0xa
    addi r4, r4, 0x1
    add r28, r3, r0
    subi r28, r28, 0x30
    b L_801DF1A4
L_801DF1F8:
    li r0, 0x1
L_801DF1FC:
    cmpwi r0, 0x0
    bne L_801DF20C
    li r0, 0x0
    b L_801DF23C
L_801DF20C:
    mulli r3, r30, 0x64
    mulli r0, r29, 0x64
    add r3, r31, r3
    add r0, r28, r0
    cmpw r3, r0
    blt L_801DF230
    mr r27, r30
    mr r26, r31
    b L_801DF238
L_801DF230:
    mr r27, r29
    mr r26, r28
L_801DF238:
    li r0, 0x1
L_801DF23C:
    cmpwi r0, 0x0
    bne L_801DF24C
    li r3, 0x0
    b L_801DF264
L_801DF24C:
    mulli r4, r27, 0x64
    li r0, 0x1
    li r3, 0x1
    add r4, r26, r4
    stw r4, 0xc(r24)
    stw r0, 0x0(r25)
L_801DF264:
    lmw r24, 0x30(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}
