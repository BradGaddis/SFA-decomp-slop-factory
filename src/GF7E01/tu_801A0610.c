#include "types.h"

__declspec(section ".rodata") extern f64 lbl_802172D0;
__declspec(section ".rodata") extern f64 lbl_802172D8;
__declspec(section ".data") extern s32 lbl_802971A0;

#define MAXGE(a, b) ((a) >= (b) ? (a) : (b))
#define MINGT(a, b) ((a) > (b) ? (b) : (a))
#define MINGE(a, b) ((a) >= (b) ? (b) : (a))
#define MAXGT(a, b) ((a) > (b) ? (a) : (b))
#define MNLT(a, b) ((a) < (b) ? (a) : (b))
#define CLAMPA(x) MINGT(MAXGE((x), -0x8000), 0x7FFF)
#define CLAMPC(x) MINGE(MAXGT((x), -0x8000), 0x7FFF)

typedef struct Voice {
    u8 unk00[0x04];
    s16 coef0;
    s16 coef1;
    s16 hist0;
    s16 hist1;
    u8 unk0C[0x08];
    s32 order;
    s16 hist[32];
    u8 quant[0x20];
    s32 peak;
    s16 step;
    u8 unk7E[0x02];
    f64 gain;
    struct Voice *next;
} Voice;

typedef struct Ctx {
    u8 unk000[0x44];
    s32 count;
    u8 unk048[0x0C];
    s32 bits;
    u8 unk058[0x28];
    Voice *chan[2];
    s16 cfg0[2];
    s16 cfg1[32];
} Ctx;

void fn_801A0610(Ctx *ctx, s32 ch) {
    s16 *out0;
    s16 *out1;
    s16 *out2;
    Voice *voice;
    u8 *pack;
    s32 i;
    s32 pos;
    s32 n;
    s32 v;
    s32 t;
    s32 b;
    s32 q;
    s32 qc;

    out0 = (s16 *)((u8 *)ctx + (ch << 6) + 0x110);
    out1 = (s16 *)((u8 *)ctx + (ch << 6) + 0x190);
    out2 = (s16 *)((u8 *)ctx + (ch << 6) + 0x210);
    pack = (u8 *)((u8 *)ctx + (ch << 4) + 0x2A8);
    pack = pack - 1;
    voice = ctx->chan[ch];
    n = 8 / ctx->bits;
    pos = 0;
    for (i = 0; i < ctx->count; i++) {
        if (voice == 0) {
            v = 0;
        } else {
            v = voice->hist[i];
        }
        out0[i] = (s16)v;
        t = (s32)(voice->gain * (f64)out0[i]);
        b = CLAMPA(t);
        out1[i] = (s16)b;
        if (out1[i] < 0) {
            q = (b - 0x924) / 4681;
        } else {
            q = (b + 0x924) / 4681;
        }
        qc = MNLT(MAXGE(q, -8), 7);
        t = (s32)(voice->gain * (f64)(qc * voice->step));
        b = CLAMPA(t);
        out2[i] = (s16)b;
        if (i % n == 0) {
            pos = 1;
            *++pack = 0;
        }
        *pack |= (s8)((((u8)(qc << (8 - ctx->bits))) >> (8 - ctx->bits)) << (ctx->bits * (n - pos)));
        pos++;
    }
}

s32 fn_801A0844(Ctx *ctx, s32 ch) {
    s16 *src;
    Voice *voice;
    Voice *link;
    s32 i;
    s32 j;
    s32 v;
    s32 t;
    s32 b;
    s32 q;
    s32 qc;
    s32 a;

    voice = ctx->chan[ch];
    src = (s16 *)((u8 *)ctx + ((ch << 6) + 0x90));
    link = voice->next;
    voice->hist0 = ctx->cfg0[ch];
    voice->hist1 = ctx->cfg1[ch];
    for (i = 0; i < ctx->count; i++) {
        s16 smp = src[i];
        if (i == 0) {
            for (j = 0; j < voice->order; j++) {
                voice->hist[j] = 0;
            }
            voice->peak = 0;
        }
        if (voice != 0) {
            s16 s;
            s32 pred = smp - ((voice->coef0 * voice->hist0) >> 12)
                            - ((voice->coef1 * voice->hist1) >> 12);
            b = CLAMPA(pred);
            s = b;
            voice->hist[i] = s;
            a = s < 0 ? -s : s;
            if (a > voice->peak) {
                voice->peak = s < 0 ? -s : s;
            }
            voice->hist1 = voice->hist0;
            voice->hist0 = smp;
        }
    }
    t = (voice->peak - 1) / 7 + 1;
    a = lbl_802971A0;
    if (t < a) {
        b = t;
    } else {
        b = a;
    }
    if (b > 1) {
        if (t < a) {
            a = t;
        }
    } else {
        a = 1;
    }
    voice->step = a;
    if (voice->peak == 0) {
        voice->gain = lbl_802172D8;
    } else {
        voice->gain = lbl_802172D8 / (f64)voice->peak;
    }
    link = voice->next;
    link->hist0 = ctx->cfg0[ch];
    link->hist1 = ctx->cfg1[ch];
    for (i = 0; i < ctx->count; i++) {
        s16 smp = src[i];
        voice->hist0 = link->hist0;
        voice->hist1 = link->hist1;
        if (i == 0) {
            for (j = 0; j < voice->order; j++) {
                voice->hist[j] = 0;
            }
            voice->peak = 0;
        }
        if (voice != 0) {
            s16 s;
            s32 pred = smp - ((voice->coef0 * voice->hist0) >> 12)
                            - ((voice->coef1 * voice->hist1) >> 12);
            b = CLAMPA(pred);
            s = b;
            voice->hist[i] = s;
            a = s < 0 ? -s : s;
            if (a > voice->peak) {
                voice->peak = s < 0 ? -s : s;
            }
            voice->hist1 = voice->hist0;
            voice->hist0 = smp;
        }
        if (voice == 0) {
            v = 0;
        } else {
            v = voice->hist[i];
        }
        t = (s32)(voice->gain * (f64)v);
        b = CLAMPA(t);
        if (b < 0) {
            q = (b - 0x924) / 4681;
        } else {
            q = (b + 0x924) / 4681;
        }
        qc = MNLT(MAXGE(q, -8), 7);
        voice->quant[i] = (u8)qc;
        t = (s16)(qc * voice->step);
        b = CLAMPA(t);
        link = voice->next;
        if (link != 0) {
            s32 sum = ((link->coef0 * link->hist0) + (link->coef1 * link->hist1)) >> 12;
            s32 val = (s16)b + sum;
            link->hist1 = link->hist0;
            link->hist0 = CLAMPC(val);
        }
    }
    return 0;
}