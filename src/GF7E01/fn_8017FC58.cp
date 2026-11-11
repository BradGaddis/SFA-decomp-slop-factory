#include "types.h"

typedef struct Buf {
    u8    pad[8];
    u8   *cur;
} Buf;

typedef union FU {
    f32 f;
    u32 u;
} FU;

typedef struct Ctx {
    void *p;
    u32   a;
    u32   t0;
    u32   dt;
} Ctx;

extern "C" u32 fn_8017528C();
extern "C" void fn_801884DC(u32 arg0, u32 arg1);
extern "C" void fn_8018898C(u32 arg0, u32 arg1);
extern "C" void fn_8018507C(u32 arg0, u32 arg1, u32 arg2);
extern "C" void fn_801818A4();
extern "C" void fn_80176834(Ctx *arg0, u32 arg1, u32 arg2, f32 arg3);

extern Buf *lbl_80386AF0;
extern u32 lbl_80386A6C;
extern u32 lbl_80386AD0;
__declspec(section ".data") extern u8 lbl_802FA1B0[];
__declspec(section ".data") extern u8 lbl_802FA0B0[];
__declspec(section ".data") extern u8 lbl_802FC900[];
extern const f32 lbl_8038AE70;
extern const f32 lbl_8038AE74;
extern const f32 lbl_8038AE7C;

extern "C" u32 fn_8017FC58(u32 arg0, u32 arg1) {
    u8 *src = (u8 *)arg0;
    u8 *p;
    FU cv;
    Ctx ctx;
    f32 k;
    f32 thresh;
    s8 a;
    s8 b;
    s8 c;
    s8 d;
    u32 i;

    ctx.t0 = fn_8017528C();
    fn_801884DC((u32)lbl_802FA1B0, 1U);
    fn_8018898C((u32)lbl_802FA0B0, 0U);
    if (lbl_80386A6C != 0U) {
        fn_8018507C(0U, 0U, 0U);
    } else {
        fn_8018507C(1U, 3U, 1U);
    }
    p = lbl_80386AF0->cur;
    lbl_80386AF0->cur = p + 1;
    *p = 0xB0;
    p = lbl_80386AF0->cur;
    lbl_80386AF0->cur = p + 2;
    *(u16 *)p = (u16)arg1;
    k = lbl_8038AE7C;
    thresh = lbl_8038AE74;
    for (i = 0; i < arg1; i++) {
            cv.f = *(f32 *)(src + 0);
            p = lbl_80386AF0->cur;
            lbl_80386AF0->cur = p + 4;
            *(u32 *)p = cv.u;
            cv.f = *(f32 *)(src + 4);
            p = lbl_80386AF0->cur;
            lbl_80386AF0->cur = p + 4;
            *(u32 *)p = cv.u;
            cv.f = *(f32 *)(src + 8);
            p = lbl_80386AF0->cur;
            lbl_80386AF0->cur = p + 4;
            *(u32 *)p = cv.u;
            a = (s8)(k * *(f32 *)(src + 0x10));
            b = (s8)(k * *(f32 *)(src + 0x14));
            c = (s8)(k * *(f32 *)(src + 0x18));
            if (*(f32 *)(src + 0x1C) > thresh) {
                d = -1;
            } else {
                d = (s8)(k * *(f32 *)(src + 0x1C));
            }
            src += 0x20;
            p = lbl_80386AF0->cur;
            lbl_80386AF0->cur = p + 1;
            *p = a;
            p = lbl_80386AF0->cur;
            lbl_80386AF0->cur = p + 1;
            *p = b;
            p = lbl_80386AF0->cur;
            lbl_80386AF0->cur = p + 1;
            *p = c;
            p = lbl_80386AF0->cur;
            lbl_80386AF0->cur = p + 1;
            *p = d;
    }
    fn_801818A4();
    ctx.dt = fn_8017528C() - ctx.t0;
    ctx.p = lbl_802FC900;
    ctx.a = lbl_80386AD0;
    fn_80176834(&ctx, 2U, 2U, lbl_8038AE70);
    return 0U;
}
