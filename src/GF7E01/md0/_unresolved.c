#include "types.h"

extern void OSReport(const char *fmt, ...);
extern u8 *fn_8012F93C(void);
extern const char lbl_1_section4_0[];
extern const char lbl_1_section4_28[];
extern const char lbl_1_section4_50[];
extern const char lbl_1_section4_6C[];
void _unresolved(void) {
    u32 i;
    u8 *p;

    OSReport(lbl_1_section4_0);
    OSReport(lbl_1_section4_28);
    i = 0;
    p = fn_8012F93C();
    while (p != 0 && p != (u8 *)-1 && i++ < 0x10) {
        OSReport(lbl_1_section4_50, p, *(u32 *)p, *(u32 *)(p + 4));
        p = *(u8 **)p;
    }
    OSReport(lbl_1_section4_6C);
}
