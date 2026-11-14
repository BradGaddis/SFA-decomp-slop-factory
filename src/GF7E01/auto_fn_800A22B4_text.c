#include "types.h"

__declspec(section ".sdata") extern u8 *lbl_80386018;
__declspec(section ".sdata") extern const f32 lbl_80388BCC;

u32 fn_801621B0(u32, f32);
void fn_80160E14(u32, u32, void *);
void fn_8015E974(void *, void *);
void fn_80196B38(s32, s32);
u32 fn_80196AC8(u32, s32, f32);

u32 fn_800A22B4(u32 arg0, f32 farg0) {
    f32 vec[4] __attribute__((aligned(16)));
    u8 blkA[0x10];
    u8 *p;
    s32 idx;
    s32 off;
    s32 count;
    s32 fo;
    f32 d;
    f32 lim;

    if (lbl_80386018 == 0) {
        return fn_801621B0(arg0, farg0);
    }
    fn_80160E14(arg0, -1U, blkA);
    fn_8015E974(vec, blkA);
    count = 0;
    idx = 0;
    off = idx * 4;
    p = (u8 *) lbl_80386018 + 0x90;
    for (; idx < 4;) {
        fo = off + 0xC0;
        if (*(u32 *) ((u8 *) lbl_80386018 + fo) != 0) {
            d = (vec[0] - *(f32 *) (p + 0)) * (vec[0] - *(f32 *) (p + 0))
                + (vec[1] - *(f32 *) (p + 4)) * (vec[1] - *(f32 *) (p + 4))
                + (vec[2] - *(f32 *) (p + 8)) * (vec[2] - *(f32 *) (p + 8));
            lim = lbl_80388BCC + ((f32 *) blkA)[3];
            if (d < lim * lim) {
                fn_80196B38(idx, 1);
                count += 1;
                goto incr;
            }
        }
        fn_80196B38(idx, 0);
    incr:
        off += 4;
        idx += 1;
        p += 0xC;
    }
    if (count != 0) {
        return fn_80196AC8(arg0, 1, farg0);
    }
    return fn_801621B0(arg0, farg0);
}
