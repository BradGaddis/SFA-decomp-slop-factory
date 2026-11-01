#pragma peephole off
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct {
    u32 unk00;
    u32 unk04;
    s32 unk08;
    u8 pad0C[0x20 - 0x0C];
    u32 unk20;
} Self;

void *fn_800A9010(Self *self, u32 a, s32 b) {
    s32 n;
    s32 c;
    u32 *p;
    u32 off;

    if (a >= self->unk04) {
        return 0;
    }
    n = self->unk08;
    c = b;
    if (b >= n) {
        c = 0;
    }
    p = (u32 *)((u8 *)self + a * (n * 4 + 0x10));
    p = (u32 *)((u8 *)p + c * 4);
    off = *(u32 *)((u8 *)p + 0x20);
    if (off == 0) {
        goto fail;
    }
    return (u8 *)self + off;
fail:
    return 0;
}

s32 fn_800A9068(s32 *p) {
    s32 count;

    if (p == 0 || (u32)p[0] == 0) {
        return 0;
    }
    count = 1;
    while (p[0] != 0) {
        if (p[0] == -1) {
            count++;
        }
        p = (s32 *)((u8 *)p + 4);
    }
    return count;
}

void *fn_800A90B0(Self *self, u32 a) {
    u8 *p;

    if (a >= self->unk04) {
        return 0;
    }
    p = (u8 *)self;
    p = (u8 *)((u8 *)p + a * (self->unk08 * 4 + 0x10));
    return p + 0x10;
}
