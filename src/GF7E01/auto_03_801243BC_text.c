#include "types.h"

extern f32 lbl_80385B08;
extern const f32 lbl_8038A80C;
extern f32 lbl_8038A838;


void fn_801243BC(f32 *arg0) {
    f32 *p = arg0;
    f32 c = lbl_8038A80C;

    if (c == *p) {
        return;
    }
    *p = *p - lbl_8038A838 * lbl_80385B08;
    if (*p < c) {
        *p = c;
    }
}
