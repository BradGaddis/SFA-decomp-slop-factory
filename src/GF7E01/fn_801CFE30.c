#include "types.h"

typedef struct {
    u8 pad00[0x10];
    s64 f10;
    s64 f18;
    u8 pad20[8];
    s32 f28;
    u8 pad2c[4];
    s32 f30;
    u8 pad34[4];
    s32 f38;
} Ctx;

extern s32 fn_801D946C(void *arg0, u32 arg1);
extern u32 fn_801CF6F0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5);

u32 fn_801CFE30(u32 arg0, u32 arg1, u32 arg2, u32 arg3, s64 t) {
    Ctx *ctx;
    s32 t3;
    s32 cmp;
    s64 v;

    if (fn_801D946C((void *) arg0, 6) == 0) {
        return 1;
    }
    ctx = *(Ctx **) (arg0 + 0x1F74);
    if (ctx->f38 == -1) {
        ctx->f38 = (s32) arg1;
    }
    if (ctx->f30 == -1) {
        ctx->f30 = (s32) arg1;
    }
    t3 = fn_801D946C((void *) arg0, 0x1E);
    if (t3 != -1) {
        if (fn_801D946C((void *) arg0, 0x37) != 0) {
            cmp = (s32) arg1 < ctx->f28;
        } else {
            cmp = (u32) arg1 == (u32) ctx->f30;
        }
        if (cmp != 0) {
            ctx->f38 = t3;
        }
    }
    ctx->f28 = (s32) arg1;
    if (ctx->f38 != (s32) arg1) {
        return 1;
    }
    if (t >= 0) {
        v = ctx->f10;
        if (t < v) {
            v = t;
        }
        ctx->f10 = v;
        v = ctx->f18;
        if (t < v) {
            v = t;
        }
        ctx->f18 = v;
    }
    return fn_801CF6F0(arg0, *(u32 *) (arg0 + 0x1F84), arg2, arg3,
                       (u32) (t >> 32), (u32) t);
}
