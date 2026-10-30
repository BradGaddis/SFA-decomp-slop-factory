#include "types.h"

extern void (*_ctors[])(void);
extern u32 lbl_8029E440[];

u32 fn_10_7C4(u32 a, u32 b, u32 c, u32 d);

void _prolog(void) {
    void (**ctor)(void);

    for (ctor = _ctors; *ctor; ctor++) {
        (*ctor)();
    }
    lbl_8029E440[1] = fn_10_7C4(lbl_8029E440[0], lbl_8029E440[3],
                                lbl_8029E440[4], lbl_8029E440[5]);
}
