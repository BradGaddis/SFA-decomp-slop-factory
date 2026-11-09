#include "types.h"

extern f32 fn_8003C92C(f32, f32);
extern void fn_800D335C(void *, void *, void *, u32, void *, u32, u32, u32, f32, f32);
extern const f32 lbl_80385B08;
extern const f32 lbl_15_rodata_C0;
extern const f32 lbl_15_rodata_1B8;
extern const f32 lbl_15_rodata_1BC;
extern const f32 lbl_15_rodata_16C;
extern const f32 lbl_15_rodata_128;
extern const f32 lbl_15_rodata_108;
extern const f32 lbl_15_rodata_12C;

void fn_15_39F4(u8 *self) {
    u8 *p = *(u8 **)(*(u8 **)(self + 0x10) + 0x10);
    u8 out[8];
    f32 v[3];
    s32 i;

    if (*(u8 *)(p + 0x12B) == 0)
        return;
    *(f32 *)(self + 0x100) -= lbl_80385B08;
    if (*(f32 *)(self + 0x100) <= lbl_15_rodata_C0) {
        for (i = 0; i < 10; i++) {
            u8 *q = *(u8 **)(self + 0x104 + i * 8);
            u8 flag = 0;
            if (q != NULL) {
                if (*(u32 *)q == *(u32 *)(self + 0x108 + i * 8))
                    flag = 1;
            }
            if (flag != 0)
                continue;
            v[0] = *(f32 *)(self + 0x70) +
                   fn_8003C92C(lbl_15_rodata_1B8, lbl_15_rodata_1BC);
            v[1] = *(f32 *)(self + 0x74) +
                   fn_8003C92C(lbl_15_rodata_16C, lbl_15_rodata_1BC);
            v[2] = *(f32 *)(self + 0x78) - lbl_15_rodata_1BC;
            fn_800D335C(out, self + 0x104 + i * 8, self, 0xBF, v, 0, 0, 1,
                        lbl_15_rodata_128, *(f32 *)(self + 0x78));
            *(f32 *)(self + 0x100) = fn_8003C92C(lbl_15_rodata_108,
                                                 lbl_15_rodata_12C);
            break;
        }
    }
}
