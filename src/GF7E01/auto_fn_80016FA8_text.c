#include "types.h"

__declspec(section ".data") extern u32 lbl_80221C7C[];
__declspec(section ".data") extern u32 lbl_8029AD90[];
__declspec(section ".data") extern u32 lbl_8029AECC[];
extern s32 lbl_80385BD8;
extern s32 lbl_80385BE4;
extern s32 lbl_80385BE8;
extern s32 lbl_80385BF0;

u32 fn_80016FA8(u32 arg0, u32 arg1, u32 arg2) {
    s16 *var_r31;
    s16 temp_r3;
    s32 temp_r0;
    s32 temp_r30;
    s32 temp_r5;
    s32 var_r0;

    do {
        if ((s32) lbl_80385BD8 < 2) {
            var_r0 = -1;
        } else {
            temp_r5 = lbl_80385BD8 - 1;
            lbl_80385BD8 = temp_r5;
            temp_r30 = lbl_8029AD90[temp_r5];
            var_r31 = (s16 *) lbl_80221C7C[temp_r30];
            while ((temp_r3 = *var_r31) >= 0) {
                fn_80160B24((u32) temp_r3);
                var_r31++;
            }
            temp_r0 = lbl_8029AECC[lbl_80385BD8];
            lbl_80385BE4 = temp_r0;
            lbl_80385BF0 = temp_r0;
            fn_8017B3E8(temp_r30 + 2);
            var_r0 = 0;
        }
    } while (var_r0 == 0);
    lbl_80385BE8 = 0;
    return 0U;
}
