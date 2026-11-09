#include "types.h"

extern void fn_801F7040(void* dst, void* src, u32 n);
extern void fn_801F70EC(void* dst, void* src, u32 n);
extern void fn_801F71AC(void* dst, void* src, u32 n);
extern void fn_801F7254(void* dst, void* src, u32 n);

void* memmove(void* dst, const void* src, u32 n) {
    u8* s;
    u8* d;
    u32 x;
    int back;

    back = (u32)src < (u32)dst;
    x = (u32)dst ^ (u32)src;
    if (n >= 0x20) {
        if (x & 3) {
            if (!back) {
                fn_801F70EC(dst, (void*)src, n);
            } else {
                fn_801F7040(dst, (void*)src, n);
            }
        } else if (!back) {
            fn_801F7254(dst, (void*)src, n);
        } else {
            fn_801F71AC(dst, (void*)src, n);
        }
        return dst;
    }
    if (!back) {
        s = (u8*)src - 1;
        d = (u8*)dst - 1;
        n++;
        while (--n != 0) {
            *++d = *++s;
        }
    } else {
        s = (u8*)src + n;
        d = (u8*)dst + n;
        n++;
        while (--n != 0) {
            *--d = *--s;
        }
    }
    return dst;
}
