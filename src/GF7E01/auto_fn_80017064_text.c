#include "types.h"

__declspec(section ".data") extern u32 lbl_80221C7C[];
__declspec(section ".data") extern u32 lbl_8029AD90[];
__declspec(section ".data") extern u32 lbl_8029AECC[];
extern s32 lbl_80385BD8;
extern s32 lbl_80385BE4;
extern s32 lbl_80385BF0;

void fn_80160B24(s16);
void fn_8017B3E8(s32);

u32 fn_80017064(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r31;
    s32 idx;
    s16 *p;
    s32 temp_r0;

    if ((s32) lbl_80385BD8 < 2) {
        return -1;
    }
    idx = lbl_80385BD8 - 1;
    lbl_80385BD8 = idx;
    temp_r31 = lbl_8029AD90[idx];
    p = (s16 *) lbl_80221C7C[temp_r31];
    while (*p >= 0) {
        fn_80160B24(*p);
        p++;
    }
    temp_r0 = lbl_8029AECC[lbl_80385BD8];
    lbl_80385BE4 = temp_r0;
    lbl_80385BF0 = temp_r0;
    fn_8017B3E8(temp_r31 + 2);
    return 0U;
}
