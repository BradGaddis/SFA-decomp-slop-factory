#include "types.h"

extern "C" f32 lbl_802BD0B0[];
extern "C" s16 lbl_802BD0D8[];
extern "C" u8 lbl_8022A2D0[];
extern "C" __declspec(section ".sdata") s32 lbl_80385AFC;
extern "C" __declspec(section ".sdata") f32 lbl_80385B00;
extern "C" __declspec(section ".sdata2") const f32 lbl_80387E08;
extern "C" __declspec(section ".sdata2") const f32 lbl_80387E48;
extern "C" __declspec(section ".sdata2") const f32 lbl_80387E7C;
extern "C" __declspec(section ".sdata2") const f32 lbl_80387F30;
extern "C" f32 fn_80089F7C(void);

extern "C" void fn_8006D40C(void) {
    f32 *cmp;
    f32 *add;
    s16 *step;
    f32 *mul;
    f32 t;
    s32 i;

    cmp = (f32 *) (lbl_8022A2D0 + 0x180);
    add = (f32 *) (lbl_8022A2D0 + 0x194);
    step = (s16 *) (lbl_8022A2D0 + 0x1A8);
    mul = (f32 *) (lbl_8022A2D0 + 0x1B4);
    t = lbl_80387E08 * fn_80089F7C() * (lbl_80387E48 * lbl_80385B00);
    lbl_802BD0D8[0] = (s16) (lbl_802BD0D8[0] - lbl_80387E08 * ((f32) lbl_80385AFC * lbl_80387E7C));
    lbl_802BD0D8[1] = (s16) (lbl_80387E08 * ((f32) lbl_80385AFC * lbl_80387F30) + lbl_802BD0D8[1]);

    for (i = 0; i < 5; i++) {
        lbl_802BD0B0[i] += t * mul[i];
        if (lbl_802BD0B0[i] <= cmp[i]) {
            lbl_802BD0B0[i] = lbl_802BD0B0[i] + add[i];
            lbl_802BD0D8[i] += step[i];
        }
    }
}