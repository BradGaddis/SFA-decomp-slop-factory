#include "types.h"
#include "libc/stdarg.h"

extern u8 lbl_8037EF30[0x100];

void *memset(void *, int, u32);
void fn_801F7400(void *, u32, va_list);
void fn_801AB464(void *);

void fn_801E0538(u32 arg0, ...) {
    va_list ap;

    memset(lbl_8037EF30, 0, 0x100);
    va_start(ap, arg0);
    fn_801F7400(lbl_8037EF30, arg0, ap);
    fn_801AB464(lbl_8037EF30);
}
