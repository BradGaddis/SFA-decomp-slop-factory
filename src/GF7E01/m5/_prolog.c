#include "types.h"

extern void (*_ctors[])(void);
extern u32 lbl_8029E440[];

u32 fn_9_994(u32 a, u32 b);

void _prolog(void) {
    void (**ctor)(void);

    for (ctor = _ctors; *ctor; ctor++) {
        (*ctor)();
    }
    lbl_8029E440[1] = fn_9_994(lbl_8029E440[0], lbl_8029E440[3]);
}
