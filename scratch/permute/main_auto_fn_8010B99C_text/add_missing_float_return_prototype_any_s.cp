#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800317AC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" f32 lbl_80385B00;
extern "C" const f32 lbl_80385B08;
extern "C" f32 lbl_803863D0;
extern "C" const f32 lbl_8038A150;
extern "C" f32 lbl_8038A154;
extern "C" const f32 lbl_8038A158;
extern "C" f32 lbl_8038A198;
extern "C" const f32 lbl_8038A1B0;
extern "C" f32 lbl_8038A1C8;
extern "C" const f32 lbl_8038A1CC;
extern "C" const f32 lbl_8038A1D0;
extern "C" const f32 lbl_8038A1D4;
extern "C" f32 lbl_8038A1D8;
extern "C" f32 lbl_8038A1DC;
extern "C" const f32 lbl_8038A1E0;
extern "C" const f32 lbl_8038A1E4;
extern "C" f32 lbl_8038A1E8;
extern "C" const f32 lbl_8038A1EC;
extern "C" const f32 lbl_8038A1F0;
extern "C" const f32 lbl_8038A1F4;
extern "C" f32 lbl_8038A1F8;
extern "C" f32 lbl_8038A1FC;
extern "C" f32 lbl_8038A200;
extern "C" const f32 lbl_8038A204;
extern "C" const f32 lbl_8038A208;
extern "C" const f32 lbl_8038A20C;

