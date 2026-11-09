#include "types.h"

extern u32 lbl_80386220[2];

void fn_800EB480(void);

__declspec(section ".ctors") static void (*const ctor_800EB480)(void) = fn_800EB480;

void fn_800EB480(void) {
    lbl_80386220[0] = 0;
    lbl_80386220[1] = 0xFFFFFFFF;
}
