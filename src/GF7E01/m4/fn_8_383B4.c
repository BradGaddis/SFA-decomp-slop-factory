#include "types.h"

extern const char lbl_8_rodata_A60[];
extern void fn_8_3B644(u32, const char *, void *);
void fn_801F7320(char *buf, const char *fmt, ...);

void fn_8_383B4(u32 self, u8 *b) {
    char buf[32];
    u32 sp;

    fn_801F7320(buf, lbl_8_rodata_A60, *(s32 *)(b + 8));
    fn_8_3B644(self, buf, &sp);
}
