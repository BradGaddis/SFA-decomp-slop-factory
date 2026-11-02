#include "types.h"

void OSReport(const char *msg, ...);

extern void (*_ctors[])(void);

extern char lbl_11_section4_2C[];
extern char lbl_11_section4_14[];

/* The module's parameter block sits at 0x802EB3B0; the split names it
 * lbl_802E6820 + 0x4B90. */
extern u32 lbl_802EB3B0[];

void fn_800E1470_84(u32, u32, u32, u32);

void _prolog(void) {
    void (**ctor)(void);

    for (ctor = _ctors; *ctor; ctor++) {
        (*ctor)();
    }
    OSReport(lbl_11_section4_2C);
    OSReport(lbl_11_section4_14);
    fn_800E1470_84(lbl_802EB3B0[0], lbl_802EB3B0[3], lbl_802EB3B0[4],
                   lbl_802EB3B0[5]);
}
