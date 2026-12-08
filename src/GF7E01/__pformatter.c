#include "types.h"

typedef struct Fmt {
    u8 justify;      /* 0x00: 0 = left/space, 1 = right, 2 = zero pad */
    u8 unk01;
    u8 has_prec;     /* 0x02 */
    u8 len_prefix;   /* 0x03 */
    u8 length;       /* 0x04 */
    u8 conv;         /* 0x05 */
    u8 unk06;
    u8 unk07;
    s32 width;       /* 0x08 */
    s32 precision;   /* 0x0c */
} Fmt;

extern void *__va_arg(void *va, int type);
extern s32 strlen(const char *s);
extern char *strchr(const char *s, int c);
extern void *memchr(const void *s, int c, u32 n);
extern s32 wcstombs(char *dst, const void *src, u32 n);
extern char *parse_format_801F8FFC(const char *fmt, void *va, Fmt *out);
extern char *long2str_801F8DA4(s32 val, char *end, Fmt spec);
extern char *longlong2str_801F8A90(s32 lo, s32 hi, char *end, Fmt spec);
extern char *float2str_801F7F10(char *end, Fmt spec, f64 val);
extern char *double2hex_801F8758(char *end, Fmt spec, f64 val);

extern char __stringBase0_8021CB18_[];
extern __declspec(section ".sdata") char __wstringBase0_80385A98_[];

