#include "types.h"

__declspec(section ".data") extern u32 lbl_80221C7C[];
__declspec(section ".data") extern u32 lbl_8029AD90[];
__declspec(section ".data") extern u32 lbl_8029AECC[];
extern s32 lbl_80385BD8;
extern s32 lbl_80385BE4;
extern s32 lbl_80385BE8;
extern s32 lbl_80385BF0;
extern s32 fn_80160B24(s32);
extern void fn_8017B3E8(s32);

s32 fn_80016ED0(s32 arg0) {
    s16 *var_r30;
    s16 temp_r3;
    s32 temp_r0;
    s32 temp_r29;
    s32 temp_r5;
    s32 var_r0;
    s32 lim;

    lim = arg0 + 2;
    while (lbl_80385BD8 >= lim) {
        if (lbl_80385BD8 < 2) {
            var_r0 = -1;
        } else {
            temp_r5 = *((s32 *) &lbl_80385BD8) - 1;
            temp_r29 = lbl_8029AD90[temp_r5];
            lbl_80385BD8 = temp_r5;

            var_r30 = (s16 *) lbl_80221C7C[temp_r29];
            while ((temp_r3 = *var_r30) >= 0) {
                fn_80160B24((s32) temp_r3);
                var_r30++;
            }

            temp_r0 = lbl_8029AECC[lbl_80385BD8];
            lbl_80385BE4 = temp_r0;
            lbl_80385BF0 = temp_r0;
            fn_8017B3E8(temp_r29 + 2);
            var_r0 = 0;
        }
        if (var_r0 != 0) {
            lbl_80385BE8 = 0xFF;
        }
    }
    return 0;
}
