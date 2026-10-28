#include "types.h"

typedef struct {
    s32 field_0;
    s32 field_4;
} Unk80386A14;

extern Unk80386A14 lbl_80386A14;

void fn_80175910(s32 arg0, s32 arg1) {
    Unk80386A14 *p = &lbl_80386A14;

    p->field_0 = arg0;
    p->field_4 = arg1;
}
