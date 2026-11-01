#include "types.h"

extern s8 lbl_8036B510[0x80];

/* Initialise a 0x80-byte command buffer: five constant fills followed by a
 * sixteen-byte trailer.  The trip counts are literals, so mwcc unrolls every
 * loop; `-opt nopropagation` is load-bearing - it is what leaves the entry test
 * (`li r0,0 / cmpwi r0,N / bge`) emitted and keeps each pointer advance as its
 * own `addi` instead of folding the whole run into one base plus displacements. */
void fn_801B9734(void) {
    s8 *p = lbl_8036B510;
    s32 i;

    for (i = 0; i < 32; i++)
        *p++ = 0x02;
    for (i = 0; i < 32; i++)
        *p++ = 0x12;
    for (i = 0; i < 32; i++)
        *p++ = 0x22;
    for (i = 0; i < 16; i++)
        *p++ = 0x33;
    p[0] = 0x44;
    p[1] = 0x44;
    p[2] = 0x44;
    p[3] = 0x44;
    p[4] = 0x44;
    p[5] = 0x44;
    p[6] = 0x44;
    p[7] = 0x44;
    p[8] = 0x55;
    p[9] = 0x55;
    p[10] = 0x55;
    p[11] = 0x55;
    p[12] = 0x66;
    p[13] = 0x66;
    p[14] = 0x77;
    p[15] = -0x78;
}
