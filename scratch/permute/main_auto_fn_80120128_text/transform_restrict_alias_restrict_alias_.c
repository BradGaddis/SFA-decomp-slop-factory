#include "types.h"

u64 fn_8015D214(void *);                            /* extern */
extern const f32 lbl_8038A6D8;

void fn_80120128(void * __restrict arg0) {
    void *self = arg0;
    f32 temp_f31;
    s32 var_r0;
    s32 var_r30;
    u8 *var_r31;

    var_r31 = M2C_FIELD(self, void **, 0xC0);
    var_r30 = 0;
    temp_f31 = lbl_8038A6D8;
loop_5:
    var_r0 = 0x14;
    if (fn_8001CDA4() != 0) {
        var_r0 = 0x11;
    }
    if (var_r30 < var_r0) {
        if (fn_80070990(M2C_FIELD(var_r31, void **, 0xA8), (s32) (var_r31 + 0x40)) > temp_f31) {
            fn_801621B0((s32) M2C_FIELD(var_r31, void **, 0xA8), (s32) (u32) fn_8015D214(var_r31 + 0x40));
            M2C_FIELD(var_r31, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r31, u8 *, 0xB1) | 4);
        } else {
            M2C_FIELD(var_r31, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r31, u8 *, 0xB1) & ~4);
        }
        var_r30 += 1;
        var_r31 += 0xC0;
        goto loop_5;
    }
}
