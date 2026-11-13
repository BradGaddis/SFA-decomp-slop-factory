#include "types.h"

extern const f32 lbl_13_rodata_188[];
extern const f32 lbl_13_rodata_1A4[];
extern const f32 lbl_13_rodata_198[];
extern const f32 lbl_13_rodata_1B0[];
extern u8 lbl_13_bss_450[];
extern u8 lbl_13_bss_460[];
extern u8 lbl_802A3050[];
extern void fn_80030E34();
extern f32 fn_800284DC();

f32 fn_13_2560(u8 * __restrict a, u8 * __restrict b, s32 n) {
    u8 *self = a;
    u8 *p;
    f32 buf[4] __attribute__((aligned(16)));

    if (n < 0 || n >= 0xA8) {
        return lbl_13_rodata_188[0];
    }
    p = *(u8 **) lbl_13_bss_450;
    if (p != NULL && *(u32 *) p == *(u32 *) (lbl_13_bss_450 + 4)) {
        p = *(u8 **) lbl_13_bss_450;
    } else {
        p = NULL;
    }
    if (p == NULL) {
        return lbl_13_rodata_1A4[0];
    }
    fn_80030E34(buf, b, lbl_13_bss_460, p + 0x80,
                (f32) (*(s16 *) (lbl_802A3050 + n * 0x28)) / lbl_13_rodata_1B0[0]);
    return fn_800284DC(self, b, buf, n);
}
