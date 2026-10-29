#include "types.h"

extern u8 lbl_80336728[];
void fn_8013ACD8(void *);

void fn_801969D8(s32 arg0) {
    u8 *p = lbl_80336728 + arg0 * 288;

    fn_8013ACD8(p + 112);
    fn_8013ACD8(p + 160);
}
