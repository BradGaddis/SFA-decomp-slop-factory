#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".sdata") extern u8 *lbl_80386018;
__declspec(section ".sdata") extern f32 lbl_80388BCC;

u32 fn_801621B0(u32, f32);
void fn_80160E14(u32, u32, void *);
void fn_8015E974(void *, void *);
void fn_80196B38(s32, s32);
u32 fn_80196AC8(u32, s32, f32);

u32 fn_800A22B4(u32 arg0, f32 farg0) {
    f32 vec[4] __attribute__((aligned(16)));
    u8 blkA[0x10];

    f32 temp_f0;
    f32 d0;
    f32 d1;
    f32 d2;
    f32 s0;
    f32 s1;
    f32 s2;
    u8 *p;
    s32 idx;
    s32 off;
    s32 count;

    if (lbl_80386018 == 0) {
        return fn_801621B0(arg0, farg0);
    }
    fn_80160E14(arg0, -1U, blkA);
    fn_8015E974(vec, blkA);
    count = 0;
    idx = 0;
    off = idx * 4;
    p = (unsigned char *) (lbl_80386018 + 0x90);
    for (idx = 0; idx < 4; idx++) {
        if (*(u32 *)(lbl_80386018 + (off + 0xC0)) != 0U) {
            d0 = vec[0] - *(f32 *)(p + 0);
            d1 = vec[1] - *(f32 *)(p + 4);
            d2 = vec[2] - *(f32 *)(p + 8);
            s0 = d0 * d0;
            s1 = d1 * d1;
            s2 = d2 * d2;
            s0 = s0 + s1;
            s0 = s2 + s0;
            temp_f0 = ((f32 *) blkA)[3] + lbl_80388BCC;
            temp_f0 = temp_f0 * temp_f0;
            if (s0 < temp_f0) {
                fn_80196B38(idx, 1);
                count += 1;
                goto next;
            }
        }
        fn_80196B38(idx, 0);
next:
        off += 4;
        p += 0xC;
    }
    if (count != 0) {
        return fn_80196AC8(arg0, 1, farg0);
    }
    return fn_801621B0(arg0, farg0);
}
