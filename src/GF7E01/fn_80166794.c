#include "types.h"

extern u32 fn_80169320(u32);
extern void fn_8012E91C(u32, u32);
extern u32 lbl_80385790;

u32 fn_80166794(u32 arg0) {
    s32 var_r30;
    u16 temp_r29;
    u32 temp_r0;
    u32 var_r3;
    void *temp_r4;
    u8 *var_r28;

    var_r3 = fn_80169320(arg0);
    if (var_r3 != 0) {
        temp_r0 = M2C_FIELD(var_r3, u32 *, 0xC);
        if (temp_r0 != 0) {
            var_r3 = temp_r0;
        }
        var_r28 = (u8 *)(var_r3 + 0x20);
        if ((u32) M2C_FIELD(var_r3, u32 *, 0x44) != 0U) {
            temp_r29 = M2C_FIELD(var_r3, u16 *, 0xA);
            for (var_r30 = 0; var_r30 < (s32) temp_r29; var_r30++, var_r28 += 0x80) {
                temp_r4 = M2C_FIELD(var_r28, void **, 0x24);
                var_r3 = (u32) M2C_FIELD(temp_r4, u8 *, 9);
                if ((s8) var_r3 != 0) {
                    if ((s8) var_r3 == 2) {
                        fn_8012E91C(lbl_80385790, M2C_FIELD(temp_r4, u32 *, 0x220));
                    }
                    M2C_FIELD(M2C_FIELD(var_r28, void **, 0x24), u8 *, 9) = 0U;
                    var_r3 = (u32) M2C_FIELD(var_r28, void **, 0x24);
                    M2C_FIELD(var_r3, s8 *, 8) = 0;
                }
            }
        }
    }
    return var_r3;
}
