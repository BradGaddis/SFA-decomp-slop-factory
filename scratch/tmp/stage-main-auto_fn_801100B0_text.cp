#include "types.h"

extern "C" {
extern f32 lbl_80385B08;
extern void fn_8001DA20(u32, f32 *);
}

extern "C" void fn_801100B0(u8 *arg0) {
    f32 v[3] __attribute__((aligned(16)));
    s32 i;

    if ((s8) arg0[0x144] == 0) {
        for (i = 0; i < 4; i++) {
            fn_8001DA20((u32) i, v);
            if ((55.0f < v[0]) && (v[0] < 65.0f) && (42.0f < v[1]) &&
                (v[1] < 43.0f) && (-40.0f < v[2]) && (v[2] < -25.0f)) {
                arg0[0x145] = 1;
            }
        }
    }
    if ((s8) arg0[0x145] != 0) {
        *(f32 *) (arg0 + 0x148) = *(f32 *) (arg0 + 0x148) - lbl_80385B08;
        if (*(f32 *) (arg0 + 0x148) < 0.0f) {
            arg0[0x144] = 1;
            *(f32 *) (arg0 + 0x148) = 0.0f;
        }
    }
}
