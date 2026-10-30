#include "types.h"

extern f32 lbl_13_data_B8[];
extern const f32 lbl_13_rodata_390[];
extern const f32 lbl_13_rodata_398[];
extern const f32 lbl_13_rodata_39C[];

s32 fn_13_3B3C(s32 unused, u8 *arg1) {
    *lbl_13_data_B8 = (f32)(*(s16 *)(arg1 + 0x16)) / lbl_13_rodata_398[0];
    *(f32 *)((u8 *)lbl_13_data_B8 + 4) = (f32)(*(s16 *)(arg1 + 0x18)) / lbl_13_rodata_39C[0];
    *(s16 *)((u8 *)lbl_13_data_B8 + 0xC) = *(s16 *)(arg1 + 0x1A);
    return 0;
}
