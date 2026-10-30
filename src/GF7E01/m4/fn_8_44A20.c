#include "types.h"

extern void fn_8_4131C(void *, void *, void *, void *);

void fn_8_44A20(u8 *a, void *b) {
    u32 out;
    u8 *tmp;

    tmp = a + 4;
    fn_8_4131C(&out, a, &tmp, b);
}
