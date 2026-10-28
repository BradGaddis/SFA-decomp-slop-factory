#include "types.h"

u8 *fn_801FA874(u8 *arg0, const u8 *arg1) {
    const u8 *s = arg1 - 1;
    u8 *d = arg0 - 1;

    while (*++d != 0U) {
    }
    d -= 1;
    while ((*++d = *++s) != 0U) {
    }
    return arg0;
}
