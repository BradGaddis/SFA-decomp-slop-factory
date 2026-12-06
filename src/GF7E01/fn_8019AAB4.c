#include "types.h"

#define RD16(p) ((u32) (p)[0] | ((u32) (p)[1] << 8))
#define RD32(p) ((u32) (p)[0] | ((u32) (p)[1] << 8) | ((u32) (p)[2] << 16) \
                 | ((u32) (p)[3] << 24))
#define SWAP16(x) ((((x) & 0xFF) << 8) | (((x) >> 8) & 0xFF))
#define SWAP32(x) (((x) >> 24) | (((x) >> 8) & 0xFF00) \
                   | (((x) << 8) & 0xFF0000) | ((x) << 24))

u32 fn_8019AAB4(u8 *p, u32 *out1, u32 *outRate, u32 *outCh, u32 *outFmt) {
    u8 *start = p + 0xC;
    u8 *end;
    u32 size;
    s32 tag;
    s32 len;
    u32 rate;
    u32 ch;
    u32 val;
    u32 off;
    s32 comm;
    s32 ssnd;

    size = SWAP32(RD32(p + 4));
    end = start + (size - 4);
    if (RD32(p) != 0x4D524F46) {
        return 0;
    }
    if (RD32(p + 8) != 0x46464941) {
        return 0;
    }
    comm = 0;
    ssnd = 0;
    p = start;
    while (p < end) {
        tag = RD32(p);
        len = SWAP32(RD32(p + 4));
        p += 8;
        if (tag == 0x4D4D4F43) {
            if (comm != 0) {
                continue;
            }
            if ((s32) len < 0x12) {
                return 0;
            }
            comm = 1;
            *outRate = RD16(p);
            rate = *outRate;
            *outRate = SWAP16(rate);
            *outFmt = RD32(p + 2);
            __stwbrx(*outFmt, outFmt, 0);
            *outCh = RD16(p + 6);
            ch = *outCh;
            *outCh = SWAP16(ch);
            val = SWAP16(RD16(p + 8));
            off = SWAP16(RD16(p + 0xA));
            *out1 = (s32) off >> (0x400E - (val & 0xFFFF));
            p += 0x12;
            if (ssnd == 0) {
                return 0;
            }
            continue;
        }
        if (tag == 0x444E5353) {
            if (ssnd != 0) {
                continue;
            }
            ssnd = 1;
            off = SWAP32(RD32(p));
            p += 4;
            val = (u32) (p + off);
            if (comm == 0) {
                continue;
            }
            return val;
        }
        p += (len + 1) & ~1;
    }
    return 0;
}
