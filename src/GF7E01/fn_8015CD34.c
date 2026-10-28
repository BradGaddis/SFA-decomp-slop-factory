#include "types.h"

typedef struct {
    f64 m[8];
} T;

extern T lbl_802FA0B0;
extern f64 *lbl_80386934;
extern s32 lbl_8038692C;

void fn_8015CD34(void)
{
    *(T *)lbl_80386934 = lbl_802FA0B0;
    lbl_80386934 += 8;
    lbl_8038692C -= 1;
}
