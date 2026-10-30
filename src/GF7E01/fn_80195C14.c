#include "types.h"

typedef struct Slot {
    s32 f00;
    s32 f04;
    u8  pad08[0x24 - 0x08];
    u32 f24;
} Slot;

extern Slot lbl_803360E8[];
s32 fn_801953FC(u32);
void fn_801965D4(Slot *);

void fn_80195C14(void) {
    s32 i;

    for (i = 0; i < 0x28; i++) {
        Slot *p = &lbl_803360E8[i];
        if (p->f04 == 2) {
            if (fn_801953FC(p->f24) == 0) {
                p->f04 = 1;
            }
        }
        if (p->f00 == 1) {
            fn_801965D4(p);
        }
    }
}
