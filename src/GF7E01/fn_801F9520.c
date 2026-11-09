#include "types.h"
#include "libc/stdarg.h"

extern s32 __StringRead(void);
extern s32 fn_801F9674(u32, void *, u32, void *);

typedef struct Pair {
    s32 a;
    s32 b;
} Pair;

s32 fn_801F9520(u32 arg0, u32 arg1, ...) {
    Pair v;
    va_list ap;

    va_start(ap, arg1);
    v.a = arg0;
    if (arg0 == 0 || *(s8 *) arg0 == 0) {
        return -1;
    }
    v.b = 0;
    return fn_801F9674((u32) __StringRead, &v, arg1, ap);
}
