#define GDSetAlphaCompare fn_801861BC
#define GDOverflowed fn_8018199C
#define __GDCurrentDL lbl_80386AF0
#include <dolphin/gd.h>
#include <dolphin/os.h>

void GDSetAlphaCompare(GXCompare comp0, u8 ref0, GXAlphaOp op, GXCompare comp1, u8 ref1) {
    GDWriteBPCmd(BP_ALPHA_COMPARE(ref0, ref1, comp0, comp1, op, 0xF3));
}
