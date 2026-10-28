#include "types.h"

extern void *lbl_80386780;

void fn_80146104(void *arg0) {
    M2C_FIELD(arg0, void **, 8) = (void *) lbl_80386780;
    lbl_80386780 = arg0;
}
