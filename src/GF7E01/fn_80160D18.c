#include "types.h"

extern f32 lbl_802FA330[];
extern f32 lbl_802FA358[];

void fn_80160D18(s32 index, f32 value1, f32 value2) {
    lbl_802FA330[index] = value1;
    lbl_802FA358[index] = value2;
}
