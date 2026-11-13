#include "types.h"

extern s16 lbl_8036BA50[];
extern s16 lbl_8036BA10[];

void fn_801BA608(void) {
    s16 *p;
    s16 *q;
    s32 i;
    s32 k;
    u32 j;
    u32 b0;

    *((s32 *) &p) = lbl_8036BA50;
    for (i = 0; i < 0x18; i++) {
        *p++ = 0x7f;
    }
    for (i = 0x10, j = 0x10; i >= 0xb; i--, j--) {
        *p++ = 0xb00 | i;
        *p++ = 0xb00 | (u8)-j;
    }
    for (i = 0xa; i >= 8; i--) {
        *p++ = 0xa00 | i;
        *p++ = 0xa00 | i;
        *p++ = 0xa00 | (u8)-i;
        *p++ = 0xa00 | (u8)-i;
    }
    for (i = 7; i >= 5; i--) {
        for (j = 0; j < 8; j++) {
            *p++ = 0x800 | (u8)i;
        }
        for (j = 0; j < 8; j++) {
            *p++ = 0x800 | (u8)-i;
        }
    }
    for (i = 0; i < 0x10; i++) {
        *p++ = (s16)(0x700 | 4);
    }
    for (i = 0; i < 0x10; i++) {
        *p++ = (s16)(0x700 | (u8)-4);
    }

    q = lbl_8036BA10;
    *q++ = 0x7f;
    *q++ = 0x7f;
    k = 3;
    *q++ = 0x500 | k;
    *q++ = 0x500 | (u8)-k;
    k = 2;
    *q++ = 0x400 | k;
    *q++ = 0x400 | k;
    *q++ = 0x400 | (u8)-k;
    *q++ = 0x400 | (u8)-k;
    k = 1;
    *q++ = 0x300 | k;
    *q++ = 0x300 | k;
    *q++ = 0x300 | k;
    *q++ = 0x300 | k;
    *q++ = 0x300 | (u8)-k;
    *q++ = 0x300 | (u8)-k;
    *q++ = 0x300 | (u8)-k;
    *q++ = 0x300 | (u8)-k;
    for (i = 0; i < 0x10; i++) {
        *q++ = 0x100;
    }
}
