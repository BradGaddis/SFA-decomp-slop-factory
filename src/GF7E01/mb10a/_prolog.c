#include "types.h"

extern void (*_ctors[])(void);
extern u8 lbl_8029E440[];
extern void fn_18_164(u32, u32);

void _prolog(void) {
    void (**ctor)(void);

    for (ctor = _ctors; *ctor; ctor++) {
        (*ctor)();
    }
    fn_18_164(((u32 *)lbl_8029E440)[0], ((u32 *)lbl_8029E440)[3]);
}
