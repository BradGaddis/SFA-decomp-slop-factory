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

extern u8 lbl_802FB050[];
extern s32 lbl_80386920;
extern u16 lbl_80386A04;
extern void (*lbl_80386A0C)(void);
extern s32 lbl_80386A10;

extern void fn_80158154(void *);
extern void fn_80175920(void);
extern void fn_8017BBCC(void);
extern void fn_80157E90(u16);
extern void GXCallDisplayList(void *, u32);

void fn_801751BC(void) {
    u8 *base;
    u8 **list;
    u8 *node;
    s32 i;

    base = lbl_802FB050;
    if ((u32)lbl_80386AF0->cur >=
        (u32)(*(s32 *)(base + lbl_80386920 * 4 + 0x28) - lbl_80386A10)) {
        if (lbl_80386A0C != 0) {
            lbl_80386A0C();
        }
    }
    fn_80158154(fn_80175920);
    fn_8017BBCC();
    list = *(u8 ***)(base + 0x20);
    i = 0;
    do {
        node = *list;
        while (node != 0) {
            GXCallDisplayList(*(void **)node, *(u32 *)(node + 8));
            node = *(u8 **)(node + 4);
        }
        i++;
        list += 2;
    } while (i < 4);
    fn_80157E90(++lbl_80386A04);
}
