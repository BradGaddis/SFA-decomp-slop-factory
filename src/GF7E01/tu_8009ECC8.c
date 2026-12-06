#include "types.h"
#include <stdarg.h>

/* main:tu_8009ECC8 - the debug-text display driver used by the mode-4 screen layer.
 *
 *   fn_8009ECC8  pushes one GX_TRIANGLESTRIP quad into the FIFO (lbl_80386AF0) - byte 0x98,
 *                u16 4, then four (x, y, z, u, v) vertices built from a Quad's rect and the
 *                shared glyph metrics lbl_80388A50/A54/A58/A5C.
 *   fn_8009EFA4  sets up the GX render state for that text pass and loads the 3x4 scale
 *                matrix from the caller's object (f20/f24).
 *   fn_8009F308  vsprintf's the format into a 0x404-byte line buffer, walks the string and
 *                blits each glyph into the sprite quad at lbl_802CF9C0 + 0x260, keeping the
 *                glyph cursor in the text state at lbl_802CF9C0 + 0x2c0, and flushes the
 *                display-list block at lbl_802CF9C0 + 0x2e0.
 *
 * All addresses live in one .bss block (lbl_802CF9C0, 704 bytes, followed by the text state
 * at +0x2C0), so the three interior pointers are byte offsets from the same base.  The
 * scratch block `st` is one 16-byte object: words 0/1 are the flush descriptor handed to
 * fn_80176734, words 2/3 are the start/elapsed ticks.
 */

typedef struct {
    f32 x;
    f32 y;
    u32 unk8;
    u32 unkC;
    f32 w;
    f32 h;
} Quad;

typedef struct {
    u8 pad0[0x18];
    u8 b18;
} Obj0;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    f32 f24;
    u8 pad28[0x8];
    u8 color[4];
    u8 pad34[0xc];
    u32 flags;
} Obj1;

typedef struct {
    f32 x;
    f32 y;
    u32 pad8[2];
    f32 u;
    f32 v;
    u32 pad18[2];
    f32 w;
    f32 h;
    u32 pad28[2];
    f32 r;
    f32 g;
    f32 b;
} Sprite;

typedef struct {
    u16 x;
    u16 y;
    u32 line_x;
    u16 unk8;
    u16 unkA;
    u16 w;
    u16 h;
    u8 r;
    u8 g;
    u8 b;
} Text;

typedef struct {
    u8 unk0[8];
    u8 *ptr;
} Q8;

typedef struct {
    u8 unk0[8];
    u16 *ptr;
} Q16;

typedef struct {
    u8 unk0[8];
    u32 *ptr;
} Q32;

extern Q8 *lbl_80386AF0;
extern const f32 lbl_80388A50;
extern const f32 lbl_80388A54;
extern const f32 lbl_80388A58;
extern const f32 lbl_80388A5C;
extern const f32 lbl_80388A60;
extern const f32 lbl_80388A78;

extern Obj0 *lbl_803869E0;
extern f32 lbl_8038691C;
extern f32 lbl_80386918;
extern f32 lbl_80386914;
extern f32 lbl_80386910;
extern f32 lbl_8038690C;
extern f32 lbl_80386908;
__declspec(section ".data") extern u8 lbl_802FA170;
__declspec(section ".data") extern u8 lbl_80235068;
__declspec(section ".data") extern u8 lbl_80235098;
extern u8 lbl_802CF9C0[];
extern s32 lbl_80385FC0;