s32 __pformatter_801F779C(u32 (*pfunc)(s32, const char *, u32), s32 arg, const char *fmt, void *va) {
    u8 sp8;
    u8 pad;
    Fmt spec;
    char buf[0x200];
    char *end;
    char *endm1;
    char *p;
    char *s;
    char *q;
    char *np;
    s32 len;
    s32 i;
    s32 total;
    s32 val;
    s32 lo;
    s32 hi;
    u8 c;
    f64 d;

    p = (char *) fmt;
    end = buf + 0x200;
    endm1 = buf + 0x1ff;
    total = 0;
    pad = 0x20;

    while (*p != 0) {
        q = strchr(p, 0x25);
        if (q == 0) {
            len = strlen(p);
            total += len;
            if (len != 0) {
                if (pfunc(arg, p, len) == 0) {
                    return -1;
                }
            }
            return total;
        }
        len = q - p;
        total += len;
        if (len != 0) {
            if (pfunc(arg, p, len) == 0) {
                return -1;
            }
        }
        p = parse_format_801F8FFC(q, va, &spec);
        c = spec.conv;

        if (c == 'h') {
            goto def;
        }
        if (c < 'h') {
            if (c == 'X') {
                goto L_U;
            }
            if (c < 'X') {
                if (c == 'A') {
                    goto L_HEX;
                }
                if (c < 'A') {
                    if (c == '%') {
                        goto L_PCT;
                    }
                    goto def;
                }
                if (c >= 'H') {
                    goto def;
                }
                if (c >= 'E') {
                    goto L_FLT;
                }
                goto def;
            }
            if (c == 'c') {
                goto L_CHR;
            }
            if (c < 'c') {
                if (c == 'a') {
                    goto L_HEX;
                }
                goto def;
            }
            if (c >= 'e') {
                goto L_FLT;
            }
            goto L_D;
        }
        if (c == 't') {
            goto def;
        }
        if (c < 't') {
            if (c == 'o') {
                goto L_U;
            }
            if (c < 'o') {
                if (c >= 'n') {
                    goto L_N;
                }
                if (c >= 'j') {
                    goto def;
                }
                goto L_D;
            }
            if (c >= 's') {
                goto L_S;
            }
            goto def;
        }
        if (c == 'x') {
            goto L_U;
        }
        if (c < 'x') {
            if (c >= 'v') {
                goto def;
            }
            goto L_U;
        }
        if (c == 0xFF) {
            goto def;
        }
        goto def;

    L_D:
        if (spec.length == 3) {
            val = *(s32 *) __va_arg(va, 1);
        } else if (spec.length == 4) {
            np = (char *) __va_arg(va, 2);
            lo = *(s32 *) np;
            hi = *((s32 *) np + 1);
        } else {
            val = *(s32 *) __va_arg(va, 1);
        }
        if (spec.length == 2) {
            val = (s16) val;
        }
        if (spec.length == 1) {
            val = (s8) val;
        }
        if (spec.length == 4) {
            s = longlong2str_801F8A90(lo, hi, end, spec);
        } else {
            s = long2str_801F8DA4(val, end, spec);
        }
        if (s == 0) {
            goto def;
        }
        len = endm1 - s;
        goto emit;

    L_U:
        if (spec.length == 3) {
            val = *(s32 *) __va_arg(va, 1);
        } else if (spec.length == 4) {
            np = (char *) __va_arg(va, 2);
            lo = *(s32 *) np;
            hi = *((s32 *) np + 1);
        } else {
            val = *(s32 *) __va_arg(va, 1);
        }
        if (spec.length == 2) {
            val = (u16) val;
        }
        if (spec.length == 1) {
            val = (u8) val;
        }
        if (spec.length == 4) {
            s = longlong2str_801F8A90(lo, hi, end, spec);
        } else {
            s = long2str_801F8DA4(val, end, spec);
        }
        if (s == 0) {
            goto def;
        }
        len = endm1 - s;
        goto emit;

    L_FLT:
        if (spec.length == 5) {
            d = *(f64 *) __va_arg(va, 3);
        } else {
            d = *(f64 *) __va_arg(va, 3);
        }
        s = float2str_801F7F10(end, spec, d);
        if (s == 0) {
            goto def;
        }
        len = endm1 - s;
        goto emit;

    L_HEX:
        if (spec.length == 5) {
            d = *(f64 *) __va_arg(va, 3);
        } else {
            d = *(f64 *) __va_arg(va, 3);
        }
        s = double2hex_801F8758(end, spec, d);
        if (s == 0) {
            goto def;
        }
        len = endm1 - s;
        goto emit;

    L_S:
        if (spec.length == 6) {
            void *ws;
            ws = *(void **) __va_arg(va, 1);
            if (ws == 0) {
                ws = __wstringBase0_80385A98_;
            }
            if (wcstombs(buf, ws, 0x200) < 0) {
                goto def;
            }
            s = buf;
        } else {
            s = *(char **) __va_arg(va, 1);
        }
        if (s == 0) {
            s = __stringBase0_8021CB18_;
        }
        if (spec.len_prefix != 0) {
            len = *(u8 *) s;
            s++;
            if (spec.has_prec != 0) {
                if (len > spec.precision) {
                    len = spec.precision;
                }
            }
        } else if (spec.has_prec != 0) {
            char *e;
            len = spec.precision;
            e = memchr(s, 0, len);
            if (e != 0) {
                len = e - s;
            }
        } else {
            len = strlen(s);
        }
        goto emit;

    L_CHR:
        s = buf;
        buf[0] = *(u32 *) __va_arg(va, 1);
        len = 1;
        goto emit;

    L_PCT:
        s = buf;
        buf[0] = 0x25;
        len = 1;
        goto emit;

    L_N:
        np = *(char **) __va_arg(va, 1);
        if (spec.length == 2) {
            *(s16 *) np = total;
        } else if (spec.length < 2) {
            if (spec.length == 0) {
                *(s32 *) np = total;
            }
        } else if (spec.length == 4) {
            *((s32 *) np + 1) = total;
            *(s32 *) np = total >> 31;
        } else if (spec.length < 4) {
            *(s32 *) np = total;
        }
        continue;

    def:
        len = strlen(q);
        total += len;
        if (len != 0) {
            if (pfunc(arg, q, len) == 0) {
                return -1;
            }
        }
        return total;

    emit:
        i = len;
        if (spec.justify != 0) {
            pad = 0x20;
            if (spec.justify == 2) {
                pad = 0x30;
            }
            val = *(s8 *) s;
            if ((val == 0x2b || val == 0x2d || val == 0x20) && pad == 0x30) {
                if (pfunc(arg, s, 1) == 0) {
                    return -1;
                }
                s++;
                len--;
            }
            while (i < spec.width) {
                if (pfunc(arg, (const char *) &pad, 1) == 0) {
                    return -1;
                }
                i++;
            }
        }
        if (len != 0) {
            if (pfunc(arg, s, len) == 0) {
                return -1;
            }
        }
        if (spec.justify == 0) {
            while (i < spec.width) {
                sp8 = 0x20;
                if (pfunc(arg, (const char *) &sp8, 1) == 0) {
                    return -1;
                }
                i++;
            }
        }
        total += i;
    }
    return total;
}
