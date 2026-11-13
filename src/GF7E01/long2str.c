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

char *long2str_801F8DA4(s32 value, char *end, Fmt *fmt) {
    char *p = end;
    s32 negative = 0;
    s32 ndigits = 0;
    u32 base;
    s32 digit;
    s32 n;
    u8 conv;

    *--p = 0;
    if (value == 0) {
        if (fmt->count == 0) {
            if (fmt->pad == 0 || fmt->conv != 'o') {
                return p;
            }
        }
    }
    switch (fmt->conv) {
    case 'd':
    case 'i':
        base = 10;
        if (value < 0) {
            value = -value;
            negative = 1;
        }
        break;
    case 'o':
        fmt->sign = 0;
        base = 8;
        break;
    case 'u':
        fmt->sign = 0;
        base = 10;
        break;
    case 'x':
    case 'X':
        fmt->sign = 0;
        base = 16;
        break;
    }
    conv = fmt->conv;
    do {
        digit = value % base;
        value = value / base;
        if (digit < 10) {
            digit += '0';
        } else if (conv == 'x') {
            digit += 0x57;
        } else {
            digit += 0x37;
        }
        *--p = (char)digit;
        ndigits++;
    } while ((u32)value != 0);
    if (base == 8 && fmt->pad != 0 && *((s8 *)p) != '0') {
        *--p = '0';
        ndigits++;
    }
    if (fmt->type == 2) {
        fmt->count = fmt->width;
        if (negative || fmt->sign != 0) {
            fmt->count = fmt->count - 1;
        }
        if (base == 16 && fmt->pad != 0) {
            fmt->count = fmt->count - 2;
        }
    }
    if (fmt->count + (end - p) > 0x1FD) {
        return 0;
    }
    n = fmt->count - ndigits;
    while (n-- > 0) { *--p = '0'; }
    if (base == 16 && fmt->pad != 0) {
        *--p = fmt->conv;
        *--p = '0';
    }
    if (negative) {
        *--p = '-';
    } else if (fmt->sign == 1) {
        *--p = '+';
    } else if (fmt->sign == 2) {
        *--p = ' ';
    }
    return p;
}
