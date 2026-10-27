#include "types.h"

extern u32 lbl_80385F00;

void fn_8008DD70(u32 arg0) {
    if (arg0 == (u32) lbl_80385F00) {
        lbl_80385F00 = 0U;
    }
}
