#include "types.h"

typedef struct {
    void *p;
    u8 pad[0x18];
    f32 f;
    u8 pad2[0xc];
} Ctx;

extern void fn_80177F4C(Ctx *, void *);
extern void fn_80179A94(s32, Ctx *, s32, void *);
extern void fn_8017A544(void *, void *, Ctx *);
extern void fn_8015CD34(void);
extern void fn_8015CD98(void);
extern void fn_8015D25C(void *);
extern void *fn_8015D214(void *);
extern void fn_8015DE64(void *);
extern const f32 lbl_80388F78;
extern void memcpy(void *, void *, u32);

extern "C" void fn_800B0340(void *arg0, void *arg1, void *arg2, void *arg3) {
    Ctx sp8;
    s32 n;
    u32 i;
    u8 *dst;
    u8 *src;

    fn_80177F4C(&sp8, arg0);
    sp8.f = lbl_80388F78;
    n = ((s32) *(u16 *) ((u8 *) sp8.p + 2)) >> 1;
    fn_80179A94((s32) arg3, &sp8, 0, sp8.p);
    fn_8017A544(arg2, arg3, &sp8);
    src = (u8 *) arg2;
    dst = (u8 *) arg2;
    for (i = 0; i < (u32) n; i++) {
        memcpy(dst, src + 0x40, 0x40);
        src += 0x80;
        dst += 0x40;
    }
    fn_8015CD34();
    dst = (u8 *) arg2;
    src = (u8 *) arg1;
    for (i = 0; i < (u32) n; i++) {
        fn_8015DE64(fn_8015D214(dst));
        fn_8015D25C(src);
        dst += 0x40;
        src += 0x40;
    }
    fn_8015CD98();
}
