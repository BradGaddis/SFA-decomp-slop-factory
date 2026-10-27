#include "types.h"

extern s32 lbl_80386928;
extern s32 lbl_8038692C;
extern s32 lbl_80386930;
extern s32 lbl_80386934;

void fn_8015CD20(s32 arg0, s32 arg1) {
    lbl_80386934 = arg0;
    lbl_80386930 = arg0;
    lbl_8038692C = arg1;
    lbl_80386928 = arg1;
}