extern u32 fn_80141898(void);
extern void fn_801891D4(u8, f32, f32, f32, f32, f32, f32);
extern u32 fn_801EFB1C(f32);
extern void fn_80189314(u32, u32, u32, u32);
extern void fn_801884DC(u8 *, s32);
extern void fn_8017F550(s32, s32, s32, s32);
extern void fn_80188110(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void fn_80181D70(s32, u8 *);
extern void fn_80182604(s32, s32, s32, s32, s32);
extern void fn_80182218(s32, s32, s32, s32, s32);
extern void fn_801862C0(s32, s32, s32, s32, s32, s32, s32);
extern void fn_801849A4(s32, s32, s32, s32, s32, s32, s32);
extern void fn_801861BC(s32, s32, s32, s32, s32);
extern void fn_8018507C(s32, s32, s32);
extern void fn_80184F1C(s32, s32, s32, s32);
extern void fn_801819CC(u8 *);
extern void fn_8016F308(u8 *, u8 *);
extern void fn_80184810(s32, u32 *);
extern void fn_80185370(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void fn_801855BC(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void PSMTXIdentity(u8 *);
extern void fn_80187990(u8 *, s32, s32);
extern void PSMTXScale(u8 *, f32, f32, f32);
extern void fn_80187260(u8 *, s32);
extern void fn_801F7400(u8 *, u8 *, va_list);
extern void fn_801818A4(void);
extern u32 fn_8017528C(void);
extern void fn_80176734(u8 *, s32, s32);

#define PUT8(v) (*lbl_80386AF0->ptr++ = (u8)(v))
#define PUT16(v) (*((Q16 *)lbl_80386AF0)->ptr++ = (u16)(v))
#define PUT32(v)                                                       \
    {                                                                  \
        f32 _v = (v);                                                  \
        *((Q32 *)lbl_80386AF0)->ptr++ = *(u32 *)&_v;                   \
    }

void fn_8009ECC8(Quad *q)
{
    f32 u0, v0, u1, v1;

    PUT8(0x98);
    PUT16(4);
    u0 = (lbl_80388A50 + q->w) * lbl_80388A54;
    v0 = (lbl_80388A50 + q->h) * lbl_80388A54;
    u1 = ((lbl_80388A58 + q->w) - lbl_80388A50) * lbl_80388A54;
    v1 = ((lbl_80388A58 + q->h) - lbl_80388A50) * lbl_80388A54;
    PUT32(q->x);
    PUT32(q->y);
    PUT32(lbl_80388A5C);
    PUT32(u0);
    PUT32(v0);
    PUT32(lbl_80388A58 + q->x);
    PUT32(q->y);
    PUT32(lbl_80388A5C);
    PUT32(u1);
    PUT32(v0);
    PUT32(q->x);
    PUT32(lbl_80388A58 + q->y);
    PUT32(lbl_80388A5C);
    PUT32(u0);
    PUT32(v1);
    PUT32(lbl_80388A58 + q->x);
    PUT32(lbl_80388A58 + q->y);
    PUT32(lbl_80388A5C);
    PUT32(u1);
    PUT32(v1);
}

void fn_8009EFA4(Obj1 *obj)
{
    u8 color[4];
    u32 packed;
    u8 var_r3;
    u32 r30, r29, r28;
    f32 mtx[12];

    if (lbl_803869E0->b18 != 0) {
        var_r3 = fn_80141898() == 0;
    } else {
        var_r3 = 1;
    }
    fn_801891D4(var_r3, lbl_8038691C, lbl_80386918, lbl_80386914, lbl_80386910,
                lbl_8038690C, lbl_80386908);
    r28 = fn_801EFB1C(lbl_80386910);
    r29 = fn_801EFB1C(lbl_80386914);
    r30 = fn_801EFB1C(lbl_80386918);
    fn_80189314(fn_801EFB1C(lbl_8038691C), r30, r29, r28);
    fn_801884DC(&lbl_802FA170, 1);
    fn_8017F550(0, 0x100005E2, 0, 0);
    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C);
    fn_80181D70(0, &lbl_80235068);
    fn_80182604(1, 1, 1, 0, 0);
    fn_80182218(0, 1, 4, 0, 0x7D);
    fn_801862C0(0, 0, 0, 4, 0xFF, 0xFF, 0xFF);
    fn_801849A4(4, 0, 0, 0, 0, 0, 2);
    fn_801849A4(5, 0, 0, 0, 0, 0, 2);
    fn_801861BC(7, 0, 0, 7, 0);
    fn_8018507C(0, 0, 0);
    fn_80184F1C(1, 4, 5, 0);
    fn_801819CC(&lbl_80235098);
    if (obj->flags & 4) {
        fn_8016F308(color, obj->color);
    } else {
        color[3] = 0xFF;
        color[2] = 0xFF;
        color[1] = 0xFF;
        color[0] = 0xFF;
    }
    packed = *(u32 *)color;
    fn_80184810(4, &packed);
    if (obj->flags & 0x01000000) {
        fn_80185370(0, 0xF, 0xF, 0xF, 0xA, 0, 0, 0, 1, 0);
        fn_801855BC(0, 7, 7, 7, 4, 0, 0, 0, 1, 0, 0, 0);
    } else {
        fn_80185370(0, 0xF, 0xA, 9, 0xF, 0, 0, 0, 1, 0);
        fn_801855BC(0, 7, 7, 7, 6, 0, 0, 0, 1, 0, 0, 0);
    }
    PSMTXIdentity((u8 *)mtx);
    fn_80187990((u8 *)mtx, 0, 1);
    PSMTXScale((u8 *)mtx, obj->f20, obj->f24, lbl_80388A5C);
    fn_80187260((u8 *)mtx, 0);
}

void fn_8009F308(u8 *arg0, ...)
{
    va_list ap;
    u8 buf[0x404];
    u32 st[4];
    s32 first;
    u8 *p;
    u32 base;
    s32 ch;
    s32 c;
    Text *t;
    Sprite *s;

    base = (u32)lbl_802CF9C0;
    t = (Text *)(base + 0x2C0);
    first = 1;
    va_start(ap, arg0);
    fn_801F7400(buf, arg0, ap);
    p = buf;
    s = (Sprite *)(base + 0x260);
    while ((c = *p) != 0) {
        switch (c) {
        case 0xA:
            t->x = (u16)t->line_x;
            t->y = t->y + 1;
            break;
        case 0xD:
            break;
        case 0x20:
            t->x = t->x + 1;
            break;
        default:
            if (c < 0x20) {
                ch = '.';
            } else if (c & 0x80) {
                ch = '.';
                p++;
            } else if (c >= 0x21 && c <= 0x7E) {
                ch = c;
            } else {
                ch = -1;
            }
            if (ch == -1) {
                break;
            }
            s->x = lbl_80388A58 * (f32)t->x;
            s->y = lbl_80388A58 * (f32)t->y;
            s->u = lbl_80388A58 * (f32)(ch / 16);
            s->v = lbl_80388A58 * (f32)(ch % 16);
            s->w = (f32)t->w * lbl_80388A78 * lbl_80388A50;
            s->h = (f32)t->h * lbl_80388A78;
            s->r = (f32)t->r / lbl_80388A60;
            s->g = (f32)t->g / lbl_80388A60;
            s->b = (f32)t->b / lbl_80388A60;
            if (first) {
                st[2] = fn_8017528C();
                fn_8009EFA4((Obj1 *)(base + 0x260));
                first = 0;
            }
            fn_8009ECC8((Quad *)(base + 0x260));
            t->x = t->x + 1;
            break;
        }
        p++;
    }
    fn_801818A4();
    st[3] = fn_8017528C() - st[2];
    if (first == 0) {
        st[0] = (u32)(base + 0x2E0);
        st[1] = lbl_80385FC0;
        fn_80176734((u8 *)st, 2, 2);
    }
}
