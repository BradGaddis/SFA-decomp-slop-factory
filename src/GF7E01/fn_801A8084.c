#include "types.h"
#include "libc/stdarg.h"

typedef struct {
    void (*fn)(void *, const char *);
    void *arg;
    char buf[0x100];
} Log;

extern Log lbl_80359A00;

void fn_801F7400(void *, const char *, va_list);

void fn_801A8084(const char *fmt, ...) {
    va_list ap;
    Log *lp;

    lp = (Log *)&lbl_80359A00;
    va_start(ap, fmt);
    fn_801F7400(lp->buf, fmt, ap);
    if (lp->fn != 0) {
        lp->fn(lp->arg, lp->buf);
    }
}
