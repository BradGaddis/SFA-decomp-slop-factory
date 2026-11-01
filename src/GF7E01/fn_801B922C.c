#include "types.h"

extern s8 lbl_8036B110[0x400];

/* Fill a 1 KB command buffer: eight constant runs whose lengths halve each time,
 * then a sixteen-byte trailer.  mwcc unrolls a constant-count loop by 32 and keeps
 * the remainder in an `mtctr`d block, so the guard compares the *byte* count
 * (`cmpwi r0,0x100`) while the inner counter is 0x100/32. */
void fn_801B922C(void) {
    s8 *p = lbl_8036B110;
    s32 i;

    for (i = 0; i < 256; i++)
        *p++ = 0x12;
    for (i = 0; i < 256; i++)
        *p++ = 0x22;
    for (i = 0; i < 128; i++)
        *p++ = 0x03;
    for (i = 0; i < 128; i++)
        *p++ = 0x33;
    for (i = 0; i < 128; i++)
        *p++ = 0x43;
    for (i = 0; i < 64; i++)
        *p++ = 0x54;
    for (i = 0; i < 32; i++)
        *p++ = 0x65;
    for (i = 0; i < 16; i++)
        *p++ = 0x76;
    for (i = 0; i < 8; i++)
        *p++ = -0x79;
    for (i = 0; i < 4; i++)
        *p++ = -0x68;
    p[0] = -0x57;
    p[1] = -0x57;
    p[2] = -0x47;
    p[3] = -0x47;
}
