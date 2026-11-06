#include "types.h"

extern void fn_8_4131C(void *, void *, void *, u32, void *);

void fn_8_24EB0(u8 *a) {
    u8 *end;
    u32 out;
    s32 v;
    v = *(s32 *)(a + 0x138);
    end = a + 0x138;
    fn_8_4131C(&out, a + 0x134, &end, v + 8, end);
}
