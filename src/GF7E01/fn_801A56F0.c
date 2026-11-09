#include "types.h"

extern void fn_801A5754();
extern void fn_801A59B4();
extern u8 lbl_8034D4F8[];

void fn_801A56F0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                 s32 p8, s16 pC, s16 p10) {
    if (*(s32 *) lbl_8034D4F8 == 0) {
        fn_801A5754(a0, a1, a2, a3, a4, a5, a6, a7, p8, pC, p10);
    } else {
        fn_801A59B4(a0, a1, a2, a3, a4, a5, a6, a7, p8, pC, p10);
    }
}
