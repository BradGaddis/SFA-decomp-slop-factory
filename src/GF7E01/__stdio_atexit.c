#include "types.h"

extern void __close_all();
extern M2C_UNK *__stdio_exit;

void __stdio_atexit(void) {
    __stdio_exit = (int *)(&__close_all);
}
