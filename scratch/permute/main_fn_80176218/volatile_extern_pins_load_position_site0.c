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

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;

extern volatile $u32 $lbl_80385940;
extern u32 lbl_80385944;
extern u32 lbl_80386954;
extern const f32 lbl_8038ADEC;
extern f32 lbl_8038ADF0;
extern f32 lbl_8038ADF4;
extern f32 lbl_80386A34;
extern u8 *lbl_803869E0;
extern u32 lbl_80386A38;
extern u8 lbl_802958E8[];
extern u8 lbl_802FA170[];
extern u8 lbl_802FA0B0[];
extern u8 lbl_802958C8[];

extern u32 fn_8017528C(void);
extern void fn_8018507C(u32, u32, u32);
extern void fn_801884DC(void *, u32);
extern void fn_80184CB0(u32, f32, f32, f32, f32, GXColor);
extern void fn_8015D25C(void *);
extern void fn_8015D1C4(void);
extern void fn_8018898C(const void *, u32);
extern void fn_8015D214(void *);
extern void fn_80188110(u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_80181D70(u32, void *);
extern void fn_80182604(u32, u32, u32, u32, u32);
extern void fn_801862C0(u32, u32, u32, u32, u32, u32, u32);
extern void fn_80185370(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_801855BC(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_80184810(u32, GXColor);
extern void fn_801849A4(u32, u32, u32, u32, u32, u32, u32);
extern void fn_801861BC(u32, u32, u32, u32, u32);
extern void fn_80184FD0(u32, u32, u32, u32, u32, u32, u32);
extern void fn_801819CC(void *);
extern void fn_801818A4(void);
extern void fn_80175404(u32, u32, u32);

void fn_80176218(u32 flags) {
    u8 buf[0x40] __attribute__((aligned(16)));
    u32 start;
    u32 a;
    u32 b;
    GXColor fog;
    GXColor amb;
    u16 w;
    u16 h;
    f32 x;
    f32 y;
    f32 x2;
    f32 y2;
    f32 z;

    if ((flags & 3) == 0) {
        return;
    }
    start = fn_8017528C();
    if (flags & 1) {
        a = lbl_80385940 != 0;
        b = lbl_80385944 != 0;
    } else {
        b = 0;
        a = 0;
    }
    if (flags & 2) {
        fn_8018507C(1, 7, 1);
    } else {
        fn_8018507C(0, 7, 0);
    }
    fn_801884DC(lbl_802FA170, 1);
    fog = *(GXColor *)&lbl_80386954;
    fn_80184CB0(0, lbl_8038ADEC, lbl_8038ADF0, lbl_8038ADF4, lbl_8038ADF0, fog);
    fn_8015D25C(buf);
    fn_8015D1C4();
    fn_8018898C(lbl_802FA0B0, 0);
    fn_8015D214(buf);
    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C);
    fn_80181D70(0, lbl_802958C8);
    fn_80182604(0, 1, 1, 0, 0);
    fn_801862C0(0, 0xFF, 0xFF, 4, 0xFF, 0xFF, 0xFF);
    fn_80185370(0, 0xF, 0xF, 0xF, 0xA, 0, 0, 0, 1, 0);
    fn_801855BC(0, 7, 7, 7, 5, 0, 0, 0, 1, 0, 0, 0);
    amb = *(GXColor *)&lbl_80386A38;
    fn_80184810(4, amb);
    fn_801849A4(4, 0, 0, 0, 0, 0, 2);
    fn_801849A4(5, 0, 0, 0, 0, 0, 2);
    fn_801861BC(7, 0, 0, 7, 0);
    fn_80184FD0(0, 1, 0, 0xF, a, b, 1);
    fn_801819CC(lbl_802958E8);
    w = *(u16 *)(lbl_803869E0 + 4);
    h = *(u16 *)(lbl_803869E0 + 6);
    x = lbl_8038ADEC;
    y = lbl_8038ADEC;
    GDWrite_u8(0x98);
    z = lbl_80386A34;
    GDWrite_u16(4);
    GDWrite_f32(x);
    GDWrite_f32(y);
    GDWrite_f32(lbl_80386A34);
    GDWrite_f32(x);
    y2 = h;
    GDWrite_f32(y2);
    GDWrite_f32(lbl_80386A34);
    x2 = w;
    GDWrite_f32(x2);
    GDWrite_f32(y);
    GDWrite_f32(lbl_80386A34);
    GDWrite_f32(x2);
    GDWrite_f32(y2);
    GDWrite_f32(z);
    fn_801818A4();
    {
        u32 end = fn_8017528C();
        fn_80175404(start, end, 0);
    }
}
