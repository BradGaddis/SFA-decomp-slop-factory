#include "types.h"

typedef struct {
    u8 pad0[0xA8];
    u32 f0xA8;
    u32 f0xAC;
    u32 f0xB0;
    u32 f0xB4;
    u32 f0xB8;
    u32 f0xBC;
    u32 f0xC0;
    u32 f0xC4;
    u32 f0xC8;
    u32 f0xCC;
} Hdr;

#define PEEK(n, v) do { \
    v = x >> (32 - (n)); \
    if (pos > 32 - (n)) { v |= y >> (64 - (n) - pos); } \
} while (0)

#define SKIP(n) do { \
    pos += (n); \
    if (pos >= 32) { pos -= 32; x = y << pos; y = *p++; } \
    else { x <<= (n); } \
} while (0)

#define READ(n, v) do { \
    if (pos >= 32 - (n)) { \
        pos -= 32 - (n); \
        if (pos != 0) { x |= y >> ((n) - pos); v = x >> (32 - (n)); x = y << pos; } \
        else { v = x >> (32 - (n)); x = y; } \
        y = *p++; \
    } else { \
        v = x >> (32 - (n)); x <<= (n); pos += (n); \
    } \
} while (0)

void fn_801B0C88(Hdr *h, u8 *buf, s32 *outLen, s32 mode) {
    s32 pos;
    u32 x;
    u32 y;
    u32 *p;
    s32 t;
    u32 b;
    u32 a;
    u32 c;
    s32 d;
    u32 e;
    u32 f;
    u32 g;
    u32 h1;
    u32 i1;
    u32 j1;
    u32 k1;
    u32 pv;
    s32 bits;

    p = (u32 *)(((u32)buf + 3) & ~3);
    pos = (((u32)buf + 3) - (u32)p) * 8;
    x = p[4] << pos;
    y = p[1];
    p += 2;

    READ(8, t);
    h->f0xB8 = t;

    if (t >= 0xE0 && t <= 0xEF) {
        a = t - 0xE0;
        b = 1;
    } else if (t >= 0xC0 && t <= 0xDF) {
        a = t - 0xC0;
        b = 0;
    } else if (t == 0xBD) {
        b = 2;
        a = 1;
    } else if (t == 0xBF) {
        b = 2;
        a = 2;
    } else if (t == 0xBE) {
        b = 3;
        a = 0;
    } else {
        b = 4;
        a = 0;
    }
    h->f0xBC = b;
    h->f0xC0 = a;

    if (mode == 2) {
        READ(16, h->f0xC4);
        bits = 6;
    } else {
        READ(32, h->f0xC4);
        bits = 8;
    }

    if (t == 0xBF || t == 0xBE) {
        *outLen = bits;
        h->f0xCC = (*h).f0xC4;
        return;
    }

    PEEK(8, pv);
    while (pv == 0xFF) {
        SKIP(8);
        PEEK(8, pv);
    }

    PEEK(2, pv);
    if (pv == 1) {
        SKIP(2);
        READ(1, d);
        READ(13, e);
        e <<= 7;
        if (d) {
            e <<= 3;
        }
        h->f0xC8 = e;
    }

    PEEK(4, pv);
    if (pv == 2) {
        SKIP(4);
        READ(3, f);
        SKIP(1);
        READ(15, g);
        SKIP(1);
        READ(15, h1);
        SKIP(1);
        h->f0xAC = (f << 30) | h1 | (g << 15);
        h->f0xA8 = (f << 30) | (g << 15);
        h->f0xB4 = 0xFFFFFFFF;
        h->f0xB0 = 0xFFFFFFFF;
    } else if (pv == 3) {
        SKIP(4);
        READ(3, f);
        SKIP(1);
        READ(15, g);
        SKIP(1);
        READ(15, h1);
        SKIP(1);
        h->f0xAC = (f << 30) | (g << 15) | h1;
        h->f0xA8 = (f << 30) | (g << 15);
        SKIP(4);
        READ(3, i1);
        SKIP(1);
        READ(15, j1);
        SKIP(1);
        READ(15, k1);
        SKIP(1);
        h->f0xB4 = (i1 << 30) | (j1 << 15) | k1;
        h->f0xB0 = (i1 << 30) | (j1 << 15);
    } else {
        SKIP(8);
        h->f0xAC = 0xFFFFFFFF;
        h->f0xA8 = 0xFFFFFFFF;
        h->f0xB4 = 0xFFFFFFFF;
        h->f0xB0 = 0xFFFFFFFF;
    }

    p = (u32 *)((u8 *)p + ((pos + 7) >> 3));
    *outLen = (s32)((u8 *)p - 8) - (s32)buf;
    h->f0xCC = h->f0xC4 + bits - *outLen;
}