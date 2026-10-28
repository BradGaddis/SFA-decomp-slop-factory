#include "types.h"

typedef struct {
    u16 flags;
    s8 a2;
    s8 a3;
    s8 a4;
    s8 a5;
    u8 a6;
    u8 a7;
    u8 a8;
    u8 a9;
} Hdr;

void fn_80142F30(u32 unused, Hdr *out, const u32 *in) {
    out->flags = 0;
    out->flags |= ((in[0] >> 16) & 0x80) ? 0x100 : 0;
    out->flags |= ((in[0] >> 16) & 0x100) ? 0x200 : 0;
    out->flags |= ((in[0] >> 16) & 0x20) ? 0x400 : 0;
    out->flags |= ((in[0] >> 16) & 0x10) ? 0x800 : 0;
    out->flags |= ((in[0] >> 16) & 0x200) ? 0x1000 : 0;
    out->a2 = (s8)(in[1] >> 16);
    out->a3 = (s8)(in[1] >> 24);
    out->a4 = (s8)in[1];
    out->a5 = (s8)(in[1] >> 8);
    out->a6 = (u8)(in[0] >> 8);
    out->a7 = (u8)in[0];
    out->a8 = 0;
    out->a9 = 0;
    if (out->a6 >= 0xaa) {
        out->flags |= 0x40;
    }
    if (out->a7 >= 0xaa) {
        out->flags |= 0x20;
    }
    out->a2 -= 0x80;
    out->a3 -= 0x80;
    out->a4 -= 0x80;
    out->a5 -= 0x80;
}
