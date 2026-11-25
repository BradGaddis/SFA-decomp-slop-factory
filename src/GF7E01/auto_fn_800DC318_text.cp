#include "types.h"

typedef struct { f32 x, y, z; } M2C_VEC3;
typedef struct { M2C_VEC3 v0, v1, v2, v3, v4, v5; } M2C_WORK;

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" u8 *lbl_803861D8;
extern "C" void *lbl_803861DC;
extern "C" void *lbl_803861E0;

extern "C" u32 fn_800D9878(u32, u32, u32);
extern "C" u32 fn_800D9AA4(u32, u32, u32, u32, u32);
extern "C" u32 fn_800DC318(u32 arg0, u32 arg1, u32 arg2) {
    M2C_WORK w;
    f32 *var_r4;
    f32 *var_r4_2;
    f32 temp_f3;
    f32 temp_f4;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r6;
    u8 temp_r6_2;
    u32 var_r3;
    u8 *inner;
    u8 **base;
    u8 *tail_base;

    if ((s32) arg2 == 0) {
        base = (u8 **)arg1;
        inner = *(base += 2);
        var_r4_2 = (f32 *)((u8 *)base + *(u8 *)(inner + 8));
        w.v5.x = M2C_FIELD(var_r4_2, f32 *, 0);
        w.v5.y = M2C_FIELD(var_r4_2, f32 *, 4);
        w.v5.z = M2C_FIELD(var_r4_2, f32 *, 8);
        goto block_15;
    }
    temp_r6 = M2C_FIELD(lbl_803861E0, u8 *, 0x70);
    if (temp_r6 == 0) {
        base = (u8 **)((u8 *)arg1 + 8);
        inner = *base;
        var_r4_2 = (f32 *)((u8 *)base + *(u8 *)(inner + 8));
        w.v5.x = M2C_FIELD(var_r4_2, f32 *, 0);
        w.v5.y = M2C_FIELD(var_r4_2, f32 *, 4);
        w.v5.z = M2C_FIELD(var_r4_2, f32 *, 8);
        temp_r0 = M2C_FIELD(lbl_803861DC, u8 *, 0x50);
        if (temp_r0 != 0) {
            temp_f3 = M2C_FIELD(arg1, f32 *, 0);
            temp_f4 = M2C_FIELD(lbl_803861E0, f32 *, 0x6C);
            if (temp_f3 < temp_f4) {
                var_r4 = (f32 *)(arg1 + temp_r0);
                var_r4_2 = &w.v4.x;
                w.v4.z = M2C_FIELD(var_r4, f32 *, 8) * temp_f3;
                w.v4.x = M2C_FIELD(var_r4, f32 *, 0) * temp_f3;
                w.v4.y = M2C_FIELD(var_r4, f32 *, 4) * temp_f3;
            } else {
                var_r4 = (f32 *)(arg1 + temp_r0);
                var_r4_2 = &w.v3.x;
                w.v3.z = M2C_FIELD(var_r4, f32 *, 8) * temp_f4;
                w.v3.x = M2C_FIELD(var_r4, f32 *, 0) * temp_f4;
                w.v3.y = M2C_FIELD(var_r4, f32 *, 4) * temp_f4;
            }
            w.v5.x -= M2C_FIELD(var_r4_2, f32 *, 0);
            w.v5.y -= M2C_FIELD(var_r4_2, f32 *, 4);
            w.v5.z -= M2C_FIELD(var_r4_2, f32 *, 8);
        }
        goto block_15;
    }
    if (M2C_FIELD(arg1, u8 *, 4) & 4) {
        if ((s32) arg2 != (s32) (temp_r6 + 1)) {
            fn_800D9AA4((u32) &w.v2.x, arg1, arg2 - 1, (u32) temp_r6, (u32) lbl_803861E0);
            w.v5.x = w.v2.x;
            w.v5.y = w.v2.y;
            w.v5.z = w.v2.z;
            goto block_15;
        }
        return fn_800D9878(arg0, arg1, arg2 - 1);
    }
    temp_r6_2 = M2C_FIELD(lbl_803861DC, u8 *, 0x55);
    if ((s32) arg2 != (s32) M2C_FIELD(arg1 + temp_r6_2 + 9, u8 *, 0)) {
        fn_800D9AA4((u32) &w.v1.x, arg1, arg2, (u32) temp_r6_2, (u32) lbl_803861E0);
        w.v5.x = w.v1.x;
        w.v5.y = w.v1.y;
        w.v5.z = w.v1.z;
    } else {
        return fn_800D9878(arg0, arg1, arg2);
    }
block_15:
    var_r3 = M2C_FIELD(lbl_803861D8, u8 *, 0x1A8);
    if (((u32) (-(s32) var_r3 | var_r3) >> 31) != 0) {
        tail_base = lbl_803861D8;
        inner = *(u8 **)(tail_base += 0x6C);
        temp_r0_2 = *(u8 *)(inner + 7);
        if (temp_r0_2 != 0) {
            var_r3 = (u32) (tail_base + temp_r0_2);
        } else {
            var_r3 = 0;
        }
        var_r4_2 = &w.v0.x;
        w.v0.z = M2C_FIELD(var_r3, f32 *, 0x2C) + ((w.v5.z * M2C_FIELD(var_r3, f32 *, 0x20)) + ((w.v5.x * M2C_FIELD(var_r3, f32 *, 8)) + (w.v5.y * M2C_FIELD(var_r3, f32 *, 0x14))));
        w.v0.x = M2C_FIELD(var_r3, f32 *, 0x24) + ((w.v5.z * M2C_FIELD(var_r3, f32 *, 0x18)) + ((w.v5.x * M2C_FIELD(var_r3, f32 *, 0)) + (w.v5.y * M2C_FIELD(var_r3, f32 *, 0xC))));
        w.v0.y = M2C_FIELD(var_r3, f32 *, 0x28) + ((w.v5.z * M2C_FIELD(var_r3, f32 *, 0x1C)) + ((w.v5.x * M2C_FIELD(var_r3, f32 *, 4)) + (w.v5.y * M2C_FIELD(var_r3, f32 *, 0x10))));
    } else {
        var_r4_2 = &w.v5.x;
    }
    ((u32 *)arg0)[0] = ((u32 *)var_r4_2)[0];
    ((u32 *)arg0)[1] = ((u32 *)var_r4_2)[1];
    ((u32 *)arg0)[2] = ((u32 *)var_r4_2)[2];
    return (u32) var_r3;
}