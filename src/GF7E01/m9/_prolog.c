#include "types.h"

extern void (*_ctors[])();
extern void fn_12_188(u32);
extern u8 lbl_8029E440[];

void _prolog(void) {
    void (**p)() = _ctors;

    while (*p != 0) {
        (*p)();
        p++;
    }
    fn_12_188(*(u32 *) lbl_8029E440);
}
