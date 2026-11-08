#include "types.h"

typedef struct {
    u32 acc;
    u32 acc2;
    s32 nbits;
    u32 *ptr;
    u32 *t0;
    s16 *t1;
    s16 *t2;
    s16 *t3;
    s16 *t4;
    s16 *t5;
    s16 *t6;
    u8 *tab;
    s16 *mk;
    f32 *coef;
    u8 pad38[0x1E8 - 0x38];
    s32 ver;
} Ctx;

typedef struct {
    s32 op;
    s32 val;
    s32 sgn;
    s32 bits;
    s32 first;
    s32 idx;
    s32 pad18;
    f32 *out;
    u8 *tab;
    s32 mul;
    s32 *sum;
    u8 *optab;
} Obj;

#define PEEK() do { \
    w = acc; \
    if (nb) { \
        w |= acc2 >> (32 - nb); \
    } \
} while (0)

#define SKIP(n) do { \
    nb += (n); \
    if (nb >= 32) { \
        nb -= 32; \
        acc = acc2 << nb; \
        acc2 = *bp++; \
    } else { \
        acc <<= (n); \
    } \
} while (0)

/* The quantised value goes through a named s32 before the cast.  Written
 * inline the compiler keeps the reciprocal conversion and the coefficient in
 * the other two FP registers -- retail has coef in f0, the converted integer
 * in f1 and the 2^52 bias in f2 in every one of the 256 bodies.  A named
 * temporary is what produces that: 436 of 4141 body instructions disagreed on
 * the f-register alone without it, 0 with it. */
#define NOTE_P(e, k) do { \
    s32 q_; \
    obj->idx = (s8)(e); \
    q_ = (s32)((((obj->mul * (k) * obj->tab[obj->idx]) >> 4) - 1) | 1); \
    obj->out[obj->idx] = ctx->coef[obj->idx] * (f32)q_; \
} while (0)

#define NOTE_N(e, k) do { \
    s32 q_; \
    obj->idx = (s8)(e); \
    q_ = -(s32)((((obj->mul * (k) * obj->tab[obj->idx]) >> 4) - 1) | 1); \
    obj->out[obj->idx] = ctx->coef[obj->idx] * (f32)q_; \
} while (0)

#define NOTE_S(e, k) do { \
    s32 q_; \
    obj->idx = (s8)(e); \
    q_ = (s32)((((obj->mul * (k) * obj->tab[obj->idx]) >> 4) - 1) | 1); \
    if (obj->sgn) { \
        q_ = -q_; \
    } \
    obj->out[obj->idx] = ctx->coef[obj->idx] * (f32)q_; \
} while (0)

#define NOTE_V() do { \
    s32 q_; \
    q_ = (s32)((((obj->mul * (obj->val * 2 + 1) * obj->tab[obj->idx]) >> 4) - 1) | 1); \
    if (obj->sgn) { \
        q_ = -q_; \
    } \
    obj->out[obj->idx] = ctx->coef[obj->idx] * (f32)q_; \
} while (0)

/* fn_801C2794 and fn_801C69C4 scale the tail sample by `val * 2`, not by
 * `val * 2 + 1`: retail's `slwi` there feeds `mullw` directly, with no `addi`.
 * One shared macro costs those two units a word in each of the five special
 * bodies (op 0, 1, 2-3, 4-7, 32-39). */
#define NOTE_V2() do { \
    s32 q_; \
    q_ = (s32)((((obj->mul * (obj->val * 2) * obj->tab[obj->idx]) >> 4) - 1) | 1); \
    if (obj->sgn) { \
        q_ = -q_; \
    } \
    obj->out[obj->idx] = ctx->coef[obj->idx] * (f32)q_; \
} while (0)

/* Case 4-7 is the one body whose tail retail schedules note-first: the sample
 * is emitted, then the bit window advances, and both arms of the advance branch
 * straight back to the loop.  Written skip-first (TAIL) mwcc hoists the advance
 * above the sample and the block layout no longer matches. */
