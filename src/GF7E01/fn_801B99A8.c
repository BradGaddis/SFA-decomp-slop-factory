#include "types.h"

extern s8 lbl_8036B590[0x80];

/* Initialise a 0x80-byte command buffer: five constant fills followed by a
 * sixteen-byte trailer.  The trip counts are literals, so mwcc unrolls every
 * loop; `-opt nopropagation` is load-bearing - it is what leaves the entry test
 * (`li r0,0 / cmpwi r0,N / bge`) emitted and keeps each pointer advance as its
 * own `addi` instead of folding the whole run into one base plus displacements. */
void fn_801B99A8(void) {
    s8 *p = lbl_8036B590;
    s32 i;

    for (i = 0; i < 32; i++)
        *p++ = 0x12;
    for (i = 0; i < 32; i++)
        *p++ = 0x22;
    for (i = 0; i < 16; i++)
        *p++ = 0x03;
    for (i = 0; i < 16; i++)
        *p++ = 0x33;
    for (i = 0; i < 16; i++)
        *p++ = 0x43;
    p[0] = 0x54;
    p[1] = 0x54;
    p[2] = 0x54;
    p[3] = 0x54;
    p[4] = 0x54;
    p[5] = 0x54;
    p[6] = 0x54;
    p[7] = 0x54;
    p[8] = 0x65;
    p[9] = 0x65;
    p[10] = 0x65;
    p[11] = 0x65;
    p[12] = 0x76;
    p[13] = 0x76;
    p[14] = -121;
    p[15] = -121;
}
