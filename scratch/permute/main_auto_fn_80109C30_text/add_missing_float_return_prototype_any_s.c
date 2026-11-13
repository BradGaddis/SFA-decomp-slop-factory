#include "types.h"

__declspec(section ".data") extern s32 lbl_8025EBF8;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern volatile s32 lbl_80385AFC;
extern f32 lbl_80385B08;
extern void *lbl_80385B10;
extern s32 lbl_80385B14;
extern const f32 lbl_8038A078;
extern const f32 lbl_8038A080;
extern const f32 lbl_8038A084;
extern const f32 lbl_8038A088;
extern const f32 lbl_8038A08C;
extern const f32 lbl_8038A090;

u32 fn_80109C30(u32 arg0) {
    f32 temp_f31;
    s32 temp_r0_2;
    s32 temp_r24;
    s32 temp_r25;
    s32 temp_r3_2;
    s32 temp_r3_3;
    u32 temp_r3;
    u32 temp_r0_3;
    void *temp_r0;
    s32 phi_r24;
    u8 *phi_r30;
    u8 *phi_r29;
    s32 *phi_r28;
    s32 *phi_r26;
    s32 *phi_r27;
    u32 phi_r3;

    temp_r25 = lbl_80385B14;
    temp_r3 = temp_r25 << 7;
    temp_r0 = (void *) (arg0 + (temp_r3 + 0x90));
    phi_r3 = temp_r3;
    if ((temp_r25 < 4) != 0) {
        temp_f31 = lbl_8038A080 + M2C_FIELD(lbl_80385B10, f32 *, 0x80);
        phi_r24 = 0;
        phi_r30 = temp_r0;
        phi_r29 = temp_r0;
        phi_r28 = &lbl_8025EBF8;
        phi_r26 = (int *) ((u8 *)&lbl_8025EBF8 + 0x20);
        phi_r27 = (int *) ((u8 *)&lbl_8025EBF8 + 0x10);
        phi_r3 = (u32) &lbl_802A2B60;
        do {
            if ((temp_r25 != phi_r24) && ((s32) M2C_FIELD(phi_r30, s32 *, 0) > -1)) {
                fn_8015D1C4();
                fn_8015EB54(arg0 + 0x40, phi_r29 + 0x10, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                M2C_FIELD(arg0, f32 *, 0x48) = temp_f31;
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) == 0) {
                    M2C_FIELD(arg0, s32 *, 0x84) = (s32) *phi_r28;
                } else {
                    temp_r0_2 = M2C_FIELD(phi_r30, s32 *, 0x60);
                    switch (temp_r0_2) {            /* switch 1; irregular */
                    case 0:
    default:                        /* switch 1 */
                        M2C_FIELD(arg0, s32 *, 0x84) = (s32) *phi_r28;
                        break;
                    case 2:                         /* switch 1 */
                        M2C_FIELD(arg0, s32 *, 0x84) = (s32) *phi_r27;
                        break;
                    case 3:                         /* switch 1 */
                        M2C_FIELD(arg0, s32 *, 0x84) = (s32) *phi_r26;
                        break;
                    }
                }
                if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
                    temp_r0_3 = M2C_FIELD(phi_r30, u32 *, 0x50);
                    switch (temp_r0_3) {            /* switch 2 */
                    case 0:                         /* switch 2 */
                        M2C_FIELD(phi_r30, f32 *, 0x40) = (f32) lbl_8038A078;
                        M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_8038A084;
                        M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_8038A084;
                        M2C_FIELD(phi_r30, s32 *, 0x70) = -0x4000;
                        M2C_FIELD(phi_r30, u32 *, 0x50) = (u32) (M2C_FIELD(phi_r30, u32 *, 0x50) + 1);
                        /* fallthrough */
                    case 1:                         /* switch 2 */
                        M2C_FIELD(phi_r30, s32 *, 0x70) = (s32) (M2C_FIELD(phi_r30, s32 *, 0x70) + (lbl_80385AFC * 0xA));
                        temp_r3_2 = M2C_FIELD(phi_r30, s32 *, 0x70);
                        if ((temp_r3_2 >= 0x4000) != 0) {
                            M2C_FIELD(phi_r30, u32 *, 0x50) = (u32) (M2C_FIELD(phi_r30, u32 *, 0x50) + 1);
                        } else {
                            M2C_FIELD(arg0, f32 *, 0x60) = (f32) (lbl_8038A084 + fn_8015F068(temp_r3_2));
                            M2C_FIELD(arg0, f32 *, 0x60) = (f32) (M2C_FIELD(arg0, f32 *, 0x60) * lbl_8038A088);
                        }
                        break;
                    case 2:                         /* switch 2 */
                        M2C_FIELD(phi_r30, s32 *, 0x70) = 0;
                        M2C_FIELD(phi_r30, u32 *, 0x50) = (u32) (M2C_FIELD(phi_r30, u32 *, 0x50) + 1);
                        /* fallthrough */
                    case 3:                         /* switch 2 */
                        M2C_FIELD(phi_r30, s32 *, 0x70) = (s32) (M2C_FIELD(phi_r30, s32 *, 0x70) + (lbl_80385AFC * 0xA));
                        if ((s32) M2C_FIELD(phi_r30, s32 *, 0x70) >= 0x8000) {
                            M2C_FIELD(phi_r30, u32 *, 0x50) = (u32) (M2C_FIELD(phi_r30, u32 *, 0x50) + 1);
                        }
                        M2C_FIELD(arg0, f32 *, 0x60) = (f32) (lbl_8038A084 + fn_8015F068(M2C_FIELD(phi_r30, s32 *, 0x70)));
                        M2C_FIELD(arg0, f32 *, 0x60) = (f32) (lbl_8038A084 + (M2C_FIELD(arg0, f32 *, 0x60) / lbl_8038A08C));
                        M2C_FIELD(arg0, f32 *, 0x64) = (f32) M2C_FIELD(arg0, f32 *, 0x60);
                        break;
                    case 4:                         /* switch 2 */
                        M2C_FIELD(phi_r30, f32 *, 0x40) = (f32) (M2C_FIELD(phi_r30, f32 *, 0x40) + lbl_80385B08);
                        ((s32)0);
                        if (M2C_FIELD(phi_r30, f32 *, 0x40) == lbl_8038A090) {
                            M2C_FIELD(phi_r30, u32 *, 0x50) = (u32) (M2C_FIELD(phi_r30, u32 *, 0x50) + 1);
                        } else {
                            M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_8038A084;
                            M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_8038A084;
                        }
                        break;
                    case 5:                         /* switch 2 */
                        M2C_FIELD(phi_r30, s32 *, 0x70) = -0xC000;
                        M2C_FIELD(phi_r30, u32 *, 0x50) = (u32) (M2C_FIELD(phi_r30, u32 *, 0x50) + 1);
                        /* fallthrough */
                    case 6:                         /* switch 2 */
                        M2C_FIELD(phi_r30, s32 *, 0x70) = (s32) (M2C_FIELD(phi_r30, s32 *, 0x70) + (lbl_80385AFC * 0xA));
                        temp_r3_3 = M2C_FIELD(phi_r30, s32 *, 0x70);
                        if (temp_r3_3 >= -0x4000) {
                            M2C_FIELD(phi_r30, s32 *, 0) = -1;
                            M2C_FIELD(phi_r30, s32 *, 0x70) = 0;
                            M2C_FIELD(phi_r30, u32 *, 0x50) = 0U;
                        } else {
                            M2C_FIELD(arg0, f32 *, 0x60) = (f32) (lbl_8038A084 + fn_8015F068(temp_r3_3));
                            M2C_FIELD(arg0, f32 *, 0x60) = (f32) (M2C_FIELD(arg0, f32 *, 0x60) * lbl_8038A088);
                        }
                        break;
                    }
                }
                /* add `extern f32 fn_8016F89C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                phi_r3 = fn_8016F89C(arg0 + 0x40);
            }
            temp_r24 = phi_r24 + 1;
            phi_r24 = temp_r24;
            phi_r30 += 4;
            phi_r29 += 0xC;
            phi_r28 += 4;
            phi_r26 += 4;
            phi_r27 += 4;
        } while (temp_r24 < 4);
    }
    return phi_r3;
}
