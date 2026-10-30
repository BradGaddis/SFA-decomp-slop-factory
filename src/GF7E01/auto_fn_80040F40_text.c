#include "types.h"

extern u8 lbl_80226CA8[];
extern void fn_800404F8(void* s, void* t);
extern void fn_80040F80(void);

void fn_80040F40(void* s) {
    fn_800404F8(s, lbl_80226CA8);
    *(void**)((u8*)s + 0x20) = (void*)fn_80040F80;
}
