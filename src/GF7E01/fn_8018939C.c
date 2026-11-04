#include "types.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 *cur;
    u8 *end;
} Writer;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 *cur;
} Writer32;

typedef struct {
    u32 unk0;
    u32 unk4;
    u16 *cur;
} Writer16;

extern Writer *lbl_80386AF0;

static inline void GDWrite_u8(u8 v) { *lbl_80386AF0->cur++ = v; }

static inline void GDWrite_u16(u16 v) { *((Writer16 *)lbl_80386AF0)->cur++ = v; }

static inline void GDWrite_u32(u32 v) { *((Writer32 *)lbl_80386AF0)->cur++ = v; }

static inline void GDWriteXFCmdHdr(u16 addr, u8 len) {
    GDWrite_u8(0x10);
    GDWrite_u16(len - 1);
    GDWrite_u16(addr);
}

static inline void GDWrite_f32(f32 v) {
    union {
        f32 f;
        u32 u;
    } c;
    c.f = v;
    GDWrite_u32(c.u);
}

static inline void GDWriteBPCmd(u32 v) {
    GDWrite_u8(0x61);
    GDWrite_u32(v);
}

void fn_8018939C(u8 enable, u8 *tex, u8 enable2, u8 *ras) {
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 w0;
    u32 w1;

    if (enable != 0) {
        v0 = 0x01000000 | tex[0] | tex[1] << 4 | tex[2] << 8 | tex[3] << 12 |
             tex[4] << 16 | tex[5] << 20;
        v1 = 0x02000000 | tex[6] | tex[7] << 4 | tex[8] << 8 | tex[9] << 12 |
             tex[10] << 16 | tex[11] << 20;
        v2 = 0x03000000 | tex[12] | tex[13] << 4 | tex[14] << 8 | tex[15] << 12 |
             tex[16] << 16 | tex[17] << 20;
        v3 = 0x04000000 | tex[18] | tex[19] << 4 | tex[20] << 8 | tex[21] << 12 |
             tex[22] << 16 | tex[23] << 20;
    } else {
        v0 = 0x01666666;
        v1 = 0x02666666;
        v2 = 0x03666666;
        v3 = 0x04666666;
    }
    GDWriteBPCmd(v0);
    GDWriteBPCmd(v1);
    GDWriteBPCmd(v2);
    GDWriteBPCmd(v3);
    if (enable2 != 0) {
        w0 = 0x53000000 | ras[0] | ras[1] << 6 | ras[2] << 12 | ras[3] << 18;
        w1 = 0x54000000 | ras[4] | ras[5] << 6 | ras[6] << 12;
    } else {
        w0 = 0x53595000;
        w1 = 0x54000015;
    }
    GDWriteBPCmd(w0);
    GDWriteBPCmd(w1);
}
