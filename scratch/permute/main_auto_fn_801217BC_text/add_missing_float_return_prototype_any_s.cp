typedef unsigned int u32;
typedef signed int s32;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    u8 pad0[6];
    u16 flags;
    u8 pad1[0x40 - 8];
    Vec m40;
    u8 pad2[0x70 - 0x4C];
    Vec m70;
    u8 pad3[0xA8 - 0x7C];
    void *obj;
    u8 pad4[0xB1 - 0xAC];
    u8 f80 : 1;
    u8 f40 : 1;
    u8 f20 : 1;
    u8 f10 : 1;
    u8 f08 : 1;
    u8 f04 : 1;
    u8 f02 : 1;
    u8 f01 : 1;
    u8 pad5[0xC0 - 0xB2];
} Node;

typedef struct Ctx Ctx;
struct Ctx {
    u8 pad0[0xC0];
    Node *list;
    s8 count;
    u8 pad1[3];
    void (*cb)(Ctx *);
};

extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A6DC;
extern const f32 lbl_8038A728;

extern "C" u32 fn_8001DA20(u32, u32);
extern "C" u32 fn_8002045C(u32, u32);
extern "C" f32 fn_80070990(void *, u32, f32);
extern "C" u32 fn_8015D214(u32);
extern "C" u32 fn_801621B0(void *, f32);

extern "C" void fn_801217BC(Ctx *c) {
    Vec b __attribute__((aligned(16)));
    Vec a __attribute__((aligned(16)));
    Node *n;
    s32 i;
    f32 t;

    n = (*c).list;
    fn_8001DA20(0, (u32)&b);
    fn_8002045C((u32)&b, (u32)&b);
    for (i = 0; i < c->count; i++, n++) {
        if (!(n->flags & 1)) {
            continue;
        }
        /* add `extern f32 fn_80070990(s32);` at file scope if retail shows a bare `bl` with no conversion */
        t = fn_80070990(n->obj, (u32)&n->m40, lbl_8038A6DC);
        if ((t <= lbl_8038A6D8) != 0) {
            n->f04 = 0;
        } else {
            fn_8002045C((u32)&a, (u32)&n->m70);
            if (a.z <= b.z) {
                t = lbl_8038A728;
            }
            fn_8015D214((u32)&n->m40);
            fn_801621B0(n->obj, t);
            n->f04 = 1;
        }
    }
    if (c->cb != 0) {
        c->cb(c);
    }
}
