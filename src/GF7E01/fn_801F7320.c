#include "types.h"
#include "libc/stdarg.h"

extern s32 __pformatter_801F779C();
extern void __StringWrite();

/* sprintf: the variadic twin of vsprintf (fn_801F7400).  The va_list is
 * declared before the output descriptor so that it lands at the HIGHER r1
 * offset (0x74), and va_start must run BEFORE the descriptor is filled: retail
 * materialises the va mode / arg areas first and sinks the descriptor stores
 * to just before the call. */
s32 fn_801F7320(u8 *buf, const char *fmt, ...) {
    va_list ap;
    struct {
        u8 *ptr;
        s32 len;
        u32 unk8;
    } out;
    s32 n;

    va_start(ap, fmt);
    out.ptr = buf;
    out.len = -1;
    out.unk8 = 0;
    n = __pformatter_801F779C(__StringWrite, &out, fmt, ap);
    if (buf != NULL) {
        u32 idx = (u32)-2;

        if ((u32)n < (u32)-1) {
            idx = n;
        }
        buf[idx] = 0;
    }
    return n;
}
