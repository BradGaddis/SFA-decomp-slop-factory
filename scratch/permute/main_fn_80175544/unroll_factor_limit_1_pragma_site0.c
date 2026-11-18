#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FB050;
extern s32 lbl_80386920;
extern void *__restrict lbl_803869F0;
extern void *__restrict lbl_80386A1C;

u32 fn_80175544(u32 arg0, u32 arg1) {
    u8 *var_r5;
    s32 temp_r0_4;
    u32 temp_r0_2;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r3;
    u32 var_r4;
    void *__restrict temp_r0;
    void *__restrict temp_r3;
    s32 temp_r0_3;
    u8 *temp_r5_2;
    u8 *temp_r5;
    u8 *temp_r5_3;
    void *__restrict temp_r8;
    u32 b0;

    var_r3 = arg0;
    var_r4 = arg1;
    temp_r0 = (void *)(M2C_FIELD(((u8 *)&lbl_802FB050 + (lbl_80386920 * 4)), s32 *, 0x28) - 0xC);
    if ((void *) lbl_803869F0 != NULL) {
        M2C_FIELD(lbl_80386A1C, void **, 4) = temp_r0;
    } else {
        lbl_803869F0 = temp_r0;
    }
    var_r5 = temp_r0;
    if (var_r4 > 0U) {
        temp_r0_2 = var_r4 >> 2U;
        var_ctr = temp_r0_2;
        if (temp_r0_2 != 0) {
            do {
                temp_r5 = var_r5 - 0xC;
                M2C_FIELD(var_r5, s32 *, 0) = (s32) M2C_FIELD(var_r3, s32 *, 0);
                M2C_FIELD(var_r5, s32 *, 8) = (s32) M2C_FIELD(var_r3, s32 *, 4);
                M2C_FIELD(var_r5, void **, 4) = temp_r5;
                temp_r5_2 = temp_r5 - 0xC;
                M2C_FIELD(temp_r5, s32 *, 0) = (s32) M2C_FIELD(var_r3, s32 *, 8);
                M2C_FIELD(temp_r5, s32 *, 8) = (s32) M2C_FIELD(var_r3, s32 *, 0xC);
                M2C_FIELD(temp_r5, void **, 4) = temp_r5_2;
                temp_r5_3 = temp_r5_2 - 0xC;
                M2C_FIELD(temp_r5_2, s32 *, 0) = (s32) M2C_FIELD(var_r3, s32 *, 0x10);
                M2C_FIELD(temp_r5_2, s32 *, 8) = (s32) M2C_FIELD(var_r3, s32 *, 0x14);
                M2C_FIELD(temp_r5_2, void **, 4) = temp_r5_3;
                var_r5 = temp_r5_3 - 0xC;
                M2C_FIELD(temp_r5_3, s32 *, 0) = (s32) M2C_FIELD(var_r3, s32 *, 0x18);
                temp_r0_3 = M2C_FIELD(var_r3, s32 *, 0x1C);
                var_r3 += 0x20;
                M2C_FIELD(temp_r5_3, s32 *, 8) = temp_r0_3;
                M2C_FIELD(temp_r5_3, void **, 4) = var_r5;
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r4 &= 3;
            if (var_r4 != 0) {
                goto block_7;
            }
        } else {
block_7:
            var_ctr_2 = var_r4;
            do {
                temp_r8 = var_r5;
                var_r5 -= 0xC;
                M2C_FIELD(temp_r8, s32 *, 0) = (s32) M2C_FIELD(var_r3, s32 *, 0);
                temp_r0_4 = M2C_FIELD(var_r3, s32 *, 4);
                var_r3 += 8;
                M2C_FIELD(temp_r8, s32 *, 8) = temp_r0_4;
                M2C_FIELD(temp_r8, void **, 4) = var_r5;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r8 */), s32 *, 4) = 0;
    temp_r3 = (u8 *)&lbl_802FB050 + (lbl_80386920 * 4);
    lbl_80386A1C = M2C_ERROR(/* Read from unset register $r8 */);
    M2C_FIELD(temp_r3, s32 *, 0x28) = (s32) M2C_ERROR(/* Read from unset register $r8 */);
    return (u32) temp_r3;
}
