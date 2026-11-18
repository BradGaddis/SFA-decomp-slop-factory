#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    u8  star;      /* 0x0 */
    u8  width_set; /* 0x1 */
    u8  size;      /* 0x2 */
    u8  conv;      /* 0x3 */
    s32 width;     /* 0x4 */
    u8  set[32];   /* 0x8 */
} Format;

extern Format lbl_8021CB40;
extern u8 lbl_80298858[];

#define SETBIT(c) (fmt.set[((c) >> 3) & 0x1f] |= 1 << ((c) & 7))

char* fn_801FA020(char* s, Format* f)
{
    Format fmt = lbl_8021CB40;
    s8 c = *++s;
    s8 ch;
    s8 __attribute__((aligned(16))) end;
    s32 negate;
    s32 i;
    s32 adv;

    if (c == '%') {
        fmt.conv = c;
        *f = fmt;
        return ++s;
    }
    if (c == '*') {
        c = *++s;
        fmt.star = 1;
    }
    if (lbl_80298858[(u8)c] & 0x10) {
        fmt.width = 0;
        do {
            fmt.width = fmt.width * 10 + c - '0';
            c = *++s;
        } while (lbl_80298858[(u8)c] & 0x10);
        if (fmt.width == 0) {
            fmt.conv = 0xff;
            *f = fmt;
            return ++s;
        }
        fmt.width_set = 1;
    }
    adv = 1;
    switch (c) {
    default:
        adv = 0;
        break;
    case 'h':
        fmt.size = 2;
        if ((c = s[1]) == 'h') {
            fmt.size = 1;
            s++;
        }
        break;
    case 'l':
        fmt.size = 3;
        if ((c = s[1]) == 'l') {
            fmt.size = 4;
            s++;
        }
        break;
    case 'L':
        fmt.size = 6;
        break;
    }
    if (adv)
        c = *++s;
    fmt.conv = c;
    switch (c) {
    case 'X':
    case 'd':
    case 'i':
    case 'o':
    case 'u':
    case 'x':
        if (fmt.size == 6)
            fmt.conv = 0xff;
        break;
    case 'a':
    case 'e':
    case 'f':
    case 'g':
    case 'E':
    case 'G':
        if (fmt.size == 1 || fmt.size == 2 || fmt.size == 4)
            fmt.conv = 0xff;
        else if (fmt.size == 3)
            fmt.size = 5;
        break;
    case 'p':
        fmt.size = 3;
        fmt.conv = 'x';
        break;
    case 'c':
        if (fmt.size == 3)
            fmt.size = 7;
        else if (fmt.size > 0)
            fmt.conv = 0xff;
        break;
    case 's':
        if (fmt.size == 3)
            fmt.size = 7;
        else if (fmt.size > 0)
            fmt.conv = 0xff;
        {
            u8* p = fmt.set;
            s32 n = 32;
            while (n--)
                *p++ = 0xff;
        }
        fmt.set[1] = 0xc1;
        fmt.set[4] = 0xfe;
        break;
    case '[':
        if (fmt.size == 3)
            fmt.size = 7;
        else if (fmt.size > 0)
            fmt.conv = 0xff;
        ch = *++s;
        negate = 0;
        if (ch == '^') {
            ch = *++s;
            negate = 1;
        }
        if (ch == ']') {
            fmt.set[11] |= 0x20;
            ch = *++s;
        }
        while (ch != 0 && ch != ']') {
            SETBIT(ch);
            if (s[1] == '-') {
                end = s[2];
                if (end != 0 && end != ']') {
                    while (++ch <= end)
                        SETBIT(ch);
                    ch = *(s += 3);
                } else {
                    ch = *++s;
                }
            } else {
                ch = *++s;
            }
        }
        if (ch == 0) {
            fmt.conv = 0xff;
        } else if (negate) {
            {
                u8* p = fmt.set;
                s32 n = 32;
                while (n--) {
                    *p = ~*p;
                    p++;
                }
            }
        }
        break;
    case 'n':
        break;
    default:
        fmt.conv = 0xff;
        break;
    }
    *f = fmt;
    return ++s;
}
