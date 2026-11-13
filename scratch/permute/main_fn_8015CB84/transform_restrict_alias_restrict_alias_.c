#include "types.h"

extern M2C_UNK memcpy(void *dst, const void *src, u32 n);
extern u8 lbl_802FA2F0[];

typedef struct {
    u8 h0;
    u8 h1;
    u8 h2;
    u16 f1;
    u16 f2;
    u8 f3;
    u16 f4;
    u16 f5;
    u16 f6;
    u16 f7;
    u8 f8;
    u8 f9;
} Rec;

typedef struct {
    Rec r;
    u8 pad[0x10C];
} Big;

#define PUT16(p, vp) do { \
    u8 *s = (u8 *) (vp); \
    lbl_802FA2F0[0] = s[1]; \
    lbl_802FA2F0[1] = s[0]; \
    memcpy((p), lbl_802FA2F0, 2); \
} while (0)

u32 fn_8015CB84(u8 * __restrict out, u16 a, u16 b) {
    u8 *self = out;
    Big big;
    Rec *r = &big.r;

    r->h0 = 0;
    r->h1 = 0;
    r->h2 = 2;
    r->f1 = 0;
    r->f2 = 0x100;
    r->f3 = 0x20;
    r->f4 = 0;
    r->f5 = 0;
    r->f6 = a;
    r->f7 = b;
    r->f8 = 0x20;
    r->f9 = 0;

    self[0] = 0;
    self[1] = 0;
    self[2] = 2;
    PUT16(self + 3, &r->f1);
    PUT16(self + 5, &r->f2);
    self[7] = r->f3;
    PUT16(self + 8, &r->f4);
    PUT16(self + 0xA, &r->f5);
    PUT16(self + 0xC, &r->f6);
    PUT16(self + 0xE, &r->f7);
    self[0x10] = r->f8;
    self[0x11] = r->f9;
    return 0x12;
}
