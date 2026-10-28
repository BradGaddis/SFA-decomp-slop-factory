#include "types.h"

typedef struct {
    u32 (*func)(u32);
    u32 arg;
} Unk80386A14;

extern s32 lbl_803869FC;
extern s32 lbl_80386A00;
extern u16 lbl_80386A04;
extern Unk80386A14 lbl_80386A14;

u32 OSGetTick(void);

void fn_80175920(u16 arg0) {
    u32 tick;

    if (arg0 == lbl_80386A04) {
        tick = OSGetTick();
        lbl_803869FC = tick - lbl_80386A00;
        if (lbl_80386A14.arg != 0U) {
            lbl_80386A14.func(lbl_80386A14.arg);
        }
    }
}
