#include "types.h"

char *fn_801FA8E4(char *dst, char *src) {
    u8 *d = (u8 *) dst;
    u8 *s = (u8 *) src;
    u32 align;
    u32 i;
    u32 v;
    u32 *dw;
    u32 *sw;

    if (((u32) dst & 3) == ((u32) src & 3)) {
        align = (u32) src & 3;
        if (align != 0) {
            if ((*d = *s) == 0) {
                return dst;
            }
            i = 3 - align;
            for (; i != 0; i--) {
                if ((*++d = *++s) == 0) {
                    return dst;
                }
            }
            d++;
            s++;
        }
        v = *(u32 *) s;
        if ((v - 0x01010101) & 0x80808080) {
            goto tail;
        }
        dw = (u32 *) (d - 4);
        sw = (u32 *) s;
        do {
            *++dw = v;
            v = *++sw;
        } while (((v - 0x01010101) & 0x80808080) == 0);
        d = (u8 *) (dw + 1);
        s = (u8 *) sw;
    }
tail:
    if ((*d = *s) == 0) {
        return dst;
    }
    while ((*++d = *++s) != 0) {
    }
    return dst;
}
