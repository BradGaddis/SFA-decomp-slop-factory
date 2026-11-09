#include "types.h"
#include "libc/stdio.h"
#include "libc/stdarg.h"

int fwide(FILE *file, int mode);
void __begin_critical_region(int region);
void __end_critical_region(int region);
void *__FileWrite(void *file, const void *buf, u32 size);
int __pformatter_801F779C(void *write, FILE *file, const char *format,
                          void *arg);

/* fprintf: variadic twin of the matched vprintf (src/GF7E01/vprintf.c). */
int fn_801F7510(FILE *file, const char *format, ...) {
    va_list ap;
    int ret;

    if (fwide(file, -1) >= 0) {
        return -1;
    }
    __begin_critical_region(2);
    va_start(ap, format);
    ret = __pformatter_801F779C(&__FileWrite, file, format, ap);
    __end_critical_region(2);
    return ret;
}
