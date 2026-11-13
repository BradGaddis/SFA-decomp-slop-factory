#include "types.h"

typedef struct S_fn_8018BCEC_0 {
    u8 pad_000[0x8];
    s32 f_008;
    u8 pad_00C[0x8];
    s32 f_014;
} S_fn_8018BCEC_0;
extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);
extern void fn_8018CE8C(s32, s32, s32, ...);
extern void fn_80192BD4(void *);
extern u8 lbl_80215F44[];
extern u8 lbl_802FD048[];
extern u8 lbl_80301848[];
extern u8 lbl_80301C48[];

void fn_8018BCEC(void * __restrict arg0) {
    void *self = arg0;
    s32 temp_r0;
    s32 temp_r27;
    s32 temp_r29;
    s32 temp_r30;
    s32 var_ctr;
    s32 var_r5;
    s32 var_r6;
    u8 *var_r3;
    u8 *var_r4;
    void *temp_r3;
    void *temp_r5;

    temp_r30 = M2C_FIELD(self, s32 *, 0x14);
    temp_r27 = temp_r30 * 4;
    temp_r29 = OSDisableInterrupts();
    temp_r3 = (void *)(*(lbl_80301848 + temp_r27));
    if (temp_r3 != NULL) {
        fn_80192BD4(temp_r3);
        *(lbl_80301848 + temp_r27) = 0;
        M2C_FIELD((lbl_802FD048 + (temp_r30 * 0x48)), s32 *, 0x2C) = 0;
        var_r4 = lbl_80301C48;
        var_r6 = 0;
        do {
            temp_r0 = M2C_FIELD(var_r4, s32 *, 0);
            var_r3 = var_r4;
            var_r5 = 0;
            var_ctr = temp_r0;
            if (temp_r0 > 0) {
loop_3:
                if (temp_r30 == (s32) M2C_FIELD(var_r3, s32 *, 8)) {
                    temp_r5 = var_r4 + (var_r5 * 4);
                    M2C_FIELD(var_r4, s32 *, 4) = (s32) (M2C_FIELD(var_r4, s32 *, 4) - 1);
                    M2C_FIELD(temp_r5, s32 *, 8) = -1;
                    M2C_FIELD(temp_r5, s32 *, 0xF8) = -1;
                } else {
                    var_r3 += 4;
                    var_r5 += 1;
                    var_ctr -= 1;
                    if (var_ctr != 0) {
                        goto loop_3;
                    }
                }
            }
            var_r6 += 1;
            var_r4 += 0x1E8;
        } while (var_r6 < 0x20);
    }
    OSRestoreInterrupts(temp_r29);
    fn_8018CE8C((s32) lbl_80215F44, (s32) self, M2C_FIELD(self, s32 *, 0x14));
}
