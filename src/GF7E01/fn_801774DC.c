#include "types.h"

extern s32 lbl_80386A50;
extern s32 lbl_80386A54;
extern s32 lbl_80386A58;
extern s32 lbl_80386A5C;
void fn_8015C048(u32, u32, u32, u32);

void fn_801774DC(void) {
    fn_8015C048(lbl_80386A5C, lbl_80386A58, lbl_80386A54 - lbl_80386A5C,
                lbl_80386A50 - lbl_80386A58);
}
