#include "types.h"

s16 *fn_801B9C2C(s16 *p) {
    int i;

    for (i = 0; i < 4; i++) *p++ = -0x5DF9;
    for (i = 0; i < 4; i++) *p++ = -0x6DF9;
    for (i = 0; i < 4; i++) *p++ = -0x75F9;
    for (i = 0; i < 4; i++) *p++ = -0x79F9;
    for (i = 0; i < 4; i++) *p++ = 0x6107;
    for (i = 0; i < 4; i++) *p++ = 0x5107;
    for (i = 0; i < 4; i++) *p++ = 0x4907;
    for (i = 0; i < 4; i++) *p++ = 0x4507;
    for (i = 0; i < 8; i++) *p++ = -0x00FA;
    for (i = 0; i < 8; i++) *p++ = -0x3CFA;
    for (i = 0; i < 8; i++) *p++ = 0x2406;
    for (i = 0; i < 8; i++) *p++ = 0x1806;
    for (i = 0; i < 16; i++) *p++ = -0x41FB;
    for (i = 0; i < 16; i++) *p++ = -0x7DFB;
    for (i = 0; i < 16; i++) *p++ = 0x7D05;
    for (i = 0; i < 16; i++) *p++ = 0x4105;
    for (i = 0; i < 16; i++) *p++ = 0x3805;
    for (i = 0; i < 16; i++) *p++ = 0x3405;
    for (i = 0; i < 16; i++) *p++ = 0x2C05;
    for (i = 0; i < 16; i++) *p++ = 0x1C05;
    for (i = 0; i < 16; i++) *p++ = 0x2805;
    for (i = 0; i < 16; i++) *p++ = 0x1405;
    for (i = 0; i < 16; i++) *p++ = 0x3005;
    for (i = 0; i < 16; i++) *p++ = 0x0C05;
    for (i = 0; i < 32; i++) *p++ = 0x2004;
    for (i = 0; i < 32; i++) *p++ = 0x1004;
    for (i = 0; i < 32; i++) *p++ = 0x0804;
    for (i = 0; i < 32; i++) *p++ = 0x0404;
    for (i = 0; i < 64; i++) *p++ = 0x3C03;

    return p;
}
