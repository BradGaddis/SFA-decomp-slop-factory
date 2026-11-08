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

extern volatile u32 lbl_80386434;
extern u32 lbl_80386438;
extern u8 *lbl_803869E0;
extern u8 lbl_802FA170[];
extern u8 lbl_8025F6D0[];
extern u8 lbl_8025F700[];
extern f32 lbl_8038A5B0;
extern f32 lbl_8038A5B4;
extern f32 lbl_8038A5B8;
extern f32 lbl_8038A5BC;
extern f32 lbl_80386910;
extern f32 lbl_80386914;
extern f32 lbl_80386918;
extern f32 lbl_8038691C;

extern void fn_8015CD34(void);
extern void fn_8015D1C4(void);
extern void fn_8015D25C(void *);
extern void fn_8015CD98(void);
extern u32 fn_8017528C(void);
extern u32 fn_80141898(void);
extern void fn_801891D4(u32, f32, f32, f32, f32, f32, f32);
extern u32 fn_801EFB1C(f32);
extern void fn_80189314(u32, u32, u32, u32);
extern void fn_801884DC(void *, u32);
extern void fn_80188110(u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_8018898C(const void *, u32);
extern void fn_80181D70(u32, void *);
extern void fn_80182604(u32, u32, u32, u32, u32);
extern void fn_801862C0(u32, u32, u32, u32, u32, u32, u32);
extern void fn_801850C4(u32, u32);
extern void fn_801849A4(u32, u32, u32, u32, u32, u32, u32);
extern void fn_80184F1C(u32, u32, u32, u32);
extern void fn_801861BC(u32, u32, u32, u32, u32);
extern void fn_8018507C(u32, u32, u32);
extern void fn_801819CC(void *);
extern void fn_801818A4(void);
extern void fn_801754B0(u32);

void fn_80115DDC(u32 color, f32 x, f32 y, f32 w, f32 h) {
    u8 buf[0x40] __attribute__((aligned(16)));
    u32 flag;
    u32 c;
    u32 b;
    u32 a;
    f32 z;
    f32 x2;
    f32 y2;

    fn_8015CD34();
    fn_8015D1C4();
    lbl_80386434 = fn_8017528C();
    if (*(u8 *)(lbl_803869E0 + 0x18) != 0) {
        flag = (u8)(fn_80141898() == 0);
    } else {
        flag = 1;
    }
    fn_801891D4(flag, lbl_8038A5B0, lbl_8038A5B0, lbl_8038A5B4,
                lbl_8038A5B8, lbl_8038A5B0, lbl_8038A5BC);
    a = fn_801EFB1C(lbl_80386910);
    b = fn_801EFB1C(lbl_80386914);
    c = fn_801EFB1C(lbl_80386918);
    fn_80189314(fn_801EFB1C(lbl_8038691C), c, b, a);
    fn_801884DC(lbl_802FA170, 1);
    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C);
    fn_8015D25C(buf);
    fn_8018898C(buf, 0);
    fn_80181D70(0, lbl_8025F6D0);
    fn_80182604(0, 1, 1, 0, 0);
    fn_801862C0(0, 0xFF, 0xFF, 4, 0xFF, 0xFF, 0xFF);
    fn_801850C4(0, 4);
    fn_801849A4(4, 0, 0, 1, 0, 0, 2);
    fn_801849A4(5, 0, 0, 0, 0, 0, 2);
    fn_80184F1C(1, 4, 5, 0);
    fn_801861BC(7, 0, 0, 7, 0);
    fn_8018507C(0, 0, 0);
    fn_801819CC(lbl_8025F700);
    x2 = x + w;
    y2 = y + h;
    z = lbl_8038A5BC;
    GDWrite_u8(0x98);
    GDWrite_u16(4);
    GDWrite_f32(x);
    GDWrite_f32(y);
    GDWrite_f32(z);
    GDWrite_u32(color);
    GDWrite_f32(x2);
    GDWrite_f32(y);
    GDWrite_f32(z);
    GDWrite_u32(color);
    GDWrite_f32(x);
    GDWrite_f32(y2);
    GDWrite_f32(z);
    GDWrite_u32(color);
    GDWrite_f32(x2);
    GDWrite_f32(y2);
    GDWrite_f32(z);
    GDWrite_u32(color);
    fn_801818A4();
    {
        u32 t = fn_8017528C();
        u32 g = lbl_80386434;
        lbl_80386438 = t;
        fn_801754B0(g);
    }
    fn_8015CD98();
}
