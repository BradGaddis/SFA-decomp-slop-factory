#include "types.h"

extern s32 lbl_80386A50;
extern s32 lbl_80386A54;
extern s32 lbl_80386A58;
extern s32 lbl_80386A5C;
void GXSetScissor(u32, u32, u32, u32);

void fn_801774DC(void) {
    GXSetScissor(lbl_80386A5C, lbl_80386A58, lbl_80386A54 - lbl_80386A5C,
                lbl_80386A50 - lbl_80386A58);
}
