#include "types.h"

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
} Ent;

extern s32 lbl_80386920;
extern Ent *lbl_80386AF0;
extern u8 lbl_802FB050[];

void fn_801752CC(void) {
    s32 i = lbl_80386920;

    lbl_80386AF0 = (Ent *)(lbl_802FB050 + i * 0x10);
    lbl_80386AF0->f08 = lbl_80386AF0->f00;
    *(u32 *)(lbl_802FB050 + i * 4 + 0x28) = lbl_80386AF0->f00 + lbl_80386AF0->f04;
}
