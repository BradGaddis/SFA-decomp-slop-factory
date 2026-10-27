#include "types.h"

extern u32 lbl_80385F08;

void fn_8008E480(u32 arg0) {
    if (arg0 == (u32) lbl_80385F08) {
        lbl_80385F08 = 0U;
    }
}