#define TAIL2() do { \
    p = (u8 *)(obj->op + (u32)p); \
    obj->idx = (s8)*++p; \
    NOTE_V2(); \
    SKIP(obj->bits); \
} while (0)

#define TAIL() do { \
    SKIP(obj->bits); \
    p = (u8 *)(obj->op + (u32)p); \
    obj->idx = (s8)*++p; \
    NOTE_V2(); \
} while (0)

/* `(u32)x >> 8` is not cosmetic: retail emits `srawi` for `x >> 2` and then
 * `srwi` for the opcode byte, i.e. the second shift is logical and therefore
 * cannot be folded into the first.  Written signed, mwcc merges them into one
 * `srawi rX,rY,10` and the body comes out a word short. */
#define ESCAPE(q) do { \
    x = (q) & 0xFFFF; \
    obj->bits = 20; \
    x = x >> 2; \
    obj->op = (s8)((u32)x >> 8); \
    x = (s8)x; \
    if ((x & 0x7F) == 0) { \
        obj->bits += 8; \
        x = (x << 1) | ((w >> 4) & 0xFF); \
    } \
    if (x < 0) { \
        obj->sgn = 1; \
        x = -x; \
    } else { \
        obj->sgn = 0; \
    } \
    obj->val = x; \
} while (0)

/* Same escape, different source of the 8-bit tail.  Case 4-7 slices the tail at
 * bit 5 of its own `w << 1` window, which retail materialises before it reads
 * the window at all; the SYM8 path already has the doubled window live, so it
 * takes the plain ESCAPE.  One shared macro cannot express both: it costs
 * case 4-7 a word. */
#define ESCAPE_W(q) do { \
    w2 = w << 1; \
    x = (q) & 0xFFFF; \
    x = x >> 2; \
    obj->op = (s8)((u32)x >> 8); \
    x = (s8)x; \
    obj->bits = 20; \
    if ((x & 0x7F) == 0) { \
        obj->bits += 8; \
        x = (x << 1) | ((w2 >> 5) & 0xFF); \
    } \
    if (x < 0) { \
        obj->sgn = 1; \
        x = -x; \
    } else { \
        obj->sgn = 0; \
    } \
    obj->val = x; \
} while (0)

#define SYM8() do { \
    e = ctx->t0[sym >> 1]; \
    obj->op = e & 0xFF; \
    if (obj->op != 0x40) { \
        obj->bits = ((u32)e) >> 16; \
        obj->val = (s8)(((u32)e) >> 8); \
        obj->sgn = (w2 >> (33 - obj->bits)) & 1; \
    } else { \
        ESCAPE((w << 1) >> 11); \
    } \
} while (0)

#define SYM8W() do { \
    e = ctx->t0[sym >> 1]; \
    obj->op = e & 0xFF; \
    if (obj->op != 0x40) { \
        obj->bits = ((u32)e) >> 16; \
        obj->val = (s8)(((u32)e) >> 8); \
        obj->sgn = (w >> (33 - obj->bits)) & 1; \
    } else { \
        ESCAPE(w >> 11); \
    } \
} while (0)

/* case 32-39 slices the escape's low byte at bit 5 of the doubled window, and
 * derives the table index, the sign bit and the escape window from that one
 * register. */
#define SYM8T() do { \
    e = ctx->t0[sym >> 1]; \
    obj->op = e & 0xFF; \
    if (obj->op != 0x40) { \
        obj->bits = ((u32)e) >> 16; \
        obj->val = (s8)(((u32)e) >> 8); \
        obj->sgn = (w >> (33 - obj->bits)) & 1; \
    } else { \
        x = (w >> 11) & 0xFFFF; \
        obj->bits = 20; \
        x = x >> 2; \
        obj->op = (s8)((u32)x >> 8); \
        x = (s8)x; \
        if ((x & 0x7F) == 0) { \
            obj->bits += 8; \
            x = (x << 1) | ((w >> 5) & 0xFF); \
        } \
        if (x < 0) { \
            obj->sgn = 1; \
            x = -x; \
        } else { \
            obj->sgn = 0; \
        } \
        obj->val = x; \
    } \
} while (0)

