#include "types.h"

extern s8 fn_21_7920(s32);
extern u8 lbl_21_bss_120[];
extern u8 lbl_21_bss_37C[];
extern u8 lbl_21_data_7750[];
extern f32 lbl_21_rodata_124[];

s16 fn_21_79E0(void) {
    s16 r;

    if (lbl_21_bss_120[0] == 0) {
        if (*(u16 *) (lbl_21_bss_120 + 0x3E) == 0) {
            return 0;
        }
        *(u16 *) (lbl_21_bss_120 + 0x3E) -= 1;
        lbl_21_bss_120[0x1C] = (u8) *(u16 *) (lbl_21_bss_120 + 0x3E);
    }
    *(s32 *) (lbl_21_bss_120 + 4) += *(s32 *) (lbl_21_bss_120 + 8);
    r = (s16) (lbl_21_bss_120[0x1C] * fn_21_7920(*(s32 *) (lbl_21_bss_120 + 4)));
    *(u16 *) (lbl_21_bss_120 + 4) = 0;
    *(u16 *) (lbl_21_bss_120 + 0x3E) = lbl_21_bss_120[0x1C];
    if (lbl_21_bss_120[0x28] != 0 && *(u32 *) lbl_21_bss_37C != 0) {
        u32 n = ++*(u32 *) (lbl_21_bss_120 + 0x20);
        if (n % *(u32 *) (lbl_21_bss_120 + 0x24) == 0) {
            switch (*(s32 *) (lbl_21_bss_120 + 0x14)) {
            case 0:
                if (*(u16 *) (lbl_21_bss_120 + 0x2A) != 0) {
                    *(u16 *) (lbl_21_bss_120 + 0x2A) -= 1;
                } else {
                    lbl_21_bss_120[0] = 0;
                }
                break;
            case 1:
                if (*(u16 *) (lbl_21_bss_120 + 0x2A) != 0) {
                    *(u16 *) (lbl_21_bss_120 + 0x2A) -= 1;
                } else {
                    *(u16 *) (lbl_21_bss_120 + 0x2A) = 0xF;
                }
                break;
            }
            lbl_21_bss_120[0x1C] = (u8) (s32) (lbl_21_rodata_124[0]
                * *(f32 *) (lbl_21_data_7750 + *(u16 *) (lbl_21_bss_120 + 0x2A) * 4));
        }
    }
    if (*(u32 *) (lbl_21_bss_120 + 0x14) == 0) {
        if (*(u32 *) lbl_21_bss_37C != 0 && *(u32 *) (lbl_21_bss_120 + 0x10) != 0) {
            *(u32 *) (lbl_21_bss_120 + 0x10) -= 1;
        }
        if (*(u32 *) (lbl_21_bss_120 + 0x10) == 0) {
            lbl_21_bss_120[0] = 0;
        }
    }
    return r;
}
