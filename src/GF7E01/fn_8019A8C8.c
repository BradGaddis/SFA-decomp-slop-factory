#include "types.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u32 unk4;
    u32 unk8;
    s8 unkC;
    s8 unkD;
    s8 unkE;
    s8 unkF;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u16 unk1C;
    u16 unk1E;
    u32 unk20;
    u16 unk24;
    u16 unk26;
    u32 unk28;
    u32 unk2C;
    u32 unk30;
    u32 unk34;
    u32 unk38;
    u32 unk3C;
    u32 unk40;
    u32 unk44;
    u32 unk48;
    u32 unk4C;
    u32 unk50;
    u32 unk54;
    u32 unk58;
    u32 unk5C;
    u32 unk60;
    u32 unk64;
    u32 unk68;
    u32 unk6C;
    u32 unk70;
    u32 unk74;
    u32 unk78;
    u32 unk7C;
    u32 unk80;
    u32 unk84;
    u32 unk88;
    u32 unk8C;
    u32 unk90;
    u32 unk94;
    u16 unk98;
    u16 unk9A;
    u16 unk9C;
} Ctx;

extern u8 *fn_8019AAB4(u8 *, u32 *, u32 *, u32 *, u32 *);

s32 fn_8019A8C8(Ctx *ctx, u8 *data, s32 size)
{
    u32 v3;
    u32 v2;
    u32 v1;
    u32 v0;
    u8 *p;
    s16 n;
    s32 err;

    ctx->unk2 = 1;
    if (size < 0x1000) {
        n = 0;
        err = -1;
    } else {
        p = fn_8019AAB4(data, &v0, &v1, &v2, &v3);
        if (p == NULL) {
            err = -1;
        } else {
            n = (s16)(p - data);
            if (n <= 0) {
                err = -1;
            } else {
                ctx->unk14 = v0;
                ctx->unkE = (s8)v1;
                ctx->unkD = (s8)v2;
                ctx->unk18 = v3;
                ctx->unkC = -1;
                ctx->unkF = (s8)((ctx->unkE * ctx->unkD) / 8);
                ctx->unk10 = 1;
                err = 0;
            }
        }
    }
    if (err < 0) {
        return 0;
    }
    ctx->unk1C = 0;
    ctx->unk26 = 0;
    ctx->unk24 = 0;
    ctx->unk34 = 0;
    ctx->unk30 = 0;
    ctx->unk2C = 0;
    ctx->unk28 = 0;
    ctx->unk20 = 0;
    ctx->unk50 = ctx->unkE;
    ctx->unk54 = ctx->unkF;
    ctx->unk58 = ctx->unk10;
    ctx->unk5C = ctx->unk3C;
    ctx->unk60 = ctx->unk40;
    ctx->unk64 = ctx->unk44;
    ctx->unk8C = 0;
    ctx->unk88 = 0;
    ctx->unk98 = 3;
    if (ctx->unkD == 8) {
        ctx->unk9C = 1;
    } else {
        ctx->unk9C = 0;
    }
    return n;
}
