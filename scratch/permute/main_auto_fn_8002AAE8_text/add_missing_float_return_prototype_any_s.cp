#include "types.h"

typedef struct {
    u32 p0;      // 0x00
    u32 p1;      // 0x04
    u8 pad08[8];
    u8 sub10[0xC];  // 0x10
    u32 f1C;     // 0x1C
} Out;

typedef struct {
    u8 pad0[4];
    f32 f04;     // 0x04
} In;

extern "C" f32 lbl_803871E8;
extern "C" u8 lbl_80223480[];

extern "C" f32 fn_80066520(In *in, void *buf, u32 a, u32 b);
extern "C" void fn_8015D214(void *p);
extern "C" void fn_8015EAE8(void *dst, u8 *src);
extern "C" void fn_800319F0(void *a, void *b, void *c);
extern "C" void fn_8015DE64(void);
extern "C" void fn_8015EA1C(void *dst, In *src);

extern "C" s32 fn_8002AAE8(Out *out, In *in, u32 a, f32 f) {
    __declspec(align(16)) u8 buf[0x34];
    u8 tmp20[0x10];
    u32 t10;
    u8 t14[0xC];
    f32 v;
    u8 *r;

    /* add `extern f32 fn_80066520(s32);` at file scope if retail shows a bare `bl` with no conversion */
    v = fn_80066520(in, buf, a, 0x40C);
    if (v < in->f04 - f) {
        out->p0 = 0;
        if (out->p0) out->p1 = 0;
        if (*(s16 *)(buf + 6) == 0x1F && in->f04 - v < lbl_803871E8) {
            return 0x1F;
        }
        return 0;
    }
    r = *(u8 **)(buf + 0x30);
    if (r == 0) {
        out->p0 = 0;
        if (out->p0) out->p1 = 0;
        return *(s16 *)(buf + 6);
    }
    fn_8015D214(r + 0x40);
    fn_8015EAE8(tmp20, lbl_80223480);
    fn_800319F0(t14, &t10, tmp20);
    out->f1C = t10;
    fn_8015DE64();
    fn_8015EA1C(out->sub10, in);
    out->p0 = (u32)r;
    if (r != 0) {
        out->p1 = *(u32 *)r;
    }
    return *(s16 *)(buf + 6);
}
