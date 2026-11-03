#include "types.h"

__declspec(section ".data") extern s32 lbl_8037F0B4;
__declspec(section ".data") extern s32 lbl_80380838;
__declspec(section ".data") extern s32 lbl_8038083C;
extern s32 fn_801A4DEC(void);
extern u8 *fn_801E420C(void);
extern s32 fn_801E05F4(u8 *);
extern void fn_801D87AC(void);

u32 fn_801E585C(u32 arg0) {
    u8 *p;

    if (fn_801A4DEC() == 1) {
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
        return 0;
    }
    return 0;
}
