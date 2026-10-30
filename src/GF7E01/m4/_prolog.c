#include "types.h"

extern void (*_ctors[])(void);
extern u32 lbl_8029E440[];

u32 fn_800C2DC4(u32 arg);

void _prolog(void) {
    void (**ctor)(void);

    for (ctor = _ctors; *ctor; ctor++) {
        (*ctor)();
    }
    lbl_8029E440[1] = fn_800C2DC4(lbl_8029E440[0]);
}
