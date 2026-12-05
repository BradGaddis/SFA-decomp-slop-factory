#include "types.h"

extern f32 lbl_80385B08;
extern f32 lbl_12_rodata_870;
extern f32 lbl_12_rodata_8A4;
extern u8 lbl_802B2900[];
extern u8 lbl_80223CE8[];

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

extern void fn_8003CFD0(void *, void *);
extern void fn_8001DA20(s32, void *);
extern f32 fn_8015ECE4(void *);
extern void fn_80067A14(s32);
extern f32 fn_80124060(void *, void *, s32, f32);
extern f32 fn_800679D4(s32);
extern void fn_8008C92C(void *, void *, void *, void *, s32, s32, s32, f32);

void fn_12_12E5C(u8 *arg0) {
    Vec v __attribute__((aligned(16)));
    s32 temp_r3;
    f32 var_f1;
    f32 temp_f4;
    f32 t0;
    f32 t1;
    f32 t2;

    if ((M2C_FIELD(arg0, u32 *, 0xFC) != M2C_FIELD(arg0, u32 *, 0x10)) || (M2C_FIELD(arg0, u32 *, 0x100) != M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x10), u32 *, 0))) {
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) ((f32) M2C_FIELD(arg0, s32 *, 0x94) + (lbl_80385B08 * (f32) ((M2C_FIELD(arg0, s32 *, 0xF4) << 0x10) / 360)));
    if (M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x10), s32 *, 0x34) == 0) {
        goto tail;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0xF9) == 0) {
        M2C_FIELD(arg0, f32 *, 0xEC) = M2C_FIELD(arg0, f32 *, 0xF0);
    } else {
        M2C_FIELD(arg0, f32 *, 0xEC) = M2C_FIELD(arg0, f32 *, 0xEC) - (M2C_FIELD(arg0, f32 *, 0xF0) * lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0xEC) <= lbl_12_rodata_870) {
            M2C_FIELD(arg0, f32 *, 0xEC) = lbl_12_rodata_870;
        }
    }
    temp_f4 = M2C_FIELD(arg0, f32 *, 0xEC);
    if (temp_f4 > lbl_12_rodata_870) {
        t0 = M2C_FIELD(arg0, f32 *, 0xE0) * temp_f4;
        t1 = M2C_FIELD(arg0, f32 *, 0xE4) * temp_f4;
        t2 = M2C_FIELD(arg0, f32 *, 0xE8) * temp_f4;
        M2C_FIELD(arg0, f32 *, 0x80) = M2C_FIELD(arg0, f32 *, 0x80) + t0;
        M2C_FIELD(arg0, f32 *, 0x84) = M2C_FIELD(arg0, f32 *, 0x84) + t1;
        M2C_FIELD(arg0, f32 *, 0x88) = M2C_FIELD(arg0, f32 *, 0x88) + t2;
    }
    fn_8001DA20(0, &v);
    v.x = v.x - M2C_FIELD(arg0, f32 *, 0x80);
    v.y = v.y - M2C_FIELD(arg0, f32 *, 0x84);
    v.z = v.z - M2C_FIELD(arg0, f32 *, 0x88);
    var_f1 = fn_8015ECE4(&v);
    if ((var_f1 > lbl_12_rodata_8A4) && ((s8) M2C_FIELD(arg0, u8 *, 0xF8) == 0)) {
        temp_r3 = M2C_FIELD(arg0, s32 *, 0x34);
        if (temp_r3 >= 0) {
            fn_80067A14(temp_r3);
            M2C_FIELD(arg0, u16 *, 0xC8) = M2C_FIELD(arg0, u16 *, 0xC8) & 0xFFFFDFFF;
        }
        var_f1 = fn_80124060(arg0, arg0 + 0x80, 0x41, *(f32 *) (lbl_80223CE8 + 0x11B8));
    } else {
        temp_r3 = M2C_FIELD(arg0, s32 *, 0x34);
        if (temp_r3 >= 0) {
            var_f1 = fn_800679D4(temp_r3);
            M2C_FIELD(arg0, u16 *, 0xC8) = M2C_FIELD(arg0, u16 *, 0xC8) | 0x2000;
        }
    }
tail:
    fn_8008C92C(arg0 + 0x80, arg0 + 0x120, arg0 + 0x138, arg0 + 0x110, 0, 6, 0, var_f1);
}
