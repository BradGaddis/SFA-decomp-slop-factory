#include "types.h"

__declspec(section ".data") extern u8 lbl_80219EF0[];
__declspec(section ".data") extern u8 lbl_80219EF8[];

extern u32 fn_801ADC2C(void*, void*);
extern void fn_801ADC44(void*, void*, void*);
extern void fn_801AF6EC(void*, void*, void*);

void fn_801AF44C(s32* a, s32* b, s32* c) {
    s32 t = b[0];

    if (a[1] == 0) {
        a[1] = fn_801ADC2C(b, lbl_80219EF0);
    }
    if (t != 3) {
        fn_801ADC44(a, b, lbl_80219EF8);
    } else {
        fn_801AF6EC(a, b, c);
    }
}
