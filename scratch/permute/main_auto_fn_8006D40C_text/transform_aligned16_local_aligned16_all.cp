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
    u8 *b = lbl_8022A2D0;
    f32 *cmp = (f32 *) (b + 0x180);
    f32 *add = (f32 *) (b + 0x194);
    s16 *step = (s16 *) (b + 0x1A8);
    f32 *mul = (f32 *) (b + 0x1B4);
    f32 __attribute__((aligned(16))) t;
    s16 __attribute__((aligned(16))) v;
    s32 __attribute__((aligned(16))) i;

    t = lbl_80387E08 * fn_80089F7C() * (lbl_80387E48 * lbl_80385B00);
    v = (s16) (lbl_80387E08 * ((f32) lbl_80385AFC * lbl_80387F30) + (f32) lbl_802BD0D8[1]);
    lbl_802BD0D8[0] = (s16) ((f32) lbl_802BD0D8[4] - lbl_80387E08 * ((f32) lbl_80385AFC * lbl_80387E7C));
    lbl_802BD0D8[5] = v;

    for (i = 0; i < 5; i++) {
        lbl_802BD0B0[i] += t * mul[i];
        if (lbl_802BD0B0[i] <= cmp[i]) {
            lbl_802BD0B0[i] = lbl_802BD0B0[i] + add[i];
            lbl_802BD0D8[i] += step[i];
        }
    }
}
