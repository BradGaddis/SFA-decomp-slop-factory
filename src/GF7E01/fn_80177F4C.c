typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 *p0;
    u8 *p4;
    u8 *p8;
    u8 *pc;
    u8 *p10;
} Hdr;

#define BSWAP16(p) do { u8 *_p = (u8 *)(p); u8 _t = _p[0]; _p[0] = _p[1]; _p[1] = _t; } while (0)
#define BSWAP32(p) do { u8 *_p = (u8 *)(p); u8 _t = _p[0]; _p[0] = _p[3]; _p[3] = _t; \
                        _t = _p[1]; _p[1] = _p[2]; _p[2] = _t; } while (0)

typedef struct { u8 hi : 4; u8 lo : 4; } Nib;

void fn_80177F4C(Hdr *self, u8 *base) {
    u16 magic;
    s32 flag;
    s32 i;

    self->p0 = base;
    magic = *(u16 *)(self->p0 + 8);
    *(u16 *)(self->p0 + 8) = 0xFFFF;
    flag = (magic != 0xFFFF);
    if (flag) {
        BSWAP16(self->p0 + 0);
        BSWAP16(self->p0 + 2);
        BSWAP16(self->p0 + 4);
        BSWAP16(self->p0 + 6);
        ((Nib *)(self->p0 + 0xf))->lo = *(u32 *)(self->p0 + 0xc) >> 4;
        BSWAP32(self->p0 + 0x10);
        BSWAP32(self->p0 + 0x14);
        BSWAP32(self->p0 + 0x18);
        BSWAP32(self->p0 + 0x1c);
    }
    self->p4 = base + 0x20;
    if (flag) {
        BSWAP32(self->p4 + 0);
        BSWAP32(self->p4 + 4);
        BSWAP32(self->p4 + 8);
        BSWAP32(self->p4 + 0xc);
    }
    self->p8 = base + *(u32 *)(self->p4 + 0);
    if (flag) {
        for (i = 0; i < *(u16 *)(self->p0 + 2); i++) {
            BSWAP16(self->p8 + i * 16 + 0);
            BSWAP16(self->p8 + i * 16 + 2);
            BSWAP32(self->p8 + i * 16 + 8);
            BSWAP32(self->p8 + i * 16 + 0xc);
        }
    }
    self->pc = base + *(u32 *)(self->p4 + 4);
    self->p10 = base + *(u32 *)(self->p4 + 8);
}