extern "C" void fn_8010B99C(u32 arg0) {
    u16 s0;
    u32 b0;
    f32 __attribute__((aligned(16))) temp_f0;
    s32 temp_r0;
    f32 temp_ret;
    f32 temp_f1;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_6;
    s32 temp_r0_5;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x90);
    switch (temp_r0) {                              /* switch 1; irregular */
    default:                                        /* switch 1 */
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x94);
        switch (temp_r0_2) {                        /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            if ((s32) M2C_FIELD(arg0, s32 *, 0x98) == 0) {
                M2C_FIELD(arg0, f32 *, 0xA4) = (f32) lbl_8038A150;
                M2C_FIELD(arg0, f32 *, 0xA8) = (f32) lbl_8038A154;
                M2C_FIELD(arg0, f32 *, 0xAC) = (f32) lbl_803863D0;
                M2C_FIELD(arg0, f32 *, 0xB0) = (f32) lbl_8038A150;
                M2C_FIELD(arg0, f32 *, 0xB4) = (f32) lbl_8038A158;
                M2C_FIELD(arg0, f32 *, 0xB8) = (f32) lbl_8038A158;
                M2C_FIELD(arg0, f32 *, 0xBC) = (f32) lbl_8038A158;
                M2C_FIELD(arg0, f32 *, 0xC0) = (f32) lbl_8038A158;
                M2C_FIELD(arg0, s32 *, 0x98) = 1;
            }
            /* add `extern f32 fn_800317AC(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret = fn_800317AC(0x44C, (M2C_UNK)((void *)(M2C_UNK)(M2C_ERROR(/* Read from unset register $r4 */))) , M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            M2C_FIELD(arg0, f32 *, 0xA4) = temp_ret;
            M2C_FIELD(arg0, f32 *, 0xA8) = fn_800317AC(0x44C, (M2C_UNK)((s32) (u32) (*( u64 *)(void *)&(temp_ret))) , M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0xA4) == lbl_8038A1C8) {
                M2C_FIELD(arg0, f32 *, 0xA4) = (f32) lbl_8038A1C8;
                M2C_FIELD(arg0, f32 *, 0xA8) = (f32) lbl_8038A1CC;
                M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                M2C_FIELD(arg0, s32 *, 0x98) = 0;
                return;
            }
            return;
        case 1:                                     /* switch 2 */
            if ((s32) M2C_FIELD(arg0, s32 *, 0x98) == 0) {
                M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A1D0;
                M2C_FIELD(arg0, s32 *, 0x98) = 1;
            }
            M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x9C) == lbl_8038A1D4) {
                M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                M2C_FIELD(arg0, s32 *, 0x98) = 0;
                return;
            }
            break;
        case 2:                                     /* switch 2 */
            M2C_FIELD(arg0, f32 *, 0xA4) = (f32) -((lbl_8038A1D8 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0xA4));
            M2C_FIELD(arg0, f32 *, 0xA8) = (f32) -((lbl_8038A1D8 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0xA8));
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0xA4) == lbl_8038A1DC) {
                M2C_FIELD(arg0, f32 *, 0xA4) = (f32) lbl_8038A1DC;
            }
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0xA8) == lbl_8038A1E0) {
                M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                M2C_FIELD(arg0, s32 *, 0x98) = 0;
                return;
            }
            break;
        case 3:                                     /* switch 2 */
            M2C_FIELD(arg0, f32 *, 0xAC) = fn_800317AC(0x44C, (M2C_UNK)((void *)(M2C_UNK)(M2C_ERROR(/* Read from unset register $r4 */))) , M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0xAC) == lbl_8038A198) {
                M2C_FIELD(arg0, f32 *, 0xAC) = (f32) lbl_8038A198;
                M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                M2C_FIELD(arg0, s32 *, 0x98) = 0;
                return;
            }
            break;
        case 4:                                     /* switch 2 */
            if ((s32) M2C_FIELD(arg0, s32 *, 0x98) == 0) {
                M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A1D0;
                M2C_FIELD(arg0, s32 *, 0x98) = 1;
            }
            M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x9C) == lbl_8038A1D4) {
                M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                M2C_FIELD(arg0, s32 *, 0x98) = 0;
                return;
            }
            break;
        case 5:                                     /* switch 2 */
            M2C_FIELD(arg0, f32 *, 0xA4) = (f32) -((lbl_8038A1D8 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0xA4));
            M2C_FIELD(arg0, f32 *, 0xAC) = (f32) -((lbl_8038A1D8 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0xAC));
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0xA4) == lbl_8038A1B0) {
                M2C_FIELD(arg0, s32 *, 0x90) = 0;
                M2C_FIELD(arg0, s32 *, 0x94) = 0;
                M2C_FIELD(arg0, s32 *, 0x98) = 0;
                return;
            }
            break;
        }
        break;
    case 11:                                        /* switch 1 */
        temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x94);
        switch (temp_r0_3) {                        /* switch 3; irregular */
        case 0:                                     /* switch 3 */
            if ((s32) M2C_FIELD(arg0, s32 *, 0x98) == 0) {
                M2C_FIELD(arg0, f32 *, 0xA4) = (f32) lbl_8038A1DC;
                M2C_FIELD(arg0, f32 *, 0xA8) = (f32) lbl_8038A1E4;
                M2C_FIELD(arg0, s32 *, 0x98) = 1;
            }
            M2C_FIELD(arg0, f32 *, 0xA8) = fn_800317AC(0x44C, (M2C_UNK)((void *)(M2C_UNK)(M2C_ERROR(/* Read from unset register $r4 */))) , M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0xA8) == lbl_8038A198) {
                M2C_FIELD(arg0, f32 *, 0xA4) = (f32) lbl_8038A1DC;
                M2C_FIELD(arg0, f32 *, 0xA8) = (f32) lbl_8038A198;
                M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                M2C_FIELD(arg0, s32 *, 0x98) = 0;
                return;
            }
            break;
        case 1:                                     /* switch 3 */
            if ((s32) M2C_FIELD(arg0, s32 *, 0x98) == 0) {
                M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A1E8;
                M2C_FIELD(arg0, s32 *, 0x98) = 1;
            }
            M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x9C) == lbl_8038A1D4) {
                M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                M2C_FIELD(arg0, s32 *, 0x98) = 0;
                return;
            }
            break;
        case 2:                                     /* switch 3 */
            M2C_FIELD(arg0, f32 *, 0xA4) = (f32) -((lbl_8038A1D8 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0xA4));
            M2C_FIELD(arg0, f32 *, 0xA8) = (f32) -((lbl_8038A1D8 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0xA8));
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0xA4) == lbl_8038A1B0) {
                M2C_FIELD(arg0, s32 *, 0x90) = 0;
                M2C_FIELD(arg0, s32 *, 0x94) = 0;
                M2C_FIELD(arg0, s32 *, 0x98) = 0;
                return;
            }
            break;
        }
        break;
    case 12:                                        /* switch 1 */
        temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x94);
        if ((u32) temp_r0_4 <= 6U) {
            switch (temp_r0_4) {                    /* switch 4 */
            case 0:                                 /* switch 4 */
                if ((s32) M2C_FIELD(arg0, s32 *, 0x98) == 0) {
                    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) M2C_FIELD(arg0, f32 *, 0xA0);
                    M2C_FIELD(arg0, s32 *, 0x98) = 1;
                }
                M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) - lbl_80385B08);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0x9C) == lbl_8038A1D4) {
                    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                    M2C_FIELD(arg0, s32 *, 0x98) = 0;
                    return;
                }
                break;
            case 1:                                 /* switch 4 */
                if ((s32) M2C_FIELD(arg0, s32 *, 0x98) == 0) {
                    M2C_FIELD(arg0, f32 *, 0xA4) = (f32) lbl_8038A150;
                    M2C_FIELD(arg0, f32 *, 0xA8) = (f32) lbl_8038A1EC;
                    M2C_FIELD(arg0, f32 *, 0xAC) = (f32) lbl_8038A1EC;
                    M2C_FIELD(arg0, f32 *, 0xB4) = (f32) lbl_8038A1F0;
                    M2C_FIELD(arg0, f32 *, 0xB8) = (f32) lbl_8038A1F0;
                    M2C_FIELD(arg0, f32 *, 0xBC) = (f32) lbl_8038A1D4;
                    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) lbl_8038A1D4;
                    M2C_FIELD(arg0, s32 *, 0x98) = 1;
                }
                M2C_FIELD(arg0, f32 *, 0xA4) = fn_800317AC(0x44C, (M2C_UNK)((void *)(M2C_UNK)(M2C_ERROR(/* Read from unset register $r4 */))) , M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0xA4) == lbl_8038A1F4) {
                    M2C_FIELD(arg0, f32 *, 0xA4) = (f32) lbl_8038A1F4;
                    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                    M2C_FIELD(arg0, s32 *, 0x98) = 0;
                    return;
                }
                break;
            case 2:                                 /* switch 4 */
                M2C_FIELD(arg0, f32 *, 0xB4) = (f32) -((lbl_8038A1F8 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0xB4));
                M2C_FIELD(arg0, f32 *, 0xBC) = (f32) ((lbl_80385B08 * lbl_8038A1FC) + M2C_FIELD(arg0, f32 *, 0xBC));
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0xB4) == lbl_8038A158) {
                    M2C_FIELD(arg0, f32 *, 0xB4) = (f32) lbl_8038A158;
                    M2C_FIELD(arg0, f32 *, 0xBC) = (f32) lbl_8038A158;
                    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                    return;
                }
                break;
            case 3:                                 /* switch 4 */
                if ((s32) M2C_FIELD(arg0, s32 *, 0x98) == 0) {
                    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A200;
                    M2C_FIELD(arg0, s32 *, 0x98) = 1;
                }
                M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) - lbl_80385B08);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0x9C) == lbl_8038A1D4) {
                    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                    M2C_FIELD(arg0, s32 *, 0x98) = 0;
                    return;
                }
                break;
            case 4:                                 /* switch 4 */
                M2C_FIELD(arg0, f32 *, 0xB8) = (f32) -((lbl_8038A1F8 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0xB8));
                M2C_FIELD(arg0, f32 *, 0xC0) = (f32) ((lbl_80385B08 * lbl_8038A1FC) + M2C_FIELD(arg0, f32 *, 0xC0));
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0xB8) == lbl_8038A158) {
                    M2C_FIELD(arg0, f32 *, 0xB8) = (f32) lbl_8038A158;
                    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) lbl_8038A158;
                    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                    return;
                }
                break;
            case 5:                                 /* switch 4 */
                if ((s32) M2C_FIELD(arg0, s32 *, 0x98) == 0) {
                    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A204;
                    M2C_FIELD(arg0, s32 *, 0x98) = 1;
                }
                M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) - lbl_80385B08);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0x9C) == lbl_8038A1D4) {
                    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A158;
                    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                    return;
                }
                break;
            case 6:                                 /* switch 4 */
                M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) - lbl_80385B08);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0x9C) == lbl_8038A1D4) {
                    M2C_FIELD(arg0, s32 *, 0x90) = 0;
                    M2C_FIELD(arg0, s32 *, 0x94) = 0;
                    M2C_FIELD(arg0, s32 *, 0x98) = 0;
                }
                M2C_FIELD(arg0, f32 *, 0xBC) = (f32) M2C_FIELD(arg0, f32 *, 0x9C);
                return;
            }
        }
        break;
    case 13:                                        /* switch 1 */
        temp_r0_5 = M2C_FIELD(arg0, s32 *, 0x94);
        switch (temp_r0_5) {                        /* switch 5; irregular */
        case 0:                                     /* switch 5 */
            if ((s32) M2C_FIELD(arg0, s32 *, 0x98) == 0) {
                M2C_FIELD(arg0, f32 *, 0x9C) = (f32) M2C_FIELD(arg0, f32 *, 0xA0);
                M2C_FIELD(arg0, f32 *, 0xBC) = (f32) lbl_8038A1D4;
                M2C_FIELD(arg0, s32 *, 0x98) = 1;
            }
            M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x9C) == lbl_8038A1D4) {
                M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A1D4;
                M2C_FIELD(arg0, s32 *, 0x98) = 0;
                return;
            }
            break;
        case 1:                                     /* switch 5 */
            M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) + lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x9C) == lbl_8038A208) {
                M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
            }
            M2C_FIELD(arg0, f32 *, 0xBC) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) * lbl_8038A20C);
            return;
        case 2:                                     /* switch 5 */
            M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A1D4;
            M2C_FIELD(arg0, f32 *, 0xBC) = (f32) lbl_8038A158;
            M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
            /* fallthrough */
        case 3:                                     /* switch 5 */
            M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) + lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x9C) > lbl_8038A158) {
                M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A208;
                M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                return;
            }
            break;
        case 4:                                     /* switch 5 */
            M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x9C) < lbl_8038A1D4) {
                M2C_FIELD(arg0, s32 *, 0x90) = 0;
                M2C_FIELD(arg0, s32 *, 0x94) = 0;
                M2C_FIELD(arg0, s32 *, 0x98) = 0;
            }
            M2C_FIELD(arg0, f32 *, 0xBC) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) * lbl_8038A20C);
            return;
        }
        break;
    case 14:                                        /* switch 1 */
        temp_r0_6 = M2C_FIELD(arg0, s32 *, 0x94);
        if ((u32) temp_r0_6 <= 6U) {
            switch (temp_r0_6) {                    /* switch 6 */
            case 0:                                 /* switch 6 */
                if ((s32) M2C_FIELD(arg0, s32 *, 0x98) == 0) {
                    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A1D4;
                    M2C_FIELD(arg0, f32 *, 0xBC) = (f32) lbl_8038A1D4;
                    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) lbl_8038A1D4;
                    M2C_FIELD(arg0, s32 *, 0x98) = 1;
                    M2C_FIELD(arg0, f32 *, 0xA4) = (f32) lbl_8038A1D4;
                    M2C_FIELD(arg0, f32 *, 0xAC) = (f32) lbl_8038A1D4;
                }
                M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                /* fallthrough */
            case 1:                                 /* switch 6 */
                M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) + lbl_80385B08);
                temp_f0 = M2C_FIELD(arg0, f32 *, 0x9C);
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (temp_f0 == lbl_8038A158) {
                    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A1D4;
                    M2C_FIELD(arg0, f32 *, 0xBC) = (f32) lbl_8038A158;
                    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                    return;
                }
                M2C_FIELD(arg0, f32 *, 0xBC) = temp_f0;
                return;
            case 2:                                 /* switch 6 */
                M2C_FIELD(arg0, f32 *, 0xA4) = (f32) ((lbl_8038A1D8 * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0xA4));
                if (M2C_FIELD(arg0, f32 *, 0xA4) > lbl_8038A150) {
                    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A1D4;
                    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                    return;
                }
                break;
            case 3:                                 /* switch 6 */
                M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) + lbl_80385B08);
                temp_f1 = M2C_FIELD(arg0, f32 *, 0x9C);
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (temp_f1 == lbl_8038A208) {
                    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A1D4;
                    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) lbl_8038A158;
                    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                    return;
                }
                M2C_FIELD(arg0, f32 *, 0xC0) = (f32) (temp_f1 * lbl_8038A20C);
                return;
            case 4:                                 /* switch 6 */
                M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) + lbl_80385B08);
                if (M2C_FIELD(arg0, f32 *, 0x9C) > lbl_8038A158) {
                    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A208;
                    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                    return;
                }
                break;
            case 5:                                 /* switch 6 */
                M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) - lbl_80385B08);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0x9C) == lbl_8038A1D4) {
                    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A1D4;
                    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
                }
                M2C_FIELD(arg0, f32 *, 0xC0) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) * lbl_8038A20C);
                return;
            case 6:                                 /* switch 6 */
                M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (M2C_FIELD(arg0, f32 *, 0x9C) + lbl_80385B08);
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0x9C) == lbl_8038A158) {
                    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A1D4;
                    M2C_FIELD(arg0, s32 *, 0x90) = 0;
                    M2C_FIELD(arg0, s32 *, 0x94) = 0;
                    M2C_FIELD(arg0, s32 *, 0x98) = 0;
                }
                break;
            }
        }
        break;
    }
}
