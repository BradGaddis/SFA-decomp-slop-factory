#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

extern const f32 lbl_8038AE80;
extern const f32 lbl_8038AE84;
__declspec(section ".data") extern f32 lbl_802FA2B0[16];
extern u32 fn_8015E904(Vec *, const Vec *);
extern void fn_8015E8A8(Vec *, const Vec *, const Vec *);
extern void fn_8015EC7C(Vec *, const Vec *, const Vec *);
extern f32 fn_8015ECBC(const Vec *, const Vec *);

f32 *fn_801800C4(const Vec *arg0, const Vec *arg1, const Vec *arg2) {
    Vec sp30 __attribute__((aligned(16)));
    Vec sp20 __attribute__((aligned(16)));
    Vec sp10 __attribute__((aligned(16)));

    fn_8015E904(&sp30, arg2);
    fn_8015E8A8(&sp20, arg0, arg1);
    fn_8015E904(&sp20, &sp20);
    fn_8015EC7C(&sp10, &sp30, &sp20);
    fn_8015E904(&sp10, &sp10);
    fn_8015EC7C(&sp30, &sp20, &sp10);
    lbl_802FA2B0[0] = sp10.x;
    lbl_802FA2B0[4] = sp10.y;
    lbl_802FA2B0[8] = sp10.z;
    lbl_802FA2B0[1] = sp30.x;
    lbl_802FA2B0[5] = sp30.y;
    lbl_802FA2B0[9] = sp30.z;
    lbl_802FA2B0[2] = sp20.x;
    lbl_802FA2B0[6] = sp20.y;
    lbl_802FA2B0[10] = sp20.z;
    lbl_802FA2B0[3] = lbl_8038AE80;
    lbl_802FA2B0[7] = lbl_8038AE80;
    lbl_802FA2B0[11] = lbl_8038AE80;
    lbl_802FA2B0[12] = -fn_8015ECBC(&sp10, arg0);
    lbl_802FA2B0[13] = -fn_8015ECBC(&sp30, arg0);
    lbl_802FA2B0[14] = -fn_8015ECBC(&sp20, arg0);
    lbl_802FA2B0[15] = lbl_8038AE84;
    return lbl_802FA2B0;
}
