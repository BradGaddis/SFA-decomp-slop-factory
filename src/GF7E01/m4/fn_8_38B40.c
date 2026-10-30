#include "types.h"

extern const char lbl_8_rodata_A74[];
extern const char lbl_8_rodata_A6C[];
extern void fn_8_3B644(u32, const char *, void *);

void fn_8_38B40(u32 a, u8 *b) {
    s32 sp;
    const char *s;

    s = b[8] ? lbl_8_rodata_A6C : lbl_8_rodata_A74;
    fn_8_3B644(a, s, &sp);
}
