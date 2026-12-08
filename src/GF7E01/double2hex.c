#include "types.h"

typedef struct Fmt {
    u8 type;       /* 0x00 */
    u8 sign;       /* 0x01 */
    u8 unk_02;     /* 0x02 */
    u8 pad;        /* 0x03 */
    u8 unk_04;     /* 0x04 */
    u8 conv;       /* 0x05 */
    u8 unk_06[2];  /* 0x06 */
    s32 width;     /* 0x08 */
    s32 count;     /* 0x0C */
} Fmt;

extern char *long2str_801F8DA4(s32 value, char *end, Fmt fmt);
extern char *fn_801FA8E4(char *dst, char *src);
extern void fn_801F3ACC(void *a, void *b, f64 x);
extern u8 lbl_8021CB18[];

char *double2hex_801F8758(char *end, Fmt *fmt, f64 x) {
    f64 sp18;
    struct { u8 a; u8 b; s16 c; } sp10;
    Fmt fmtTmp;
    u8 sp40[0x30];
    s32 exp;
    char *p;
    char *q;
    s8 v;
    u8 *px;
    u8 b;
    s32 n;


    sp18 = x;
    if (fmt->count > 0x1FD) {
        return 0;
    }
    sp10.a = 0;
    sp10.c = 0x20;
    fn_801F3ACC(&sp10, sp40, x);
    if (sp40[5] == 'I') {
        if ((*(s16 *)&sp18) & 0x8000) {
            p = end - 5;
            if (fmt->conv == 'A') {
                fn_801FA8E4(p, (char *)(lbl_8021CB18 + 1));
            } else {
                fn_801FA8E4(p, (char *)(lbl_8021CB18 + 6));
            }
        } else {
            p = end - 4;
            if (fmt->conv == 'A') {
                fn_801FA8E4(p, (char *)(lbl_8021CB18 + 0xB));
            } else {
                fn_801FA8E4(p, (char *)(lbl_8021CB18 + 0xF));
            }
        }
        return p;
    }
    if (sp40[5] == 'N') {
        if ((*(u8 *)&x) & 0x80) {
            p = end - 5;
            if (fmt->conv == 'A') {
                fn_801FA8E4(p, (char *)(lbl_8021CB18 + 0x13));
            } else {
                fn_801FA8E4(p, (char *)(lbl_8021CB18 + 0x18));
            }
        } else {
            p = end - 4;
            if (fmt->conv == 'A') {
                fn_801FA8E4(p, (char *)(lbl_8021CB18 + 0x1D));
            } else {
                fn_801FA8E4(p, (char *)(lbl_8021CB18 + 0x21));
            }
        }
        return p;
    }
    fmtTmp.type = 1;
    fmtTmp.unk_02 = 0;
    fmtTmp.sign = 1;
    fmtTmp.pad = 0;
    fmtTmp.unk_04 = 0;
    fmtTmp.conv = 'd';
    fmtTmp.width = 0;
    fmtTmp.count = 1;
    exp = (s16)((*(s16 *)&sp18) >> 4 & 0x7FF) - 0x3FF;
    p = long2str_801F8DA4(exp, end, fmtTmp);
    if (fmt->conv == 'a') {
        q = p - 1;
        *q = 'p';
    } else {
        q = p - 1;
        *q = 'P';
    }
    px = (u8 *)&x;
    n = fmt->count;
    while (n >= 1) {
        b = px[n / 2 + 1];
        if (n % 2) {
            v = b & 0xF;
        } else {
            v = (b >> 4) & 0xF;
        }
        if (v < 0xA) {
            v += '0';
        } else if (fmt->conv == 'a') {
            v += 0x57;
        } else {
            v += 0x37;
        }
        *--q = v;
        n--;
    }
    if (fmt->count != 0 || fmt->pad != 0) {
        *--q = '.';
    }
    *--q = '1';
    if (fmt->conv == 'a') {
        *--q = 'x';
    } else {
        *--q = 'X';
    }
    *--q = '0';
    if ((*(s16 *)&sp18) & 0x8000) {
        *--q = '-';
    } else if (fmt->sign == 1) {
        *--q = '+';
    } else if (fmt->sign == 2) {
        *--q = ' ';
    }
    return q;
}
