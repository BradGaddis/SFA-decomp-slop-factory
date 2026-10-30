#include "types.h"

extern void* lbl_80385F00;
extern u8 lbl_802B2900[];
extern void fn_8003CE84(void* a, void* b);
extern void fn_8003CFD0(void* a, void* b);

void fn_8008DF40(u8* p) {
    if (p != lbl_80385F00 && *(s16*)(p + 0x38) <= 0) {
        fn_8003CE84(lbl_802B2900, p);
        fn_8003CFD0(lbl_802B2900, p);
    }
}
