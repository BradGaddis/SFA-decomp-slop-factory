#include "types.h"

extern u8 lbl_80336728[];
void PSMTXIdentity(void *);

void fn_801969D8(s32 arg0) {
    u8 *p = lbl_80336728 + arg0 * 288;

    PSMTXIdentity(p + 112);
    PSMTXIdentity(p + 160);
}