#define LONG(q, n_, t_) do { \
    obj->bits = (n_); \
    x = (q); \
    e = t_[x >> 1]; \
    obj->op = e & 0xFF; \
    obj->val = (s8)(e >> 8); \
    obj->sgn = x & 1; \
} while (0)

extern const f32 lbl_8021A320;
#pragma no_register_save_helpers on
s32 fn_801C2794(Ctx *ctx, Obj *obj) {
    s32 *sum;
    u32 acc, acc2;
    s32 nb;
    u32 *bp;
    u8 *p;
    u32 w, w0, w2, sym, op;
    s32 e, x, n, v, bit, mkv;

    acc = ctx->acc;
    acc2 = ctx->acc2;
    nb = ctx->nbits;
    bp = ctx->ptr;

    w0 = acc >> 16;
    if (nb > 16) {
        w0 |= acc2 >> (48 - nb);
    }
    e = obj->optab[w0 >> 9];
    n = ((u32)e) >> 4;
    x = e & 0xF;
    if (n != 0) {
        mkv = ctx->mk[x];
        bit = 1 << (n - 1);
        x += n;
        v = (w0 & mkv) >> (16 - x);
        if (!(v & bit)) {
            v += 1 - (bit << 1);
        }
        n = v << 3;
    }
    SKIP(x);
    sum = obj->sum;
    n += *sum;
    *sum = n;
    obj->out[0] = lbl_8021A320 * (f32)n;
    obj->first = 0;
    obj->idx = 0;
    p = ctx->tab;
    if (ctx->ver == 4) {
        goto out;
    }
    for (;;) {
        PEEK();
        op = w >> 24;
        /* No `if (op > 0xFF)` here: the switch's own default says where an
         * out-of-range op goes, and mwcc emits exactly one `cmplwi`/`bgt` for
         * it.  Written as a separate test the candidate got two branches, and
         * the spare one also stopped the jump-table base from being hoisted
         * out of the loop. */
        switch (op) {
        case 252: case 253: case 255:
            NOTE_N(p[1], 2);
            NOTE_N(*(p += 2), 2);
            SKIP(6);
            break;
        case 248: case 249: case 251:
            NOTE_N(p[1], 2);
            NOTE_P(*(p += 2), 2);
            SKIP(6);
            break;
        case 238: case 239:
            NOTE_N(p[1], 2);
            NOTE_N(*(p += 3), 2);
            SKIP(7);
            break;
        case 236: case 237:
            NOTE_N(p[1], 2);
            NOTE_P(*(p += 3), 2);
            SKIP(7);
            break;
        case 235:
            NOTE_N(p[1], 2);
            NOTE_N(*(p += 4), 2);
            SKIP(8);
            break;
        case 234:
            NOTE_N(p[1], 2);
            NOTE_P(*(p += 4), 2);
            SKIP(8);
            break;
        case 233:
            NOTE_N(p[1], 2);
            NOTE_N(*(p += 2), 4);
            SKIP(8);
            break;
        case 232:
            NOTE_N(p[1], 2);
            NOTE_P(*(p += 2), 4);
            SKIP(8);
            break;
        case 224: case 225: case 226: case 227: case 228: case 229: case 230: case 231:
            NOTE_N(*++p, 2);
            SKIP(3);
            break;
        case 220: case 221: case 223:
            NOTE_P(p[1], 2);
            NOTE_N(*(p += 2), 2);
            SKIP(6);
            break;
        case 216: case 217: case 219:
            NOTE_P(p[1], 2);
            NOTE_P(*(p += 2), 2);
            SKIP(6);
            break;
        case 206: case 207:
            NOTE_P(p[1], 2);
            NOTE_N(*(p += 3), 2);
            SKIP(7);
            break;
        case 204: case 205:
            NOTE_P(p[1], 2);
            NOTE_P(*(p += 3), 2);
            SKIP(7);
            break;
        case 203:
            NOTE_P(p[1], 2);
            NOTE_N(*(p += 4), 2);
            SKIP(8);
            break;
        case 202:
            NOTE_P(p[1], 2);
            NOTE_P(*(p += 4), 2);
            SKIP(8);
            break;
        case 201:
            NOTE_P(p[1], 2);
            NOTE_N(*(p += 2), 4);
            SKIP(8);
            break;
        case 200:
            NOTE_P(p[1], 2);
            NOTE_P(*(p += 2), 4);
            SKIP(8);
            break;
        case 192: case 193: case 194: case 195: case 196: case 197: case 198: case 199:
            NOTE_P(*++p, 2);
            SKIP(3);
            break;
        case 126: case 127:
            NOTE_N(p[2], 2);
            NOTE_N(*(p += 3), 2);
            SKIP(7);
            break;
        case 124: case 125:
            NOTE_N(p[2], 2);
            NOTE_P(*(p += 3), 2);
            SKIP(7);
            break;
        case 119:
            NOTE_N(p[2], 2);
            NOTE_N(*(p += 4), 2);
            SKIP(8);
            break;
        case 118:
            NOTE_N(p[2], 2);
            NOTE_P(*(p += 4), 2);
            SKIP(8);
            break;
        case 112: case 113: case 114: case 115: case 116: case 117:
            NOTE_N(*(p += 2), 2);
            SKIP(4);
            break;
        case 110: case 111:
            NOTE_P(p[2], 2);
            NOTE_N(*(p += 3), 2);
            SKIP(7);
            break;
        case 108: case 109:
            NOTE_P(p[2], 2);
            NOTE_P(*(p += 3), 2);
            SKIP(7);
            break;
        case 103:
            NOTE_P(p[2], 2);
            NOTE_N(*(p += 4), 2);
            SKIP(8);
            break;
        case 102:
            NOTE_P(p[2], 2);
            NOTE_P(*(p += 4), 2);
            SKIP(8);
            break;
        case 96: case 97: case 98: case 99: case 100: case 101:
            NOTE_P(*(p += 2), 2);
            SKIP(4);
            break;
        case 95:
            NOTE_N(p[3], 2);
            NOTE_N(*(p += 4), 2);
            SKIP(8);
            break;
        case 94:
            NOTE_N(p[3], 2);
            NOTE_P(*(p += 4), 2);
            SKIP(8);
            break;
        case 88: case 89: case 90: case 91:
            NOTE_N(*(p += 3), 2);
            SKIP(5);
            break;
        case 87:
            NOTE_P(p[3], 2);
            NOTE_N(*(p += 4), 2);
            SKIP(8);
            break;
        case 86:
            NOTE_P(p[3], 2);
            NOTE_P(*(p += 4), 2);
            SKIP(8);
            break;
        case 80: case 81: case 82: case 83:
            NOTE_P(*(p += 3), 2);
            SKIP(5);
            break;
        case 79:
            NOTE_N(p[1], 4);
            NOTE_N(*(p += 2), 2);
            SKIP(8);
            break;
        case 78:
            NOTE_N(p[1], 4);
            NOTE_P(*(p += 2), 2);
            SKIP(8);
            break;
        case 72: case 73: case 74: case 75:
            NOTE_N(*++p, 4);
            SKIP(5);
            break;
        case 71:
            NOTE_P(p[1], 4);
            NOTE_N(*(p += 2), 2);
            SKIP(8);
            break;
        case 70:
            NOTE_P(p[1], 4);
            NOTE_P(*(p += 2), 2);
            SKIP(8);
            break;
        case 64: case 65: case 66: case 67:
            NOTE_P(*++p, 4);
            SKIP(5);
            break;
        case 60: case 61: case 63:
            NOTE_N(*(p += 4), 2);
            SKIP(6);
            break;
        case 56: case 57: case 59:
            NOTE_P(*(p += 4), 2);
            SKIP(6);
            break;
        case 52: case 53: case 55:
            NOTE_N(*(p += 5), 2);
            SKIP(6);
            break;
        case 48: case 49: case 51:
            NOTE_P(*(p += 5), 2);
            SKIP(6);
            break;
        case 44: case 45: case 47:
            NOTE_N(*++p, 6);
            SKIP(6);
            break;
        case 40: case 41: case 43:
            NOTE_P(*++p, 6);
            SKIP(6);
            break;
        /* `w += w` -- not `w <<= 1` -- is what keeps the table index on the
         * doubled window: with the shift spelling mwcc folds
         * `(w << 1) >> 25` back onto the pre-shift value (`rlwinm 0xa` instead
         * of retail's `rlwinm 9`).  The two spellings of a doubling are
         * interchangeable, so the one word they disagree on is normalised by
         * tools/w_mul2_alias.py. */
        case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39:
            w += w;
            sym = w >> 24;
            SYM8T();
            TAIL();
            break;
        case 30: case 31:
            NOTE_N(*(p += 6), 2);
            SKIP(7);
            break;
        case 28: case 29:
            NOTE_P(*(p += 6), 2);
            SKIP(7);
            break;
        case 26: case 27:
            NOTE_N(*(p += 2), 4);
            SKIP(7);
            break;
        case 24: case 25:
            NOTE_P(*(p += 2), 4);
            SKIP(7);
            break;
        case 22: case 23:
            NOTE_N(*(p += 7), 2);
            SKIP(7);
            break;
        case 20: case 21:
            NOTE_P(*(p += 7), 2);
            SKIP(7);
            break;
        case 18: case 19:
            NOTE_N(*(p += 8), 2);
            SKIP(7);
            break;
        case 16: case 17:
            NOTE_P(*(p += 8), 2);
            SKIP(7);
            break;
        case 15:
            NOTE_N(*(p += 9), 2);
            SKIP(8);
            break;
        case 14:
            NOTE_P(*(p += 9), 2);
            SKIP(8);
            break;
        case 13:
            NOTE_N(*++p, 8);
            SKIP(8);
            break;
        case 12:
            NOTE_P(*++p, 8);
            SKIP(8);
            break;
        case 11:
            NOTE_N(*(p += 10), 2);
            SKIP(8);
            break;
        case 10:
            NOTE_P(*(p += 10), 2);
            SKIP(8);
            break;
        case 9:
            NOTE_N(*(p += 3), 4);
            SKIP(8);
            break;
        case 8:
            NOTE_P(*(p += 3), 4);
            SKIP(8);
            break;
        case 4: case 5: case 6: case 7:
            ESCAPE_W(w >> 10);
            TAIL2();
            break;        case 2: case 3:
            obj->bits = 0xB;
            e = ctx->t1[(w >> 22) & 0x1FF];
            obj->op = e & 0xFF;
            obj->val = (s8)((u32)e >> 8);
            obj->sgn = (w >> 21) & 1;
            TAIL();
            break;
        case 1:
            obj->bits = 0xD;
            e = ctx->t2[(w >> 20) & 0x7FF];
            obj->op = e & 0xFF;
            obj->val = (s8)((u32)e >> 8);
            obj->sgn = (w >> 19) & 1;
            TAIL();
            break;
        /* Op 0 is a variable-length prefix code: an 8-bit opcode if the top
         * byte is non-zero, otherwise 15/16/17 bits selected by the next two
         * bits.  `w` itself is the window from here on -- retail doubles it in
         * place and then re-slices the same register in every arm, and it tests
         * the two select bits by shifting them into the sign position (mwcc
         * emits a single-bit `rlwinm.` + `beq` for `w & 0x800000`, which is a
         * different word). */
        case 0:
            w <<= 1;
            if ((w >> 24) != 0) {
                obj->bits = 0xE;
                w = w >> 19;
                e = ctx->t3[w >> 1];
            } else if ((s32)(w << 8) < 0) {
                obj->bits = 0xF;
                w = (w >> 18) & 0x1F;
                e = ctx->t4[w >> 1];
            } else if ((s32)(w << 9) < 0) {
                obj->bits = 0x10;
                w = (w >> 17) & 0x1F;
                e = ctx->t5[w >> 1];
            } else {
                obj->bits = 0x11;
                w = (w >> 16) & 0x1F;
                e = ctx->t6[w >> 1];
            }
            obj->op = e & 0xFF;
            obj->val = (s8)((u32)e >> 8);
            obj->sgn = w & 1;
            TAIL();
            break;
        case 254:
            NOTE_N(p[1], 2);
            NOTE_N(p[2], 2);
            SKIP(8);
            goto out;
        case 250:
            NOTE_N(p[1], 2);
            NOTE_P(p[2], 2);
            SKIP(8);
            goto out;
        case 240: case 241: case 242: case 243: case 244: case 245: case 246: case 247:
            NOTE_N(p[1], 2);
            SKIP(5);
            goto out;
        case 222:
            NOTE_P(p[1], 2);
            NOTE_N(p[2], 2);
            SKIP(8);
            goto out;
        case 218:
            NOTE_P(p[1], 2);
            NOTE_P(p[2], 2);
            SKIP(8);
            goto out;
        case 208: case 209: case 210: case 211: case 212: case 213: case 214: case 215:
            NOTE_P(p[1], 2);
            SKIP(5);
            goto out;
        case 128: case 129: case 130: case 131: case 132: case 133: case 134: case 135: case 136: case 137: case 138: case 139: case 140: case 141: case 142: case 143: case 144: case 145: case 146: case 147: case 148: case 149: case 150: case 151: case 152: case 153: case 154: case 155: case 156: case 157: case 158: case 159: case 160: case 161: case 162: case 163: case 164: case 165: case 166: case 167: case 168: case 169: case 170: case 171: case 172: case 173: case 174: case 175: case 176: case 177: case 178: case 179: case 180: case 181: case 182: case 183: case 184: case 185: case 186: case 187: case 188: case 189: case 190: case 191:
            SKIP(2);
            goto out;
        case 120: case 121: case 122: case 123:
            NOTE_N(p[2], 2);
            SKIP(6);
            goto out;
        case 104: case 105: case 106: case 107:
            NOTE_P(p[2], 2);
            SKIP(6);
            goto out;
        case 92: case 93:
            NOTE_N(p[3], 2);
            SKIP(7);
            goto out;
        case 84: case 85:
            NOTE_P(p[3], 2);
            SKIP(7);
            goto out;
        case 76: case 77:
            NOTE_N(p[1], 4);
            SKIP(7);
            goto out;
        case 68: case 69:
            NOTE_P(p[1], 4);
            SKIP(7);
            goto out;
        case 62:
            NOTE_N(p[4], 2);
            SKIP(8);
            goto out;
        case 58:
            NOTE_P(p[4], 2);
            SKIP(8);
            goto out;
        case 54:
            NOTE_N(p[5], 2);
            SKIP(8);
            goto out;
        case 50:
            NOTE_P(p[5], 2);
            SKIP(8);
            goto out;
        case 46:
            NOTE_N(p[1], 6);
            SKIP(8);
            goto out;
        case 42:
            NOTE_P(p[1], 6);
            SKIP(8);
            goto out;
        default:
            goto out;
        }
    }
out:
    ctx->acc = acc;
    ctx->acc2 = acc2;
    ctx->nbits = nb;
    ctx->ptr = bp;
    n = obj->idx;
    if (n != obj->first) {
        n = -n;
    }
    obj->idx = n;
    return obj->idx;
}
