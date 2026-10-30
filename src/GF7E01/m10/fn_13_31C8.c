#include "types.h"

extern u32 fn_8003D1D4();
extern u32 fn_8002010C();
extern u32 fn_13_30C8();
extern u8 lbl_802B2900[];
extern const f32 lbl_13_rodata_204[];
extern const f32 lbl_13_rodata_208[];
extern const f32 lbl_13_rodata_210[];

u32 fn_13_31C8(u32 arg0, u8 *arg1) {
    u32 obj;

    obj = (u32) fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (obj != 0) {
        fn_8002010C(obj, 0, 0);
        *(u32 *)(obj + 0x20) = (u32) fn_13_30C8;
        *(s32 *)(obj + 0x4C) = *(s16 *)(arg1 + 0x14);
        *(f32 *)(obj + 0x54) = lbl_13_rodata_204[0];
        *(f32 *)(obj + 0x58) = (f32)(*(s16 *)(arg1 + 0x16)) / lbl_13_rodata_208[0];
        *(f32 *)(obj + 0x50) = (f32)(*(s16 *)(arg1 + 0x18));
        *(f32 *)(obj + 0x40) = *(f32 *)(arg1 + 8);
        *(f32 *)(obj + 0x44) = *(f32 *)(arg1 + 0xC);
        *(f32 *)(obj + 0x48) = *(f32 *)(arg1 + 0x10);
    }
    return obj;
}
