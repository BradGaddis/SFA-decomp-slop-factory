#include "types.h"

__declspec(section ".data") extern s32 lbl_8037F0B4;
__declspec(section ".data") extern s32 lbl_80380838;
__declspec(section ".data") extern s32 lbl_8038083C;
extern u8 *fn_801E420C(void);
extern s32 fn_801E05F4(u8 *);
extern void fn_801D87AC(void);

void fn_801E5690(void) {
    u8 *p;

    lbl_80380838 += 1;
    lbl_8038083C += 1;
    if (lbl_8037F0B4 == 1) {
        p = fn_801E420C();
        if (fn_801E05F4(p + 0x5C) != 0) {
            if (lbl_8037F0B4 == 1) {
                fn_801D87AC();
            }
            *(s32 *)(p + 0x5C) = 0;
        }
    }
}
