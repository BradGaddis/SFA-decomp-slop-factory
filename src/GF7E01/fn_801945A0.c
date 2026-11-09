#include "types.h"

typedef struct Slot {
    u8  pad_00[0x3C];
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    u8  pad_4C[0x10];
} Slot;

extern Slot lbl_803358E8[16];
void fn_80196F34(void);

void fn_801945A0(void) {
    Slot *p = lbl_803358E8;
    s32 i;

    for (i = 0; i < 16; i++) {
        p->f3C = -1;
        p->f40 = 3;
        p->f48 = 0;
        p++;
    }
    fn_80196F34();
}
