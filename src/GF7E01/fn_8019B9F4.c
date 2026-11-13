#include "types.h"

#define RD32(p) ((u32) (p)[0] | ((u32) (p)[1] << 8) | ((u32) (p)[2] << 16) \
                 | ((u32) (p)[3] << 24))
#define SWAP32(x) (((x) >> 24) | (((x) >> 8) & 0xFF00) \
                   | (((x) << 8) & 0xFF0000) | ((x) << 24))

u8 *fn_8019B9F4(u8 *p, s32 limit, u32 *outRate, u32 *outCh,
                s32 *outWidth, s32 *outCount, s32 *outFmt) {
    u32 tag = RD32(p);
    u32 off;
    s32 size;
    s32 fmt;

    if (tag != 0x0064732EU && tag != 0x646E732EU) {
        return 0;
    }

    off = SWAP32(RD32(p + 4));
    if ((s32) off > limit) {
        return 0;
    }

    size = (s32) SWAP32(RD32(p + 8));
    fmt = (s32) SWAP32(RD32(p + 0x0C));
    switch (fmt) {
    case 1:
        *outFmt = 2;
        *outWidth = 8;
        break;
    case 2:
        *outFmt = 1;
        *outWidth = 8;
        break;
    case 3:
        *outFmt = 0;
        *outWidth = 16;
        break;
    default:
        return 0;
    }

    *outRate = RD32(p + 0x10);
    __stwbrx(*outRate, outRate, 0);
    *outCh = RD32(p + 0x14);
    __stwbrx(*outCh, outCh, 0);

    if (*outFmt == 2) {
        *outCount = size / (s32) *outCh;
    } else if (*outFmt == 1) {
        *outCount = size / (s32) *outCh;
    } else if (*outFmt == 0) {
        *outCount = size / 2 / (s32) *outCh;
    } else {
        *outCount = 0x7FFF0000;
    }

    return p + off;
}
