#include "types.h"

extern M2C_UNK fn_80160B24();
extern void fn_8017B3E8(u32);
extern s32 lbl_80385BD8;
extern s32 lbl_80385BE4;
extern s32 lbl_80385BE8;
extern s32 lbl_80385BF0;
extern u8 lbl_80221C7C[];
extern u8 lbl_8029AD90[];
extern u8 lbl_8029AECC[];

s32 fn_80016ED0(s32 arg0) {
    u16 s0;
    s16 *var_r30;
    s16 temp_r3;
    s32 temp_r0;
    s32 temp_r29;
    s32 temp_r5;
    s32 var_r0;
    u8 *var_r4;

while ((s32) lbl_80385BD8 >= (s32) (arg0 + 2)) {
        if ((s32) lbl_80385BD8 < 2) {
            var_r0 = -1;
        } else {
            temp_r5 = lbl_80385BD8 - 1;
            var_r4 = lbl_8029AD90;
            temp_r29 = *(lbl_8029AD90 + (temp_r5 * 4));
            lbl_80385BD8 = temp_r5;
            var_r30 = (short *) (*(lbl_80221C7C + (temp_r29 * 4)));
loop_5:
            temp_r3 = *var_r30;
            if (temp_r3 >= 0) {
                var_r4 = (u8 *) (u32) (u64) fn_80160B24((s32) temp_r3, (s32) var_r4);
                var_r30 += 2;
                goto loop_5;
            }
            temp_r0 = *(lbl_8029AECC + (lbl_80385BD8 * 4));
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
