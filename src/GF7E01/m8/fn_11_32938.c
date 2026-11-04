#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_80386450[];
extern void fn_11_35784(void);
extern void fn_11_3D8F8(void);
extern void fn_11_3D9D8(void);
extern void fn_11_3DC0C(void);
extern void fn_11_3DE30(void);
extern void fn_11_3E5E8(void);
extern void fn_11_3F5FC(void);

asm void fn_11_32938(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr r25, r3
    mr r27, r6
    mr r26, r4
    mr r28, r7
    mr r29, r8
    mr r30, r10
    lbz r0, 0x4(r6)
    rlwinm. r3, r0, 0, 29, 29
    bne L_00032A0C
    rlwinm. r3, r0, 0, 26, 26
    beq L_000329B4
    lbz r6, 0x11(r25)
    extsb. r3, r6
    beq L_00032A0C
    lbz r4, 0xa(r27)
    extsb r3, r6
    lha r7, 0x2(r27)
    extsb r4, r4
    lha r6, 0x0(r27)
    add r4, r4, r7
    add r4, r6, r4
    cmpw r4, r3
    blt L_00032A0C
    ori r0, r0, 0x4
    li r3, -0x1
    stb r0, 0x4(r27)
    b L_00032A10
    L_000329B4:
    lbz r6, 0x11(r25)
    extsb. r3, r6
    beq L_000329EC
    lbz r4, 0xa(r27)
    extsb r3, r6
    lha r6, 0x0(r27)
    extsb r4, r4
    add r4, r6, r4
    cmpw r4, r3
    blt L_00032A0C
    ori r0, r0, 0x4
    li r3, -0x1
    stb r0, 0x4(r27)
    b L_00032A10
    L_000329EC:
    lbz r0, 0xa(r27)
    lha r3, 0x0(r27)
    extsb r0, r0
    add r0, r3, r0
    cmpwi r0, 0x1
    bne L_00032A0C
    li r3, -0x1
    b L_00032A10
    L_00032A0C:
    li r3, 0x0
    L_00032A10:
    cmpwi r3, 0x0
    bge L_00032A20
    li r3, 0x0
    b L_00033574
    L_00032A20:
    stb r29, 0xe(r5)
    stb r29, 0x7(r27)
    lha r0, 0x6(r25)
    cmpwi r0, 0x3
    beq L_00032FEC
    bge L_00032A50
    cmpwi r0, 0x1
    beq L_00032C54
    bge L_00032E44
    cmpwi r0, 0x0
    bge L_00032A64
    b L_000334E0
    L_00032A50:
    cmpwi r0, 0x7
    bge L_000334E0
    cmpwi r0, 0x5
    bge L_0003333C
    b L_00033194
    L_00032A64:
    mr r3, r9
    mr r4, r5
    mr r5, r25
    mr r6, r26
    bl fn_11_3F5FC
    mr. r31, r3
    beq L_000334E0
    cmpwi r30, 0x0
    beq L_00032AA4
    mr r3, r26
    mr r4, r29
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    bl fn_11_35784
    b L_00032ABC
    L_00032AA4:
    mr r3, r26
    mr r4, r29
    li r5, 0x5
    li r6, 0x1
    li r7, 0x0
    bl fn_11_35784
    L_00032ABC:
    cmpwi r28, 0x0
    beq L_00032AD0
    lbz r0, 0x4(r27)
    ori r0, r0, 0x20
    stb r0, 0x4(r27)
    L_00032AD0:
    lha r0, 0x6(r25)
    cmpwi r0, 0x1
    bgt L_00032BF0
    lha r0, 0x4(r25)
    cmpwi r0, 0x1f
    bgt L_00032B10
    cmpwi r0, 0x7
    bne L_00032AF8
    li r0, 0x0
    b L_00032BA8
    L_00032AF8:
    cmpwi r0, 0x0
    beq L_00032B08
    li r0, 0x1
    b L_00032BA8
    L_00032B08:
    li r0, 0x0
    b L_00032BA8
    L_00032B10:
    cmpwi r0, 0x73
    bge L_00032B6C
    cmpwi r0, 0x58
    beq L_00032BA4
    bge L_00032B44
    cmpwi r0, 0x4b
    bge L_00032B38
    cmpwi r0, 0x47
    bge L_00032B9C
    b L_00032BA4
    L_00032B38:
    cmpwi r0, 0x55
    bge L_00032B9C
    b L_00032BA4
    L_00032B44:
    cmpwi r0, 0x6e
    bge L_00032B60
    cmpwi r0, 0x6c
    bge L_00032B9C
    cmpwi r0, 0x5d
    bge L_00032BA4
    b L_00032B9C
    L_00032B60:
    cmpwi r0, 0x70
    bge L_00032B9C
    b L_00032BA4
    L_00032B6C:
    cmpwi r0, 0x101
    beq L_00032B9C
    bge L_00032B90
    cmpwi r0, 0xe1
    beq L_00032B9C
    bge L_00032BA4
    cmpwi r0, 0x7c
    beq L_00032B9C
    b L_00032BA4
    L_00032B90:
    cmpwi r0, 0x104
    beq L_00032B9C
    b L_00032BA4
    L_00032B9C:
    li r0, 0x1
    b L_00032BA8
    L_00032BA4:
    li r0, 0x0
    L_00032BA8:
    cmpwi r0, 0x0
    beq L_00032BBC
    lbz r0, 0x4(r27)
    ori r0, r0, 0x10
    stb r0, 0x4(r27)
    L_00032BBC:
    lha r0, 0x4(r25)
    cmpwi r0, 0x0
    bne L_00032BD4
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    L_00032BD4:
    lha r0, 0x4(r25)
    cmpwi r0, 0x10
    bne L_00032BFC
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    b L_00032BFC
    L_00032BF0:
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    L_00032BFC:
    lis r3, lbl_80386450@ha
    lwz r4, lbl_80386450@l(r3)
    cmplwi r4, 0x0
    beq L_000334E0
    lha r3, 0x4(r25)
    extsh. r0, r3
    ble L_00032C3C
    cmpwi r3, 0x120
    bge L_00032C3C
    add r4, r4, r3
    lbz r3, 0x370(r4)
    cmplwi r3, 0xff
    bge L_000334E0
    addi r0, r3, 0x1
    stb r0, 0x370(r4)
    b L_000334E0
    L_00032C3C:
    lbz r3, 0x370(r4)
    cmplwi r3, 0xff
    bge L_000334E0
    addi r0, r3, 0x1
    stb r0, 0x370(r4)
    b L_000334E0
    L_00032C54:
    mr r3, r9
    mr r4, r5
    mr r5, r25
    mr r6, r26
    bl fn_11_3E5E8
    mr. r31, r3
    beq L_000334E0
    cmpwi r30, 0x0
    beq L_00032C94
    mr r3, r26
    mr r4, r29
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    bl fn_11_35784
    b L_00032CAC
    L_00032C94:
    mr r3, r26
    mr r4, r29
    li r5, 0x5
    li r6, 0x1
    li r7, 0x0
    bl fn_11_35784
    L_00032CAC:
    cmpwi r28, 0x0
    beq L_00032CC0
    lbz r0, 0x4(r27)
    ori r0, r0, 0x20
    stb r0, 0x4(r27)
    L_00032CC0:
    lha r0, 0x6(r25)
    cmpwi r0, 0x1
    bgt L_00032DE0
    lha r0, 0x4(r25)
    cmpwi r0, 0x1f
    bgt L_00032D00
    cmpwi r0, 0x7
    bne L_00032CE8
    li r0, 0x0
    b L_00032D98
    L_00032CE8:
    cmpwi r0, 0x0
    beq L_00032CF8
    li r0, 0x1
    b L_00032D98
    L_00032CF8:
    li r0, 0x0
    b L_00032D98
    L_00032D00:
    cmpwi r0, 0x73
    bge L_00032D5C
    cmpwi r0, 0x58
    beq L_00032D94
    bge L_00032D34
    cmpwi r0, 0x4b
    bge L_00032D28
    cmpwi r0, 0x47
    bge L_00032D8C
    b L_00032D94
    L_00032D28:
    cmpwi r0, 0x55
    bge L_00032D8C
    b L_00032D94
    L_00032D34:
    cmpwi r0, 0x6e
    bge L_00032D50
    cmpwi r0, 0x6c
    bge L_00032D8C
    cmpwi r0, 0x5d
    bge L_00032D94
    b L_00032D8C
    L_00032D50:
    cmpwi r0, 0x70
    bge L_00032D8C
    b L_00032D94
    L_00032D5C:
    cmpwi r0, 0x101
    beq L_00032D8C
    bge L_00032D80
    cmpwi r0, 0xe1
    beq L_00032D8C
    bge L_00032D94
    cmpwi r0, 0x7c
    beq L_00032D8C
    b L_00032D94
    L_00032D80:
    cmpwi r0, 0x104
    beq L_00032D8C
    b L_00032D94
    L_00032D8C:
    li r0, 0x1
    b L_00032D98
    L_00032D94:
    li r0, 0x0
    L_00032D98:
    cmpwi r0, 0x0
    beq L_00032DAC
    lbz r0, 0x4(r27)
    ori r0, r0, 0x10
    stb r0, 0x4(r27)
    L_00032DAC:
    lha r0, 0x4(r25)
    cmpwi r0, 0x0
    bne L_00032DC4
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    L_00032DC4:
    lha r0, 0x4(r25)
    cmpwi r0, 0x10
    bne L_00032DEC
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    b L_00032DEC
    L_00032DE0:
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    L_00032DEC:
    lis r3, lbl_80386450@ha
    lwz r4, lbl_80386450@l(r3)
    cmplwi r4, 0x0
    beq L_000334E0
    lha r3, 0x4(r25)
    extsh. r0, r3
    ble L_00032E2C
    cmpwi r3, 0x120
    bge L_00032E2C
    add r4, r4, r3
    lbz r3, 0x370(r4)
    cmplwi r3, 0xff
    bge L_000334E0
    addi r0, r3, 0x1
    stb r0, 0x370(r4)
    b L_000334E0
    L_00032E2C:
    lbz r3, 0x370(r4)
    cmplwi r3, 0xff
    bge L_000334E0
    addi r0, r3, 0x1
    stb r0, 0x370(r4)
    b L_000334E0
    L_00032E44:
    mr r3, r9
    mr r4, r5
    mr r5, r25
    mr r6, r26
    bl fn_11_3DE30
    mr. r31, r3
    beq L_000334E0
    cmpwi r30, 0x0
    beq L_00032E84
    mr r3, r26
    mr r4, r29
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    bl fn_11_35784
    b L_00032E9C
    L_00032E84:
    mr r3, r26
    mr r4, r29
    li r5, 0x5
    li r6, 0x1
    li r7, 0x0
    bl fn_11_35784
    L_00032E9C:
    cmpwi r28, 0x0
    beq L_00032EB0
    lbz r0, 0x4(r27)
    ori r0, r0, 0x20
    stb r0, 0x4(r27)
    L_00032EB0:
    lha r0, 0x6(r25)
    cmpwi r0, 0x1
    bgt L_00032FD0
    lha r0, 0x4(r25)
    cmpwi r0, 0x1f
    bgt L_00032EF0
    cmpwi r0, 0x7
    bne L_00032ED8
    li r0, 0x0
    b L_00032F88
    L_00032ED8:
    cmpwi r0, 0x0
    beq L_00032EE8
    li r0, 0x1
    b L_00032F88
    L_00032EE8:
    li r0, 0x0
    b L_00032F88
    L_00032EF0:
    cmpwi r0, 0x73
    bge L_00032F4C
    cmpwi r0, 0x58
    beq L_00032F84
    bge L_00032F24
    cmpwi r0, 0x4b
    bge L_00032F18
    cmpwi r0, 0x47
    bge L_00032F7C
    b L_00032F84
    L_00032F18:
    cmpwi r0, 0x55
    bge L_00032F7C
    b L_00032F84
    L_00032F24:
    cmpwi r0, 0x6e
    bge L_00032F40
    cmpwi r0, 0x6c
    bge L_00032F7C
    cmpwi r0, 0x5d
    bge L_00032F84
    b L_00032F7C
    L_00032F40:
    cmpwi r0, 0x70
    bge L_00032F7C
    b L_00032F84
    L_00032F4C:
    cmpwi r0, 0x101
    beq L_00032F7C
    bge L_00032F70
    cmpwi r0, 0xe1
    beq L_00032F7C
    bge L_00032F84
    cmpwi r0, 0x7c
    beq L_00032F7C
    b L_00032F84
    L_00032F70:
    cmpwi r0, 0x104
    beq L_00032F7C
    b L_00032F84
    L_00032F7C:
    li r0, 0x1
    b L_00032F88
    L_00032F84:
    li r0, 0x0
    L_00032F88:
    cmpwi r0, 0x0
    beq L_00032F9C
    lbz r0, 0x4(r27)
    ori r0, r0, 0x10
    stb r0, 0x4(r27)
    L_00032F9C:
    lha r0, 0x4(r25)
    cmpwi r0, 0x0
    bne L_00032FB4
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    L_00032FB4:
    lha r0, 0x4(r25)
    cmpwi r0, 0x10
    bne L_00032FDC
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    b L_00032FDC
    L_00032FD0:
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    L_00032FDC:
    lbz r0, 0x4(r27)
    ori r0, r0, 0x42
    stb r0, 0x4(r27)
    b L_000334E0
    L_00032FEC:
    mr r3, r9
    mr r4, r5
    mr r5, r25
    mr r6, r26
    bl fn_11_3DC0C
    mr. r31, r3
    beq L_000334E0
    cmpwi r30, 0x0
    beq L_0003302C
    mr r3, r26
    mr r4, r29
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    bl fn_11_35784
    b L_00033044
    L_0003302C:
    mr r3, r26
    mr r4, r29
    li r5, 0x5
    li r6, 0x1
    li r7, 0x0
    bl fn_11_35784
    L_00033044:
    cmpwi r28, 0x0
    beq L_00033058
    lbz r0, 0x4(r27)
    ori r0, r0, 0x20
    stb r0, 0x4(r27)
    L_00033058:
    lha r0, 0x6(r25)
    cmpwi r0, 0x1
    bgt L_00033178
    lha r0, 0x4(r25)
    cmpwi r0, 0x1f
    bgt L_00033098
    cmpwi r0, 0x7
    bne L_00033080
    li r0, 0x0
    b L_00033130
    L_00033080:
    cmpwi r0, 0x0
    beq L_00033090
    li r0, 0x1
    b L_00033130
    L_00033090:
    li r0, 0x0
    b L_00033130
    L_00033098:
    cmpwi r0, 0x73
    bge L_000330F4
    cmpwi r0, 0x58
    beq L_0003312C
    bge L_000330CC
    cmpwi r0, 0x4b
    bge L_000330C0
    cmpwi r0, 0x47
    bge L_00033124
    b L_0003312C
    L_000330C0:
    cmpwi r0, 0x55
    bge L_00033124
    b L_0003312C
    L_000330CC:
    cmpwi r0, 0x6e
    bge L_000330E8
    cmpwi r0, 0x6c
    bge L_00033124
    cmpwi r0, 0x5d
    bge L_0003312C
    b L_00033124
    L_000330E8:
    cmpwi r0, 0x70
    bge L_00033124
    b L_0003312C
    L_000330F4:
    cmpwi r0, 0x101
    beq L_00033124
    bge L_00033118
    cmpwi r0, 0xe1
    beq L_00033124
    bge L_0003312C
    cmpwi r0, 0x7c
    beq L_00033124
    b L_0003312C
    L_00033118:
    cmpwi r0, 0x104
    beq L_00033124
    b L_0003312C
    L_00033124:
    li r0, 0x1
    b L_00033130
    L_0003312C:
    li r0, 0x0
    L_00033130:
    cmpwi r0, 0x0
    beq L_00033144
    lbz r0, 0x4(r27)
    ori r0, r0, 0x10
    stb r0, 0x4(r27)
    L_00033144:
    lha r0, 0x4(r25)
    cmpwi r0, 0x0
    bne L_0003315C
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    L_0003315C:
    lha r0, 0x4(r25)
    cmpwi r0, 0x10
    bne L_00033184
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    b L_00033184
    L_00033178:
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    L_00033184:
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    b L_000334E0
    L_00033194:
    mr r3, r9
    mr r4, r5
    mr r5, r25
    mr r6, r26
    bl fn_11_3D9D8
    mr. r31, r3
    beq L_000334E0
    cmpwi r30, 0x0
    beq L_000331D4
    mr r3, r26
    mr r4, r29
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    bl fn_11_35784
    b L_000331EC
    L_000331D4:
    mr r3, r26
    mr r4, r29
    li r5, 0x5
    li r6, 0x1
    li r7, 0x0
    bl fn_11_35784
    L_000331EC:
    cmpwi r28, 0x0
    beq L_00033200
    lbz r0, 0x4(r27)
    ori r0, r0, 0x20
    stb r0, 0x4(r27)
    L_00033200:
    lha r0, 0x6(r25)
    cmpwi r0, 0x1
    bgt L_00033320
    lha r0, 0x4(r25)
    cmpwi r0, 0x1f
    bgt L_00033240
    cmpwi r0, 0x7
    bne L_00033228
    li r0, 0x0
    b L_000332D8
    L_00033228:
    cmpwi r0, 0x0
    beq L_00033238
    li r0, 0x1
    b L_000332D8
    L_00033238:
    li r0, 0x0
    b L_000332D8
    L_00033240:
    cmpwi r0, 0x73
    bge L_0003329C
    cmpwi r0, 0x58
    beq L_000332D4
    bge L_00033274
    cmpwi r0, 0x4b
    bge L_00033268
    cmpwi r0, 0x47
    bge L_000332CC
    b L_000332D4
    L_00033268:
    cmpwi r0, 0x55
    bge L_000332CC
    b L_000332D4
    L_00033274:
    cmpwi r0, 0x6e
    bge L_00033290
    cmpwi r0, 0x6c
    bge L_000332CC
    cmpwi r0, 0x5d
    bge L_000332D4
    b L_000332CC
    L_00033290:
    cmpwi r0, 0x70
    bge L_000332CC
    b L_000332D4
    L_0003329C:
    cmpwi r0, 0x101
    beq L_000332CC
    bge L_000332C0
    cmpwi r0, 0xe1
    beq L_000332CC
    bge L_000332D4
    cmpwi r0, 0x7c
    beq L_000332CC
    b L_000332D4
    L_000332C0:
    cmpwi r0, 0x104
    beq L_000332CC
    b L_000332D4
    L_000332CC:
    li r0, 0x1
    b L_000332D8
    L_000332D4:
    li r0, 0x0
    L_000332D8:
    cmpwi r0, 0x0
    beq L_000332EC
    lbz r0, 0x4(r27)
    ori r0, r0, 0x10
    stb r0, 0x4(r27)
    L_000332EC:
    lha r0, 0x4(r25)
    cmpwi r0, 0x0
    bne L_00033304
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    L_00033304:
    lha r0, 0x4(r25)
    cmpwi r0, 0x10
    bne L_0003332C
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    b L_0003332C
    L_00033320:
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    L_0003332C:
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    b L_000334E0
    L_0003333C:
    mr r3, r9
    mr r4, r5
    mr r5, r25
    mr r6, r26
    bl fn_11_3D8F8
    mr. r31, r3
    beq L_000334E0
    cmpwi r30, 0x0
    beq L_0003337C
    mr r3, r26
    mr r4, r29
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    bl fn_11_35784
    b L_00033394
    L_0003337C:
    mr r3, r26
    mr r4, r29
    li r5, 0x5
    li r6, 0x1
    li r7, 0x0
    bl fn_11_35784
    L_00033394:
    cmpwi r28, 0x0
    beq L_000333A8
    lbz r0, 0x4(r27)
    ori r0, r0, 0x20
    stb r0, 0x4(r27)
    L_000333A8:
    lha r0, 0x6(r25)
    cmpwi r0, 0x1
    bgt L_000334C8
    lha r0, 0x4(r25)
    cmpwi r0, 0x1f
    bgt L_000333E8
    cmpwi r0, 0x7
    bne L_000333D0
    li r0, 0x0
    b L_00033480
    L_000333D0:
    cmpwi r0, 0x0
    beq L_000333E0
    li r0, 0x1
    b L_00033480
    L_000333E0:
    li r0, 0x0
    b L_00033480
    L_000333E8:
    cmpwi r0, 0x73
    bge L_00033444
    cmpwi r0, 0x58
    beq L_0003347C
    bge L_0003341C
    cmpwi r0, 0x4b
    bge L_00033410
    cmpwi r0, 0x47
    bge L_00033474
    b L_0003347C
    L_00033410:
    cmpwi r0, 0x55
    bge L_00033474
    b L_0003347C
    L_0003341C:
    cmpwi r0, 0x6e
    bge L_00033438
    cmpwi r0, 0x6c
    bge L_00033474
    cmpwi r0, 0x5d
    bge L_0003347C
    b L_00033474
    L_00033438:
    cmpwi r0, 0x70
    bge L_00033474
    b L_0003347C
    L_00033444:
    cmpwi r0, 0x101
    beq L_00033474
    bge L_00033468
    cmpwi r0, 0xe1
    beq L_00033474
    bge L_0003347C
    cmpwi r0, 0x7c
    beq L_00033474
    b L_0003347C
    L_00033468:
    cmpwi r0, 0x104
    beq L_00033474
    b L_0003347C
    L_00033474:
    li r0, 0x1
    b L_00033480
    L_0003347C:
    li r0, 0x0
    L_00033480:
    cmpwi r0, 0x0
    beq L_00033494
    lbz r0, 0x4(r27)
    ori r0, r0, 0x10
    stb r0, 0x4(r27)
    L_00033494:
    lha r0, 0x4(r25)
    cmpwi r0, 0x0
    bne L_000334AC
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    L_000334AC:
    lha r0, 0x4(r25)
    cmpwi r0, 0x10
    bne L_000334D4
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    b L_000334D4
    L_000334C8:
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    L_000334D4:
    lbz r0, 0x4(r27)
    ori r0, r0, 0x2
    stb r0, 0x4(r27)
    L_000334E0:
    cmplwi r31, 0x0
    beq L_00033570
    lbz r6, 0x4(r27)
    rlwinm. r0, r6, 0, 29, 29
    bne L_00033568
    rlwinm. r0, r6, 0, 26, 26
    beq L_00033538
    lbz r4, 0x11(r25)
    extsb. r0, r4
    beq L_00033568
    lbz r3, 0xa(r27)
    extsb r0, r4
    lha r5, 0x2(r27)
    extsb r3, r3
    lha r4, 0x0(r27)
    add r3, r3, r5
    add r3, r4, r3
    cmpw r3, r0
    blt L_00033568
    ori r0, r6, 0x4
    stb r0, 0x4(r27)
    b L_00033568
    L_00033538:
    lbz r4, 0x11(r25)
    extsb. r0, r4
    beq L_00033568
    lbz r3, 0xa(r27)
    extsb r0, r4
    lha r4, 0x0(r27)
    extsb r3, r3
    add r3, r4, r3
    cmpw r3, r0
    blt L_00033568
    ori r0, r6, 0x4
    stb r0, 0x4(r27)
    L_00033568:
    mr r3, r31
    b L_00033574
    L_00033570:
    li r3, 0x0
    L_00033574:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
