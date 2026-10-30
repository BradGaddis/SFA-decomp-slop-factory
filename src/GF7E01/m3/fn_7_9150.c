#include "types.h"

extern u8 lbl_7_data_CE8[];
extern const f32 lbl_7_rodata_2E0;
extern const f32 lbl_7_rodata_2E4;
extern const f32 lbl_7_rodata_2E8;
extern const f32 lbl_7_rodata_2EC;
extern const f32 lbl_7_rodata_2F0;
extern const f32 lbl_7_rodata_2F4;
extern const f32 lbl_7_rodata_2F8;
extern const f32 lbl_7_rodata_2FC;
extern const f32 lbl_7_rodata_300;
extern const f32 lbl_7_rodata_304;
extern void fn_801775E4(void);
extern void fn_8017703C(f32, f32, f32, f32, f32, f32);
extern void fn_801803D0(u32, f32, f32, f32);
extern void fn_800A0EEC(s32, s32, s32, s32, f32, f32, f32, f32);
extern void fn_80177604(void);
extern void fn_8018079C(f32, f32, f32, f32, f32, f32);

void fn_7_9150(u8 *arg0)
{
    s32 i = *(s32 *)(arg0 + 0x68);
    lbl_7_data_CE8[i * 0x10 + 8] = 1;
    if (*(s32 *)(arg0 + 0x34) >= 2) {
        fn_801775E4();
        fn_8017703C(lbl_7_rodata_2E0, lbl_7_rodata_2E0, lbl_7_rodata_2E4,
                    lbl_7_rodata_2E8, lbl_7_rodata_2E0, lbl_7_rodata_2EC);
        fn_801803D0(0x1555, lbl_7_rodata_2F0, lbl_7_rodata_2F4,
                    lbl_7_rodata_2F8);
        fn_800A0EEC(0, 0, 0x280, 0x1C0, lbl_7_rodata_2E0, lbl_7_rodata_2E0,
                    lbl_7_rodata_2E0, *(f32 *)(arg0 + 0x54) / lbl_7_rodata_2FC);
        fn_80177604();
        fn_8018079C(lbl_7_rodata_2E0, lbl_7_rodata_2E4, lbl_7_rodata_2E8,
                    lbl_7_rodata_2E0, lbl_7_rodata_300, lbl_7_rodata_304);
    }
}
