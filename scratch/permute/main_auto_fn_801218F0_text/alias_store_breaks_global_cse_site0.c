#include "types.h"

u64 fn_8015D214(void *);                            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8025F760;
extern f32 lbl_8038A6D8;

u32 fn_801218F0(u32 arg0, f32 farg0) {
    u8 sp8;
    M2C_UNK *(*temp_r12)(u32);
    M2C_UNK *var_r3;
    f32 temp_f31;
    s32 var_r28;
    u8 temp_r5;
    u8 *var_r29;

    var_r3 = &lbl_8025F760;
    var_r29 = M2C_FIELD(arg0, void **, 0xC0);
    *((s32 *) &temp_f31) = lbl_8038A6D8;
    var_r28 = 0;
loop_5:
    if (var_r28 < (s8) M2C_FIELD(arg0, u8 *, 0xC4)) {
        temp_r5 = M2C_FIELD(var_r29, u8 *, 0xB1);
        sp8 = ((temp_r5 >> 4U) & 1 & ~2) | ((temp_r5 >> 4U) & 2);
        if (fn_80070990(M2C_FIELD(var_r29, void **, 0xA8), (s32) (var_r29 + 0x40), (s32) temp_r5) > temp_f31) {
            fn_801621B0((s32) M2C_FIELD(var_r29, void **, 0xA8), (s32) (u32) fn_8015D214(var_r29 + 0x40));
            var_r3 = (M2C_UNK *)1;
            M2C_FIELD(var_r29, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r29, u8 *, 0xB1) | 4);
        } else {
            var_r3 = NULL;
            M2C_FIELD(var_r29, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r29, u8 *, 0xB1) & ~4);
        }
        var_r28 += 1;
        var_r29 += 0xC0;
        goto loop_5;
    }
    temp_r12 = M2C_FIELD(arg0, M2C_UNK *(**)(u32), 0xC8);
    if (temp_r12 != NULL) {
        var_r3 = temp_r12(arg0);
    }
    return (u32) var_r3;
}
