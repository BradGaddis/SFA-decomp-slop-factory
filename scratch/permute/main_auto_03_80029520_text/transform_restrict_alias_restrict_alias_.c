#include "types.h"

extern const f32 lbl_8038711C;

void fn_80029520(void * __restrict arg0, void * __restrict arg1) {
    void *self = arg0;
    u16 s0;
    u32 *var_r6;

    var_r6 = M2C_FIELD(self, u32 **, 0);
    if (var_r6 == NULL) {
        goto block_3;
    }
    if ((u32) *var_r6 != (u32) M2C_FIELD(self, u32 *, 4)) {
        goto block_3;
    }
    goto block_4;
block_3:
    var_r6 = NULL;
block_4:
    if (var_r6 == NULL) {
        goto block_9;
    }
    if ((s32) M2C_FIELD(var_r6, s32 *, 0x34) != 1) {
        goto block_7;
    }
    M2C_FIELD(var_r6, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0x30);
    M2C_FIELD(var_r6, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 0x34);
    M2C_FIELD(var_r6, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 0x38);
    M2C_FIELD(var_r6, f64 *, 0xE0) = (f64) M2C_FIELD(arg1, f64 *, 0);
    M2C_FIELD(var_r6, f64 *, 0xE8) = (f64) M2C_FIELD(arg1, f64 *, 8);
    M2C_FIELD(var_r6, f64 *, 0xF0) = (f64) M2C_FIELD(arg1, f64 *, 0x10);
    M2C_FIELD(var_r6, f64 *, 0xF8) = (f64) M2C_FIELD(arg1, f64 *, 0x18);
    M2C_FIELD(var_r6, f64 *, 0x100) = (f64) M2C_FIELD(arg1, f64 *, 0x20);
    M2C_FIELD(var_r6, f64 *, 0x108) = (f64) M2C_FIELD(arg1, f64 *, 0x28);
    M2C_FIELD(var_r6, f64 *, 0x110) = (f64) M2C_FIELD(arg1, f32 *, 0x30);
    M2C_FIELD(var_r6, f64 *, 0x118) = (f64) M2C_FIELD(arg1, f32 *, 0x38);
    M2C_FIELD(var_r6, f64 *, 0x110) = (f32) lbl_8038711C;
    M2C_FIELD(var_r6, f32 *, 0x114) = (f32) lbl_8038711C;
    M2C_FIELD(var_r6, f64 *, 0x118) = (f32) lbl_8038711C;
    M2C_FIELD(var_r6, s16 *, 0xCE) = 0;
    return;
block_7:
    M2C_FIELD(self, u32 **, 0) = NULL;
    return;
block_9:
    M2C_FIELD(self, u32 **, 0) = NULL;
    return;
}

void fn_800295EC(void *self) {
    M2C_FIELD(self, s32 *, 4) = (s32) M2C_ERROR(/* Read from unset register $r0 */);
    return;
}
